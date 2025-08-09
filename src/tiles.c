#include "tiles.h"
#include <string.h>

Tile create_tile(TileType type, int value) {
    Tile tile;
    tile.type = type;
    tile.value = value;
    tile.is_red_dora = false;
    return tile;
}

bool is_same_tile(Tile t1, Tile t2) {
    return t1.type == t2.type && t1.value == t2.value;
}

bool is_sequential(Tile t1, Tile t2) {
    if (t1.type != t2.type || t1.type == TILE_HONOR) {
        return false;
    }
    return (t1.value + 1 == t2.value) || (t2.value + 1 == t1.value);
}

bool is_same_type(Tile t1, Tile t2) {
    return t1.type == t2.type;
}

bool is_honor_tile(Tile tile) {
    return tile.type == TILE_HONOR;
}

bool is_terminal(Tile tile) {
    if (tile.type == TILE_HONOR) {
        return true;
    }
    return tile.value == 1 || tile.value == 9;
}

bool is_dragon(Tile tile) {
    if (tile.type != TILE_HONOR) {
        return false;
    }
    return tile.value >= HONOR_HAKU && tile.value <= HONOR_CHUN;
}

bool is_wind(Tile tile) {
    if (tile.type != TILE_HONOR) {
        return false;
    }
    return tile.value >= HONOR_EAST && tile.value <= HONOR_NORTH;
}

int get_tile_display_value(Tile tile) {
    if (tile.type == TILE_HONOR) {
        return tile.value + 1; // Honor tiles hiển thị 1-7
    }
    return tile.value;
}

const char* get_tile_display_string(Tile tile) {
    static char buffer[8];
    
    if (tile.type == TILE_HONOR) {
        switch (tile.value) {
            case HONOR_EAST: return "E";  // East
            case HONOR_SOUTH: return "S"; // South
            case HONOR_WEST: return "W";  // West
            case HONOR_NORTH: return "N"; // North
            case HONOR_HAKU: return "H";  // White
            case HONOR_HATSU: return "G"; // Green
            case HONOR_CHUN: return "R";  // Red
            default: return "?";
        }
    } else {
        // Số từ 1-9
        snprintf(buffer, sizeof(buffer), "%d", tile.value);
        return buffer;
    }
} 