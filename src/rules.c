#include "rules.h"
#include <string.h>

HandEvaluation evaluate_hand(Player* player, Tile winning_tile, bool is_tsumo) {
    HandEvaluation evaluation;
    evaluation.yaku_count = 0;
    evaluation.total_han = 0;
    evaluation.fu = calculate_fu(player, winning_tile, is_tsumo);
    evaluation.score = 0;
    evaluation.is_valid = false;
    
    // Kiểm tra các yaku cơ bản
    if (is_tsumo) {
        evaluation.yaku_list[evaluation.yaku_count].type = YAKU_TSUMO;
        evaluation.yaku_list[evaluation.yaku_count].han = 1;
        evaluation.yaku_list[evaluation.yaku_count].name = "Tsumo";
        evaluation.yaku_list[evaluation.yaku_count].description = "Self-draw";
        evaluation.yaku_count++;
    }
    
    if (player->is_riichi) {
        evaluation.yaku_list[evaluation.yaku_count].type = YAKU_RIICHI;
        evaluation.yaku_list[evaluation.yaku_count].han = 1;
        evaluation.yaku_list[evaluation.yaku_count].name = "Riichi";
        evaluation.yaku_list[evaluation.yaku_count].description = "Ready hand";
        evaluation.yaku_count++;
    }
    
    if (is_pinfu(player, winning_tile, is_tsumo)) {
        evaluation.yaku_list[evaluation.yaku_count].type = YAKU_PINFU;
        evaluation.yaku_list[evaluation.yaku_count].han = 1;
        evaluation.yaku_list[evaluation.yaku_count].name = "Pinfu";
        evaluation.yaku_list[evaluation.yaku_count].description = "All simples";
        evaluation.yaku_count++;
    }
    
    if (is_tanyao(player)) {
        evaluation.yaku_list[evaluation.yaku_count].type = YAKU_TANYAO;
        evaluation.yaku_list[evaluation.yaku_count].han = 1;
        evaluation.yaku_list[evaluation.yaku_count].name = "Tanyao";
        evaluation.yaku_list[evaluation.yaku_count].description = "All simples";
        evaluation.yaku_count++;
    }
    
    // Tính tổng han
    evaluation.total_han = calculate_han(&evaluation);
    evaluation.score = calculate_score(evaluation.total_han, evaluation.fu, is_tsumo, player->is_dealer);
    evaluation.is_valid = evaluation.total_han > 0;
    
    return evaluation;
}

bool check_riichi_conditions(Player* player) {
    // Kiểm tra điều kiện để có thể riichi
    if (player->is_riichi) return false;
    if (player->meld_count > 0) return false;
    if (player->hand_size != 13) return false;
    
    // TODO: Kiểm tra xem có thể tạo thành hand hợp lệ không
    return true;
}

bool check_tsumo_conditions(Player* player) {
    // Kiểm tra điều kiện để có thể tsumo
    if (player->hand_size != 14) return false;
    
    // TODO: Kiểm tra xem có thể tạo thành hand hợp lệ không
    return false;
}

bool check_ron_conditions(Player* player, Tile discarded_tile) {
    // Kiểm tra điều kiện để có thể ron
    if (player->hand_size != 13) return false;
    
    // TODO: Kiểm tra xem có thể tạo thành hand hợp lệ không
    return false;
}

int calculate_fu(Player* player, Tile winning_tile, bool is_tsumo) {
    int fu = 20; // Base fu
    
    // Tsumo fu
    if (is_tsumo) {
        fu += 2;
    }
    
    // TODO: Tính fu dựa trên các meld và pair
    // Đây là implementation đơn giản
    
    return fu;
}

int calculate_score(int han, int fu, bool is_tsumo, bool is_dealer) {
    int base_points = 0;
    
    if (han >= 13) {
        // Yakuman
        base_points = 32000;
    } else if (han >= 11) {
        // Sanbaiman
        base_points = 24000;
    } else if (han >= 8) {
        // Baiman
        base_points = 16000;
    } else if (han >= 6) {
        // Haneman
        base_points = 12000;
    } else if (han >= 5) {
        // Mangan
        base_points = 8000;
    } else {
        // Tính điểm theo fu
        base_points = fu * (1 << (han + 2));
        if (base_points > 8000) base_points = 8000;
    }
    
    // Điều chỉnh theo dealer
    if (is_dealer) {
        base_points = (int)(base_points * 1.5);
    }
    
    return base_points;
}

int calculate_han(HandEvaluation* evaluation) {
    int total_han = 0;
    for (int i = 0; i < evaluation->yaku_count; i++) {
        total_han += evaluation->yaku_list[i].han;
    }
    return total_han;
}

