#ifndef TILES_H
#define TILES_H

#include <stdbool.h>

// Định nghĩa các loại quân bài
typedef enum {
    TILE_MANZU = 0,    // Vạn (1-9)
    TILE_PINZU = 1,    // Sách (1-9)
    TILE_SOUZU = 2,    // Văn (1-9)
    TILE_HONOR = 3     // Honor tiles (East, South, West, North, White, Green, Red)
} TileType;

typedef enum {
    HONOR_EAST = 0,
    HONOR_SOUTH = 1,
    HONOR_WEST = 2,
    HONOR_NORTH = 3,
    HONOR_HAKU = 4,    // White dragon
    HONOR_HATSU = 5,   // Green dragon
    HONOR_CHUN = 6     // Red dragon
} HonorType;

// Cấu trúc quân bài
typedef struct {
    TileType type;
    int value;         // 1-9 cho số, 0-6 cho honor
    bool is_red_dora;  // Đánh dấu quân bài đỏ (dora)
} Tile;

// Hằng số
#define TILES_PER_TYPE 4
#define TOTAL_TILES 136
#define HAND_SIZE 13
#define MAX_DISCARD_PILE 70

// Màu sắc cho terminal
#define COLOR_MANZU 1      // Đỏ
#define COLOR_PINZU 2      // Xanh lá
#define COLOR_SOUZU 3      // Xanh dương
#define COLOR_HAKU 4       // Trắng
#define COLOR_HATSU 5      // Xanh lá
#define COLOR_CHUN 6       // Đỏ
#define COLOR_HONOR 7      // Vàng

// Hàm tiện ích
Tile create_tile(TileType type, int value);
bool is_same_tile(Tile t1, Tile t2);
bool is_sequential(Tile t1, Tile t2);
bool is_same_type(Tile t1, Tile t2);
bool is_honor_tile(Tile tile);
bool is_terminal(Tile tile);
bool is_dragon(Tile tile);
bool is_wind(Tile tile);
int get_tile_display_value(Tile tile);
const char* get_tile_display_string(Tile tile);

#endif // TILES_H 