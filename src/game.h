#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "tiles.h"

// Trạng thái game
typedef enum {
    GAME_STATE_INIT,
    GAME_STATE_DEALING,
    GAME_STATE_PLAYING,
    GAME_STATE_ACTION,
    GAME_STATE_END
} GameState;

// Cấu trúc game
typedef struct {
    Player* players[4];
    Tile wall_tiles[TOTAL_TILES];
    int wall_count;
    int current_player;
    int dealer;
    GameState state;
    int round;
    int honba;
    int riichi_sticks;
    Tile dora_indicators[5];
    int dora_count;
} Game;

// Hàm khởi tạo và quản lý game
Game* create_game();
void init_game(Game* game);
void cleanup_game(Game* game);
void reset_game(Game* game);

// Hàm logic game
void deal_initial_hands(Game* game);
void shuffle_wall(Game* game);
Tile draw_tile(Game* game);
void game_discard_tile(Game* game, int player_id, Tile tile);
bool check_win_conditions(Game* game, int player_id);
void handle_action(Game* game, int player_id, int action, Tile tile);
void next_player(Game* game);
void start_new_round(Game* game);

// Hàm tiện ích
bool is_game_over(Game* game);
int get_next_player(Game* game, int current);
void reveal_dora_indicator(Game* game);

#endif // GAME_H 