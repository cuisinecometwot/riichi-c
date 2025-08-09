#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

Game* create_game() {
    Game* game = malloc(sizeof(Game));
    init_game(game);
    return game;
}

void init_game(Game* game) {
    // Khởi tạo người chơi
    game->players[0] = create_player(0, "Player");
    game->players[1] = create_player(1, "AI-1");
    game->players[2] = create_player(2, "AI-2");
    game->players[3] = create_player(3, "AI-3");
    
    // Khởi tạo các thông số game
    game->wall_count = 0;
    game->current_player = 0;
    game->dealer = 0;
    game->state = GAME_STATE_INIT;
    game->round = 1;
    game->honba = 0;
    game->riichi_sticks = 0;
    game->dora_count = 0;
    
    // Khởi tạo bộ bài tường
    shuffle_wall(game);
}

void cleanup_game(Game* game) {
    for (int i = 0; i < 4; i++) {
        free(game->players[i]);
    }
    free(game);
}

void reset_game(Game* game) {
    for (int i = 0; i < 4; i++) {
        reset_player(game->players[i]);
    }
    game->wall_count = 0;
    game->current_player = game->dealer;
    game->state = GAME_STATE_INIT;
    game->dora_count = 0;
    shuffle_wall(game);
}

void shuffle_wall(Game* game) {
    // Tạo bộ bài hoàn chỉnh
    int tile_index = 0;
    
    // Manzu (1-9, mỗi loại 4 quân)
    for (int value = 1; value <= 9; value++) {
        for (int count = 0; count < TILES_PER_TYPE; count++) {
            game->wall_tiles[tile_index++] = create_tile(TILE_MANZU, value);
        }
    }
    
    // Pinzu (1-9, mỗi loại 4 quân)
    for (int value = 1; value <= 9; value++) {
        for (int count = 0; count < TILES_PER_TYPE; count++) {
            game->wall_tiles[tile_index++] = create_tile(TILE_PINZU, value);
        }
    }
    
    // Souzu (1-9, mỗi loại 4 quân)
    for (int value = 1; value <= 9; value++) {
        for (int count = 0; count < TILES_PER_TYPE; count++) {
            game->wall_tiles[tile_index++] = create_tile(TILE_SOUZU, value);
        }
    }
    
    // Honor tiles (East, South, West, North, White, Green, Red, mỗi loại 4 quân)
    for (int value = 0; value <= 6; value++) {
        for (int count = 0; count < TILES_PER_TYPE; count++) {
            game->wall_tiles[tile_index++] = create_tile(TILE_HONOR, value);
        }
    }
    
    game->wall_count = TOTAL_TILES;
    
    // Xáo trộn bài
    srand(time(NULL));
    for (int i = 0; i < game->wall_count; i++) {
        int j = rand() % game->wall_count;
        Tile temp = game->wall_tiles[i];
        game->wall_tiles[i] = game->wall_tiles[j];
        game->wall_tiles[j] = temp;
    }
}

void deal_initial_hands(Game* game) {
    // Chia bài ban đầu cho 4 người chơi
    for (int round = 0; round < HAND_SIZE; round++) {
        for (int player = 0; player < 4; player++) {
            Tile tile = draw_tile(game);
            add_tile_to_hand(game->players[player], tile);
        }
    }
    
    // Sắp xếp bài của mỗi người chơi
    for (int i = 0; i < 4; i++) {
        sort_hand(game->players[i]);
    }
    
    game->state = GAME_STATE_PLAYING;
    game->current_player = game->dealer;
}

Tile draw_tile(Game* game) {
    if (game->wall_count <= 0) {
        // Hết bài - draw game
        game->state = GAME_STATE_END;
        return create_tile(TILE_HONOR, 0); // Placeholder
    }
    
    Tile tile = game->wall_tiles[--game->wall_count];
    return tile;
}

void game_discard_tile(Game* game, int player_id, Tile tile) {
    Player* player = game->players[player_id];
    
    // Tìm và loại quân bài khỏi tay
    for (int i = 0; i < player->hand_size; i++) {
        if (is_same_tile(player->hand[i], tile)) {
            remove_tile_from_hand(player, i);
            break;
        }
    }
    
    // Thêm vào khu vực loại bài
    discard_tile(player, tile);
    
    // Kiểm tra các hành động có thể thực hiện
    game->state = GAME_STATE_ACTION;
}

bool check_win_conditions(Game* game, int player_id) {
    Player* player = game->players[player_id];
    
    // Đơn giản hóa: kiểm tra xem có đủ 14 quân bài không
    // Trong thực tế cần kiểm tra phức tạp hơn (4 bộ 3 + 1 cặp)
    return player->hand_size == 14;
}

void handle_action(Game* game, int player_id, int action, Tile tile) {
    Player* player = game->players[player_id];
    
    switch (action) {
        case 1: // Chi
            if (can_chi(player, tile)) {
                // TODO: Implement chi logic
            }
            break;
        case 2: // Pon
            if (can_pon(player, tile)) {
                // TODO: Implement pon logic
            }
            break;
        case 3: // Kan
            if (can_kan(player, tile)) {
                // TODO: Implement kan logic
            }
            break;
        case 4: // Ron
            if (can_ron(player, tile)) {
                game->state = GAME_STATE_END;
                return;
            }
            break;
        case 5: // Pass
        default:
            break;
    }
    
    game->state = GAME_STATE_PLAYING;
}

void next_player(Game* game) {
    game->current_player = get_next_player(game, game->current_player);
}

void start_new_round(Game* game) {
    game->round++;
    if (game->round > 4) {
        game->round = 1;
        game->honba++;
    }
    
    game->dealer = get_next_player(game, game->dealer);
    game->current_player = game->dealer;
    
    reset_game(game);
    deal_initial_hands(game);
}

bool is_game_over(Game* game) {
    return game->state == GAME_STATE_END || game->wall_count <= 0;
}

int get_next_player(Game* game, int current) {
    return (current + 1) % 4;
}

void reveal_dora_indicator(Game* game) {
    if (game->dora_count < 5) {
        game->dora_indicators[game->dora_count] = draw_tile(game);
        game->dora_count++;
    }
} 