bool is_pinfu(Player* player, Tile winning_tile, bool is_tsumo) {
    // Pinfu: hand không có fu, chỉ có runs
    // TODO: Implement proper pinfu checking
    return false;
}

bool is_tanyao(Player* player) {
    // Tanyao: chỉ có quân bài số 2-8
    for (int i = 0; i < player->hand_size; i++) {
        if (is_yaochuuhai(player->hand[i])) {
            return false;
        }
    }
    
    for (int i = 0; i < player->meld_count; i++) {
        for (int j = 0; j < player->melds[i].tile_count; j++) {
            if (is_yaochuuhai(player->melds[i].tiles[j])) {
                return false;
            }
        }
    }
    
    return true;
}

bool is_yakuhai(Player* player, int round_wind, int player_wind) {
    // Yakuhai: có 3 quân dragon hoặc wind
    int dragon_count = 0;
    int wind_count = 0;
    
    // Đếm trong hand
    for (int i = 0; i < player->hand_size; i++) {
        if (is_sangenpai(player->hand[i])) {
            dragon_count++;
        } else if (is_kazehai(player->hand[i])) {
            if (is_round_wind(player->hand[i], round_wind) || 
                is_player_wind(player->hand[i], player_wind)) {
                wind_count++;
            }
        }
    }
    
    // Đếm trong melds
    for (int i = 0; i < player->meld_count; i++) {
        for (int j = 0; j < player->melds[i].tile_count; j++) {
            if (is_sangenpai(player->melds[i].tiles[j])) {
                dragon_count++;
            } else if (is_kazehai(player->melds[i].tiles[j])) {
                if (is_round_wind(player->melds[i].tiles[j], round_wind) || 
                    is_player_wind(player->melds[i].tiles[j], player_wind)) {
                    wind_count++;
                }
            }
        }
    }
    
    return dragon_count >= 3 || wind_count >= 3;
}

bool is_chanta(Player* player) {
    // TODO: Implement chanta checking
    return false;
}

bool is_junchan(Player* player) {
    // TODO: Implement junchan checking
    return false;
}

bool is_honitsu(Player* player) {
    // TODO: Implement honitsu checking
    return false;
}

bool is_chinitsu(Player* player) {
    // TODO: Implement chinitsu checking
    return false;
}

bool is_toitoi(Player* player) {
    // TODO: Implement toitoi checking
    return false;
}

bool is_sanshoku(Player* player) {
    // TODO: Implement sanshoku checking
    return false;
}

bool is_ittsu(Player* player) {
    // TODO: Implement ittsu checking
    return false;
}

bool is_chanta_yao(Player* player) {
    // TODO: Implement chanta yao checking
    return false;
}

bool is_sanshoku_doujun(Player* player) {
    // TODO: Implement sanshoku doujun checking
    return false;
}

bool is_ikkitsuukan(Player* player) {
    // TODO: Implement ikkitsuukan checking
    return false;
}

bool is_honroutou(Player* player) {
    // TODO: Implement honroutou checking
    return false;
}

bool is_sanshoku_doukou(Player* player) {
    // TODO: Implement sanshoku doukou checking
    return false;
}

bool is_suankou(Player* player, bool is_tsumo) {
    // TODO: Implement suankou checking
    return false;
}

bool is_suushihou(Player* player) {
    // TODO: Implement suushihou checking
    return false;
}

bool is_tsuuiisou(Player* player) {
    // TODO: Implement tsuuiisou checking
    return false;
}

bool is_chinroutou(Player* player) {
    // TODO: Implement chinroutou checking
    return false;
}

bool is_ryuuiisou(Player* player) {
    // TODO: Implement ryuuiisou checking
    return false;
}

bool is_chuurenpou(Player* player) {
    // TODO: Implement chuurenpou checking
    return false;
}

bool is_kokushimusou(Player* player) {
    // TODO: Implement kokushimusou checking
    return false;
}

bool is_yaochuuhai(Tile tile) {
    if (tile.type == TILE_HONOR) {
        return true;
    }
    return tile.value == 1 || tile.value == 9;
}

bool is_sangenpai(Tile tile) {
    if (tile.type != TILE_HONOR) {
        return false;
    }
    return tile.value >= HONOR_HAKU && tile.value <= HONOR_CHUN;
}

bool is_kazehai(Tile tile) {
    if (tile.type != TILE_HONOR) {
        return false;
    }
    return tile.value >= HONOR_EAST && tile.value <= HONOR_NORTH;
}

bool is_round_wind(Tile tile, int round_wind) {
    if (!is_kazehai(tile)) {
        return false;
    }
    return tile.value == round_wind;
}

bool is_player_wind(Tile tile, int player_wind) {
    if (!is_kazehai(tile)) {
        return false;
    }
    return tile.value == player_wind;
} 