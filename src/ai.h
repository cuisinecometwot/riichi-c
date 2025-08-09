#ifndef AI_H
#define AI_H

#include "player.h"
#include "tiles.h"

// Cấu trúc đánh giá quân bài
typedef struct {
    Tile tile;
    int value;
} TileEvaluation;

// Các hàm AI
Tile ai_choose_discard(Player* ai_player);
bool ai_wants_chi(Player* ai_player, Tile tile);
bool ai_wants_pon(Player* ai_player, Tile tile);
bool ai_wants_kan(Player* ai_player, Tile tile);
bool ai_wants_ron(Player* ai_player, Tile tile);
bool ai_wants_tsumo(Player* ai_player);

// Hàm đánh giá
int evaluate_tile_value(Tile tile, Player* player);
int evaluate_hand_strength(Player* player);
void sort_tiles_by_value(Player* player, TileEvaluation* evaluations);
bool should_keep_tile(Tile tile, Player* player);

// Chiến lược AI
bool is_good_chi_opportunity(Player* player, Tile tile);
bool is_good_pon_opportunity(Player* player, Tile tile);
bool is_good_kan_opportunity(Player* player, Tile tile);

#endif // AI_H 