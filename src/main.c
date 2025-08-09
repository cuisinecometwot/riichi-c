#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "game.h"
#include "ui.h"
#include "ai.h"
#include "rules.h"

void print_instructions() {
    printf("=== RIICHI MAHJONG GAME ===\n");
    printf("Controls:\n");
    printf("1-9: Select tile to discard\n");
    printf("R: Declare Riichi\n");
    printf("P: Pass action\n");
    printf("Q: Quit game\n");
    printf("\n");
    printf("Game Rules:\n");
    printf("- Tonpuusen (East round only)\n");
    printf("- 4 players: 1 human + 3 AI\n");
    printf("- Goal: Create a valid hand with 4 sets of 3 + 1 pair\n");
    printf("- Valid sets: Triplets (same tiles) or Runs (consecutive tiles)\n");
    printf("\n");
    printf("Press Enter to start...");
    getchar();
}

void check_other_players_actions(Game* game, Tile discarded_tile);
void handle_ron(Game* game, int player_id, Tile winning_tile);
void handle_tsumo(Game* game, int player_id);
void handle_chi(Game* game, int player_id, Tile tile);
void handle_pon(Game* game, int player_id, Tile tile);
void handle_kan(Game* game, int player_id, Tile tile);

void game_loop(Game* game) {
    bool game_running = true;
    
    while (game_running && !is_game_over(game)) {
        // Vẽ giao diện
        draw_game_board(game->players, game->current_player, 
                       game->wall_tiles, game->wall_count);
        
        // Xử lý lượt chơi
        if (game->current_player == 0) {
            // Lượt của người chơi
            handle_player_turn(game);
        } else {
            // Lượt của AI
            handle_ai_turn(game);
        }
        
        // Kiểm tra kết thúc game
        if (is_game_over(game)) {
            show_message("Game Over!");
            game_running = false;
        }
    }
}

void handle_player_turn(Game* game) {
    Player* player = game->players[0];
    
    // Rút bài
    Tile drawn_tile = draw_tile(game);
    add_tile_to_hand(player, drawn_tile);
    sort_hand(player);
    
    show_message("You drew a tile. Select tile to discard:");
    
    // Hiển thị giao diện
    draw_game_board(game->players, game->current_player, 
                   game->wall_tiles, game->wall_count);
    
    // Lấy input từ người chơi
    int selection = show_hand_selection(player);
    
    if (selection == -1) {
        // Quit
        game->state = GAME_STATE_END;
        return;
    } else if (selection == -2) {
        // Riichi
        if (check_riichi_conditions(player)) {
            player->is_riichi = true;
            game->riichi_sticks++;
            show_message("Riichi declared!");
        } else {
            show_message("Cannot declare Riichi!");
        }
        return;
    } else if (selection >= 1 && selection <= player->hand_size) {
        // Loại bài
        Tile discarded_tile = remove_tile_from_hand(player, selection - 1);
        game_discard_tile(game, 0, discarded_tile);
        
        // Kiểm tra các hành động có thể thực hiện
        check_other_players_actions(game, discarded_tile);
        
        // Chuyển lượt
        next_player(game);
    }
}

void handle_ai_turn(Game* game) {
    Player* ai_player = game->players[game->current_player];
    
    // Rút bài
    Tile drawn_tile = draw_tile(game);
    add_tile_to_hand(ai_player, drawn_tile);
    sort_hand(ai_player);
    
    // AI chọn bài để loại
    Tile discarded_tile = ai_choose_discard(ai_player);
    
    // Loại bài
    for (int i = 0; i < ai_player->hand_size; i++) {
        if (is_same_tile(ai_player->hand[i], discarded_tile)) {
            remove_tile_from_hand(ai_player, i);
            break;
        }
    }
    game_discard_tile(game, game->current_player, discarded_tile);
    
    // Hiển thị thông báo
    char message[100];
    snprintf(message, sizeof(message), "%s discarded a tile", ai_player->name);
    show_message(message);
    
    // Kiểm tra các hành động có thể thực hiện
    check_other_players_actions(game, discarded_tile);
    
    // Chuyển lượt
    next_player(game);
}

