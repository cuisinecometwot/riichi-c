#ifndef RULES_H
#define RULES_H

#include "player.h"
#include "tiles.h"

// Các loại yaku (hand patterns)
typedef enum {
    YAKU_RIICHI = 1,
    YAKU_TSUMO = 2,
    YAKU_PINFU = 3,
    YAKU_TANYAO = 4,
    YAKU_YAKUHAI = 5,
    YAKU_CHANTA = 6,
    YAKU_JUNCHAN = 7,
    YAKU_HONITSU = 8,
    YAKU_CHINITSU = 9,
    YAKU_TOITOI = 10,
    YAKU_SANSHOKU = 11,
    YAKU_ITTSU = 12,
    YAKU_CHANTAIYAO = 13,
    YAKU_SANSHOKU_DOUJUN = 14,
    YAKU_IKKITSUUKAN = 15,
    YAKU_HONROUTOU = 16,
    YAKU_SANSHOKU_DOUKOU = 17,
    YAKU_SUANKOU = 18,
    YAKU_SUUSHIHOU = 19,
    YAKU_TSUUIISOU = 20,
    YAKU_CHINROUTOU = 21,
    YAKU_RYUUIISOU = 22,
    YAKU_CHUURENPOU = 23,
    YAKU_TENHOU = 24,
    YAKU_CHIHOU = 25,
    YAKU_KOKUSHIMUSOU = 26,
    YAKU_SUUKANTSU = 27,
    YAKU_DAISANGEN = 28,
    YAKU_DAISUUSHII = 29
} YakuType;

// Cấu trúc yaku
typedef struct {
    YakuType type;
    int han;
    const char* name;
    const char* description;
} Yaku;

// Cấu trúc hand evaluation
typedef struct {
    Yaku yaku_list[20];
    int yaku_count;
    int total_han;
    int fu;
    int score;
    bool is_valid;
} HandEvaluation;

// Hàm kiểm tra yaku
HandEvaluation evaluate_hand(Player* player, Tile winning_tile, bool is_tsumo);
bool check_riichi_conditions(Player* player);
bool check_tsumo_conditions(Player* player);
bool check_ron_conditions(Player* player, Tile discarded_tile);

// Hàm tính điểm
int calculate_fu(Player* player, Tile winning_tile, bool is_tsumo);
int calculate_score(int han, int fu, bool is_tsumo, bool is_dealer);
int calculate_han(HandEvaluation* evaluation);

// Hàm kiểm tra các pattern cụ thể
bool is_pinfu(Player* player, Tile winning_tile, bool is_tsumo);
bool is_tanyao(Player* player);
bool is_yakuhai(Player* player, int round_wind, int player_wind);
bool is_chanta(Player* player);
bool is_junchan(Player* player);
bool is_honitsu(Player* player);
bool is_chinitsu(Player* player);
bool is_toitoi(Player* player);
bool is_sanshoku(Player* player);
bool is_ittsu(Player* player);
bool is_chanta_yao(Player* player);
bool is_sanshoku_doujun(Player* player);
bool is_ikkitsuukan(Player* player);
bool is_honroutou(Player* player);
bool is_sanshoku_doukou(Player* player);
bool is_suankou(Player* player, bool is_tsumo);
bool is_suushihou(Player* player);
bool is_tsuuiisou(Player* player);
bool is_chinroutou(Player* player);
bool is_ryuuiisou(Player* player);
bool is_chuurenpou(Player* player);
bool is_kokushimusou(Player* player);

// Hàm tiện ích
bool is_yaochuuhai(Tile tile);
bool is_sangenpai(Tile tile);
bool is_kazehai(Tile tile);
bool is_round_wind(Tile tile, int round_wind);
bool is_player_wind(Tile tile, int player_wind);

#endif // RULES_H 