#ifndef UI_H
#define UI_H

#include "player.h"
#include "tiles.h"
#include <ncurses.h>

// Kích thước màn hình
#define SCREEN_WIDTH 120
#define SCREEN_HEIGHT 40

// Vị trí các vùng hiển thị
#define PLAYER_HAND_Y 30
#define AI_HAND_Y 5
#define DISCARD_AREA_Y 15
#define DISCARD_AREA_X 20

// Hàm khởi tạo và kết thúc UI
void init_ui();
void cleanup_ui();
void setup_colors();

// Hàm vẽ giao diện
void draw_game_board(Player* players[4], int current_player, Tile* wall_tiles, int wall_count);
void draw_player_hand(Player* player, int y, int x, bool is_current_player);
void draw_ai_hand(Player* player, int y, int x, bool show_tiles);
void draw_discard_area(Player* players[4]);
void draw_wall_tiles(Tile* wall_tiles, int wall_count, int y, int x);
void draw_tile_ui(Tile tile, int y, int x, bool highlight);
void draw_melds(Player* player, int y, int x);

// Hàm tương tác
int get_player_input(Player* player);
void show_message(const char* message);
void show_action_menu(Player* player, Tile discarded_tile);
int show_hand_selection(Player* player);

// Hàm tiện ích
void clear_screen();
void refresh_screen();
int get_tile_color(Tile tile);
const char* get_tile_symbol(Tile tile);

#endif // UI_H 