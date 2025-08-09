#include "player.h"
#include <stdlib.h>
#include <string.h>

Player* create_player(int id, const char* name) {
    Player* player = malloc(sizeof(Player));
    init_player(player, id, name);
    return player;
}

void init_player(Player* player, int id, const char* name) {
    player->id = id;
    strncpy(player->name, name, sizeof(player->name) - 1);
    player->name[sizeof(player->name) - 1] = '\0';
    player->hand_size = 0;
    player->meld_count = 0;
    player->discard_count = 0;
    player->score = 25000;
    player->points = 0;
    player->is_riichi = false;
    player->is_dealer = false;
    player->is_ready = false;
    player->wind = id;
}

void reset_player(Player* player) {
    player->hand_size = 0;
    player->meld_count = 0;
    player->discard_count = 0;
    player->is_riichi = false;
    player->is_ready = false;
}

void add_tile_to_hand(Player* player, Tile tile) {
    if (player->hand_size < MAX_HAND_SIZE) {
        player->hand[player->hand_size++] = tile;
    }
}

Tile remove_tile_from_hand(Player* player, int index) {
    Tile tile = player->hand[index];
    for (int i = index; i < player->hand_size - 1; i++) {
        player->hand[i] = player->hand[i + 1];
    }
    player->hand_size--;
    return tile;
}

void discard_tile(Player* player, Tile tile) {
    if (player->discard_count < MAX_DISCARD_PILE) {
        player->discard_pile[player->discard_count++] = tile;
    }
}

void sort_hand(Player* player) {
    // Sắp xếp theo thứ tự: Manzu, Pinzu, Souzu, Honor
    for (int i = 0; i < player->hand_size - 1; i++) {
        for (int j = i + 1; j < player->hand_size; j++) {
            if (player->hand[i].type > player->hand[j].type ||
                (player->hand[i].type == player->hand[j].type && 
                 player->hand[i].value > player->hand[j].value)) {
                Tile temp = player->hand[i];
                player->hand[i] = player->hand[j];
                player->hand[j] = temp;
            }
        }
    }
}

bool can_chi(Player* player, Tile tile) {
    if (player->is_riichi) return false;
    
    // Chỉ có thể chi từ người bên trái
    // Đơn giản hóa: kiểm tra xem có 2 quân bài liên tiếp không
    int count = 0;
    for (int i = 0; i < player->hand_size; i++) {
        if (is_sequential(player->hand[i], tile)) {
            count++;
        }
    }
    return count >= 2;
}

bool can_pon(Player* player, Tile tile) {
    return count_tiles_in_hand(player, tile) >= 2;
}

bool can_kan(Player* player, Tile tile) {
    return count_tiles_in_hand(player, tile) >= 3;
}

bool can_ron(Player* player, Tile tile) {
    // Đơn giản hóa: kiểm tra xem có thể tạo thành 4 bộ 3 + 1 cặp không
    // Trong thực tế cần kiểm tra phức tạp hơn
    return false; // TODO: Implement proper ron checking
}

bool can_tsumo(Player* player) {
    // Đơn giản hóa: kiểm tra xem có thể tạo thành 4 bộ 3 + 1 cặp không
    return false; // TODO: Implement proper tsumo checking
}

void make_chi(Player* player, Tile tile, Tile discard1, Tile discard2) {
    if (player->meld_count < MAX_MELDS) {
        Meld* meld = &player->melds[player->meld_count++];
        meld->tiles[0] = tile;
        meld->tiles[1] = discard1;
        meld->tiles[2] = discard2;
        meld->tile_count = 3;
        meld->is_chi = true;
        meld->is_pon = false;
        meld->is_kan = false;
        meld->is_open = true;
    }
}

void make_pon(Player* player, Tile tile, Tile discard1, Tile discard2) {
    if (player->meld_count < MAX_MELDS) {
        Meld* meld = &player->melds[player->meld_count++];
        meld->tiles[0] = tile;
        meld->tiles[1] = discard1;
        meld->tiles[2] = discard2;
        meld->tile_count = 3;
        meld->is_chi = false;
        meld->is_pon = true;
        meld->is_kan = false;
        meld->is_open = true;
    }
}

void make_kan(Player* player, Tile tile, Tile discard1, Tile discard2, Tile discard3) {
    if (player->meld_count < MAX_MELDS) {
        Meld* meld = &player->melds[player->meld_count++];
        meld->tiles[0] = tile;
        meld->tiles[1] = discard1;
        meld->tiles[2] = discard2;
        meld->tiles[3] = discard3;
        meld->tile_count = 4;
        meld->is_chi = false;
        meld->is_pon = false;
        meld->is_kan = true;
        meld->is_open = true;
    }
}

int count_tiles_in_hand(Player* player, Tile tile) {
    int count = 0;
    for (int i = 0; i < player->hand_size; i++) {
        if (is_same_tile(player->hand[i], tile)) {
            count++;
        }
    }
    return count;
}

bool has_tile_in_hand(Player* player, Tile tile) {
    return count_tiles_in_hand(player, tile) > 0;
} 