void check_other_players_actions(Game* game, Tile discarded_tile) {
    int discarder = game->current_player;
    
    // Kiểm tra từng người chơi khác
    for (int i = 0; i < 4; i++) {
        if (i == discarder) continue;
        
        Player* player = game->players[i];
        
        // Kiểm tra Ron
        if (can_ron(player, discarded_tile)) {
            if (i == 0) {
                // Người chơi có thể ron
                show_action_menu(player, discarded_tile);
                int action = get_player_input(player);
                if (action == 4) { // Ron
                    handle_ron(game, i, discarded_tile);
                    return;
                }
            } else {
                // AI ron
                if (ai_wants_ron(player, discarded_tile)) {
                    handle_ron(game, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Kan (chỉ người chơi tiếp theo)
        if (i == get_next_player(game, discarder) && can_kan(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(player, discarded_tile);
                int action = get_player_input(player);
                if (action == 3) { // Kan
                    handle_kan(game, i, discarded_tile);
                    return;
                }
            } else {
                if (ai_wants_kan(player, discarded_tile)) {
                    handle_kan(game, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Pon
        if (can_pon(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(player, discarded_tile);
                int action = get_player_input(player);
                if (action == 2) { // Pon
                    handle_pon(game, i, discarded_tile);
                    return;
                }
            } else {
                if (ai_wants_pon(player, discarded_tile)) {
                    handle_pon(game, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Chi (chỉ người chơi bên trái)
        if (i == get_next_player(game, discarder) && can_chi(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(player, discarded_tile);
                int action = get_player_input(player);
                if (action == 1) { // Chi
                    handle_chi(game, i, discarded_tile);
                    return;
                }
            } else {
                if (ai_wants_chi(player, discarded_tile)) {
                    handle_chi(game, i, discarded_tile);
                    return;
                }
            }
        }
    }
}

void handle_ron(Game* game, int player_id, Tile winning_tile) {
    Player* player = game->players[player_id];
    
    char message[100];
    snprintf(message, sizeof(message), "%s wins with Ron!", player->name);
    show_message(message);
    
    // Tính điểm
    HandEvaluation evaluation = evaluate_hand(player, winning_tile, false);
    
    if (evaluation.is_valid) {
        snprintf(message, sizeof(message), "Score: %d han, %d fu = %d points", 
                evaluation.total_han, evaluation.fu, evaluation.score);
        show_message(message);
    } else {
        show_message("Invalid hand!");
    }
    
    game->state = GAME_STATE_END;
}

void handle_tsumo(Game* game, int player_id) {
    Player* player = game->players[player_id];
    
    char message[100];
    snprintf(message, sizeof(message), "%s wins with Tsumo!", player->name);
    show_message(message);
    
    // Tính điểm
    HandEvaluation evaluation = evaluate_hand(player, player->hand[player->hand_size-1], true);
    
    if (evaluation.is_valid) {
        snprintf(message, sizeof(message), "Score: %d han, %d fu = %d points", 
                evaluation.total_han, evaluation.fu, evaluation.score);
        show_message(message);
    } else {
        show_message("Invalid hand!");
    }
    
    game->state = GAME_STATE_END;
}

void handle_chi(Game* game, int player_id, Tile tile) {
    // TODO: Implement chi logic
    show_message("Chi action (not fully implemented)");
    
    game->current_player = player_id;
}

void handle_pon(Game* game, int player_id, Tile tile) {
    // TODO: Implement pon logic
    show_message("Pon action (not fully implemented)");
    
    game->current_player = player_id;
}

void handle_kan(Game* game, int player_id, Tile tile) {
    // TODO: Implement kan logic
    show_message("Kan action (not fully implemented)");
    
    game->current_player = player_id;
}

int main() {
    // In hướng dẫn
    print_instructions();
    
    // Khởi tạo UI
    init_ui();
    
    // Tạo game
    Game* game = create_game();
    
    // Chia bài ban đầu
    deal_initial_hands(game);
    
    // Bắt đầu game loop
    game_loop(game);
    
    // Dọn dẹp
    cleanup_game(game);
    cleanup_ui();
    
    printf("Thanks for playing!\n");
    return 0;
} 