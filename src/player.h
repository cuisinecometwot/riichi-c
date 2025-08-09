#ifndef PLAYER_H
#define PLAYER_H

#include "tiles.h"
#include <stdbool.h>

#define MAX_HAND_SIZE 14
#define MAX_MELDS 4

// Cấu trúc meld (bộ bài đã ăn)
typedef struct {
    Tile tiles[4];
    int tile_count;
    bool is_chi;      // Chi (ăn bài theo thứ tự)
    bool is_pon;      // Pon (ăn 3 quân giống nhau)
    bool is_kan;      // Kan (ăn 4 quân giống nhau)
    bool is_open;     // Mở (ăn bài từ người khác)
} Meld;

// Cấu trúc người chơi
typedef struct {
    int id;
    char name[32];
    Tile hand[MAX_HAND_SIZE];
    int hand_size;
    Meld melds[MAX_MELDS];
    int meld_count;
    Tile discard_pile[MAX_DISCARD_PILE];
    int discard_count;
    int score;
    int points;
    bool is_riichi;
    bool is_dealer;
    bool is_ready;
    int wind;         // 0=East, 1=South, 2=West, 3=North
} Player;

// Hàm khởi tạo và quản lý người chơi
Player* create_player(int id, const char* name);
void init_player(Player* player, int id, const char* name);
void reset_player(Player* player);
void add_tile_to_hand(Player* player, Tile tile);
Tile remove_tile_from_hand(Player* player, int index);
void discard_tile(Player* player, Tile tile);
void sort_hand(Player* player);
bool can_chi(Player* player, Tile tile);
bool can_pon(Player* player, Tile tile);
bool can_kan(Player* player, Tile tile);
bool can_ron(Player* player, Tile tile);
bool can_tsumo(Player* player);
void make_chi(Player* player, Tile tile, Tile discard1, Tile discard2);
void make_pon(Player* player, Tile tile, Tile discard1, Tile discard2);
void make_kan(Player* player, Tile tile, Tile discard1, Tile discard2, Tile discard3);
int count_tiles_in_hand(Player* player, Tile tile);
bool has_tile_in_hand(Player* player, Tile tile);

#endif // PLAYER_H 