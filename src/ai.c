#include "ai.h"
#include <stdlib.h>
#include <time.h>

// Khởi tạo random seed
static bool ai_initialized = false;

static void init_ai() {
    if (!ai_initialized) {
        srand(time(NULL));
        ai_initialized = true;
    }
}

Tile ai_choose_discard(Player* ai_player) {
    init_ai();
    
    // Đánh giá tất cả quân bài trong tay
    TileEvaluation evaluations[MAX_HAND_SIZE];
    for (int i = 0; i < ai_player->hand_size; i++) {
        evaluations[i].tile = ai_player->hand[i];
        evaluations[i].value = evaluate_tile_value(ai_player->hand[i], ai_player);
    }
    
    // Sắp xếp theo giá trị (thấp nhất sẽ bị loại trước)
    sort_tiles_by_value(ai_player, evaluations);
    
    // Chọn quân bài có giá trị thấp nhất để loại
    return evaluations[0].tile;
}

bool ai_wants_chi(Player* ai_player, Tile tile) {
    init_ai();
    
    if (!can_chi(ai_player, tile)) {
        return false;
    }
    
    // AI sẽ chi nếu có cơ hội tốt
    return is_good_chi_opportunity(ai_player, tile) && (rand() % 100 < 70);
}

bool ai_wants_pon(Player* ai_player, Tile tile) {
    init_ai();
    
    if (!can_pon(ai_player, tile)) {
        return false;
    }
    
    // AI sẽ pon nếu có cơ hội tốt
    return is_good_pon_opportunity(ai_player, tile) && (rand() % 100 < 80);
}

bool ai_wants_kan(Player* ai_player, Tile tile) {
    init_ai();
    
    if (!can_kan(ai_player, tile)) {
        return false;
    }
    
    // AI sẽ kan nếu có cơ hội tốt
    return is_good_kan_opportunity(ai_player, tile) && (rand() % 100 < 90);
}

bool ai_wants_ron(Player* ai_player, Tile tile) {
    return can_ron(ai_player, tile);
}

bool ai_wants_tsumo(Player* ai_player) {
    return can_tsumo(ai_player);
}

int evaluate_tile_value(Tile tile, Player* player) {
    int value = 0;
    
    // Quân bài terminal và honor có giá trị cao hơn
    if (is_terminal(tile)) {
        value += 10;
    }
    
    // Quân bài dragon có giá trị cao
    if (is_dragon(tile)) {
        value += 15;
    }
    
    // Quân bài wind có giá trị cao
    if (is_wind(tile)) {
        value += 12;
    }
    
    // Quân bài đỏ (dora) có giá trị cao
    if (tile.is_red_dora) {
        value += 20;
    }
    
    // Kiểm tra xem có quân bài tương tự trong tay không
    int similar_count = count_tiles_in_hand(player, tile);
    value += similar_count * 5;
    
    // Quân bài số 5 có giá trị trung bình
    if (tile.type != TILE_HONOR && tile.value == 5) {
        value += 5;
    }
    
    // Quân bài số 2,3,4,6,7,8 có giá trị thấp hơn
    if (tile.type != TILE_HONOR && tile.value >= 2 && tile.value <= 8) {
        value += 2;
    }
    
    return value;
}

int evaluate_hand_strength(Player* player) {
    int strength = 0;
    
    // Đếm số cặp
    for (int i = 0; i < player->hand_size - 1; i++) {
        for (int j = i + 1; j < player->hand_size; j++) {
            if (is_same_tile(player->hand[i], player->hand[j])) {
                strength += 10;
            }
        }
    }
    
    // Đếm số bộ 3
    for (int i = 0; i < player->hand_size - 2; i++) {
        for (int j = i + 1; j < player->hand_size - 1; j++) {
            for (int k = j + 1; k < player->hand_size; k++) {
                if (is_same_tile(player->hand[i], player->hand[j]) && 
                    is_same_tile(player->hand[j], player->hand[k])) {
                    strength += 30;
                }
            }
        }
    }
    
    // Đếm số bộ liên tiếp
    for (int i = 0; i < player->hand_size - 2; i++) {
        for (int j = i + 1; j < player->hand_size - 1; j++) {
            for (int k = j + 1; k < player->hand_size; k++) {
                if (is_sequential(player->hand[i], player->hand[j]) && 
                    is_sequential(player->hand[j], player->hand[k])) {
                    strength += 20;
                }
            }
        }
    }
    
    return strength;
}

void sort_tiles_by_value(Player* player, TileEvaluation* evaluations) {
    // Sắp xếp bubble sort theo giá trị tăng dần
    for (int i = 0; i < player->hand_size - 1; i++) {
        for (int j = 0; j < player->hand_size - i - 1; j++) {
            if (evaluations[j].value > evaluations[j + 1].value) {
                TileEvaluation temp = evaluations[j];
                evaluations[j] = evaluations[j + 1];
                evaluations[j + 1] = temp;
            }
        }
    }
}

bool should_keep_tile(Tile tile, Player* player) {
    int value = evaluate_tile_value(tile, player);
    return value > 15; // Giữ lại quân bài có giá trị cao
}

bool is_good_chi_opportunity(Player* player, Tile tile) {
    // Chi nếu có ít nhất 2 quân bài liên tiếp
    int sequential_count = 0;
    for (int i = 0; i < player->hand_size; i++) {
        if (is_sequential(player->hand[i], tile)) {
            sequential_count++;
        }
    }
    return sequential_count >= 2;
}

bool is_good_pon_opportunity(Player* player, Tile tile) {
    // Pon nếu có ít nhất 2 quân bài giống nhau
    return count_tiles_in_hand(player, tile) >= 2;
}

bool is_good_kan_opportunity(Player* player, Tile tile) {
    // Kan nếu có ít nhất 3 quân bài giống nhau
    return count_tiles_in_hand(player, tile) >= 3;
} 