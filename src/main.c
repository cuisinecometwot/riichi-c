#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <glib.h>
#include "game.h"
#include "ui.h"
#include "ai.h"
#include "rules.h"

void print_instructions() {
    printf("=== RIICHI MAHJONG GAME ===\n");
    printf("Controls:\n");
    printf("Click on tile buttons to select tiles\n");
    printf("Click action buttons (Chi, Pon, Kan, Ron, Pass)\n");
    printf("Click Riichi button to declare Riichi\n");
    printf("Click Quit button to exit\n");
    printf("\n");
    printf("Game Rules:\n");
    printf("- Tonpuusen (East round only)\n");
    printf("- 4 players: 1 human + 3 AI\n");
    printf("- Goal: Create a valid hand with 4 sets of 3 + 1 pair\n");
    printf("- Valid sets: Triplets (same tiles) or Runs (consecutive tiles)\n");
    printf("\n");
    printf("Starting game...\n");
}

void check_other_players_actions(Game* game, GameUI* ui, Tile discarded_tile);
void handle_ron(Game* game, GameUI* ui, int player_id, Tile winning_tile);
void handle_tsumo(Game* game, GameUI* ui, int player_id);
void handle_chi(Game* game, GameUI* ui, int player_id, Tile tile);
void handle_pon(Game* game, GameUI* ui, int player_id, Tile tile);
void handle_kan(Game* game, GameUI* ui, int player_id, Tile tile);

// Global variables for game state
static Game* g_game = NULL;
static GameUI* g_ui = NULL;
static guint game_timer = 0;

// Timer callback for AI turns
static gboolean ai_turn_timer(gpointer data) {
    if (g_game->state == GAME_STATE_END) {
        return G_SOURCE_REMOVE; // Stop timer if game ended
    }
    
    if (g_game->current_player == 0) {
        // Player's turn - start player turn
        handle_player_turn(g_game, g_ui);
        return G_SOURCE_CONTINUE;
    } else {
        // AI's turn
        handle_ai_turn(g_game, g_ui);
        draw_game_board(g_ui);
        return G_SOURCE_CONTINUE;
    }
}

void game_loop(Game* game, GameUI* ui) {
    g_game = game;
    g_ui = ui;
    
    // Start AI timer
    game_timer = g_timeout_add(2000, ai_turn_timer, NULL); // 2 seconds
    
    // GTK main loop will handle the game
    gtk_main();
}

void handle_player_turn(Game* game, GameUI* ui) {
    Player* player = game->players[0];
    
    // Kiểm tra tsumo trước
    if (can_tsumo(player)) {
        show_message(ui, "You can Tsumo! Check your hand.");
        // TODO: Add tsumo button or auto-tsumo
    }
    
    // Hiển thị giao diện
    draw_game_board(ui);
    
    // Hiển thị message cho người chơi
    if (player->hand_size < 14) {
        show_message(ui, "Click 'Draw Tile' to draw a tile, then click on a tile to discard:");
    } else {
        show_message(ui, "Your turn. Click on a tile to discard:");
        show_hand_selection(ui, player);
    }
}

void handle_ai_turn(Game* game, GameUI* ui) {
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
    show_message(ui, message);
    
    // Cập nhật giao diện
    draw_game_board(ui);
    
    // Kiểm tra các hành động có thể thực hiện
    check_other_players_actions(game, ui, discarded_tile);
    
    // Chuyển lượt
    next_player(game);
}

void check_other_players_actions(Game* game, GameUI* ui, Tile discarded_tile) {
    int discarder = game->current_player;
    
    // Kiểm tra từng người chơi khác
    for (int i = 0; i < 4; i++) {
        if (i == discarder) continue;
        
        Player* player = game->players[i];
        
        // Kiểm tra Ron
        if (can_ron(player, discarded_tile)) {
            if (i == 0) {
                // Người chơi có thể ron - sẽ được xử lý qua UI
                show_action_menu(ui, player, discarded_tile);
                return;
            } else {
                // AI ron
                if (ai_wants_ron(player, discarded_tile)) {
                    handle_ron(game, ui, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Kan (chỉ người chơi tiếp theo)
        if (i == get_next_player(game, discarder) && can_kan(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(ui, player, discarded_tile);
                return;
            } else {
                if (ai_wants_kan(player, discarded_tile)) {
                    handle_kan(game, ui, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Pon
        if (can_pon(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(ui, player, discarded_tile);
                return;
            } else {
                if (ai_wants_pon(player, discarded_tile)) {
                    handle_pon(game, ui, i, discarded_tile);
                    return;
                }
            }
        }
        
        // Kiểm tra Chi (chỉ người chơi bên trái)
        if (i == get_next_player(game, discarder) && can_chi(player, discarded_tile)) {
            if (i == 0) {
                show_action_menu(ui, player, discarded_tile);
                return;
            } else {
                if (ai_wants_chi(player, discarded_tile)) {
                    handle_chi(game, ui, i, discarded_tile);
                    return;
                }
            }
        }
    }
}

void handle_ron(Game* game, GameUI* ui, int player_id, Tile winning_tile) {
    Player* player = game->players[player_id];
    
    char message[100];
    snprintf(message, sizeof(message), "%s wins with Ron!", player->name);
    show_message(ui, message);
    
    // Tính điểm
    HandEvaluation evaluation = evaluate_hand(player, winning_tile, false);
    
    if (evaluation.is_valid) {
        snprintf(message, sizeof(message), "Score: %d han, %d fu = %d points", 
                evaluation.total_han, evaluation.fu, evaluation.score);
        show_message(ui, message);
    } else {
        show_message(ui, "Invalid hand!");
    }
    
    game->state = GAME_STATE_END;
}

void handle_tsumo(Game* game, GameUI* ui, int player_id) {
    Player* player = game->players[player_id];
    
    char message[100];
    snprintf(message, sizeof(message), "%s wins with Tsumo!", player->name);
    show_message(ui, message);
    
    // Tính điểm
    HandEvaluation evaluation = evaluate_hand(player, player->hand[player->hand_size-1], true);
    
    if (evaluation.is_valid) {
        snprintf(message, sizeof(message), "Score: %d han, %d fu = %d points", 
                evaluation.total_han, evaluation.fu, evaluation.score);
        show_message(ui, message);
    } else {
        show_message(ui, "Invalid hand!");
    }
    
    game->state = GAME_STATE_END;
}

void handle_chi(Game* game, GameUI* ui, int player_id, Tile tile) {
    // TODO: Implement chi logic
    show_message(ui, "Chi action (not fully implemented)");
    
    game->current_player = player_id;
}

void handle_pon(Game* game, GameUI* ui, int player_id, Tile tile) {
    // TODO: Implement pon logic
    show_message(ui, "Pon action (not fully implemented)");
    
    game->current_player = player_id;
}

void handle_kan(Game* game, GameUI* ui, int player_id, Tile tile) {
    // TODO: Implement kan logic
    show_message(ui, "Kan action (not fully implemented)");
    
    game->current_player = player_id;
}

int main() {
    // In hướng dẫn
    print_instructions();
    
    // Tạo game
    Game* game = create_game();
    
    // Chia bài ban đầu
    deal_initial_hands(game);
    
    // Tạo UI
    GameUI* ui = create_game_ui(game);
    init_ui(ui);
    
    // Bắt đầu game loop
    game_loop(game, ui);
    
    // Dọn dẹp
    if (game_timer > 0) {
        g_source_remove(game_timer);
    }
    cleanup_game(game);
    cleanup_ui(ui);
    
    printf("Thanks for playing!\n");
    return 0;
} 