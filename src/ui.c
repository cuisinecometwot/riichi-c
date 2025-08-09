#include "ui.h"
#include <string.h>
#include <unistd.h>

void init_ui() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    setup_colors();
    clear();
    refresh();
}

void cleanup_ui() {
    endwin();
}

void setup_colors() {
    if (has_colors()) {
        start_color();
        use_default_colors();
        
        // Định nghĩa các màu
        init_pair(COLOR_MANZU, COLOR_RED, COLOR_BLACK);
        init_pair(COLOR_PINZU, COLOR_GREEN, COLOR_BLACK);
        init_pair(COLOR_SOUZU, COLOR_BLUE, COLOR_BLACK);
        init_pair(COLOR_HAKU, COLOR_WHITE, COLOR_BLACK);
        init_pair(COLOR_HATSU, COLOR_GREEN, COLOR_BLACK);
        init_pair(COLOR_CHUN, COLOR_RED, COLOR_BLACK);
        init_pair(COLOR_HONOR, COLOR_YELLOW, COLOR_BLACK);
    }
}

void draw_game_board(Player* players[4], int current_player, Tile* wall_tiles, int wall_count) {
    clear();
    
    // Vẽ tiêu đề
    attron(A_BOLD);
    mvprintw(0, 0, "=== RIICHI MAHJONG ===");
    attroff(A_BOLD);
    
    // Vẽ tên người chơi
    mvprintw(2, 0, "Player: %s (Score: %d)", players[0]->name, players[0]->score);
    mvprintw(3, 0, "AI 1: %s (Score: %d)", players[1]->name, players[1]->score);
    mvprintw(4, 0, "AI 2: %s (Score: %d)", players[2]->name, players[2]->score);
    mvprintw(5, 0, "AI 3: %s (Score: %d)", players[3]->name, players[3]->score);
    
    // Vẽ bài của AI
    draw_ai_hand(players[1], AI_HAND_Y, 0, false);
    draw_ai_hand(players[2], AI_HAND_Y + 2, 0, false);
    draw_ai_hand(players[3], AI_HAND_Y + 4, 0, false);
    
    // Vẽ khu vực loại bài
    draw_discard_area(players);
    
    // Vẽ bài tường
    draw_wall_tiles(wall_tiles, wall_count, 10, 80);
    
    // Vẽ bài của người chơi
    draw_player_hand(players[0], PLAYER_HAND_Y, 0, current_player == 0);
    
    // Vẽ melds
    for (int i = 0; i < 4; i++) {
        int meld_y = (i == 0) ? PLAYER_HAND_Y - 3 : AI_HAND_Y + i * 2 - 1;
        draw_melds(players[i], meld_y, 60);
    }
    
    refresh();
}

void draw_player_hand(Player* player, int y, int x, bool is_current_player) {
    mvprintw(y, x, "Your hand:");
    if (is_current_player) {
        attron(A_BOLD);
        mvprintw(y, x + 20, " [YOUR TURN]");
        attroff(A_BOLD);
    }
    
    for (int i = 0; i < player->hand_size; i++) {
        int tile_x = x + i * 3;
        draw_tile_ui(player->hand[i], y + 1, tile_x, is_current_player);
    }
}

void draw_ai_hand(Player* player, int y, int x, bool show_tiles) {
    mvprintw(y, x, "%s's hand:", player->name);
    
    if (show_tiles) {
        for (int i = 0; i < player->hand_size; i++) {
            int tile_x = x + i * 3;
            draw_tile_ui(player->hand[i], y + 1, tile_x, false);
        }
    } else {
        // Chỉ hiển thị số lượng bài
        for (int i = 0; i < player->hand_size; i++) {
            mvprintw(y + 1, x + i * 3, "[]");
        }
    }
}

void draw_discard_area(Player* players[4]) {
    mvprintw(DISCARD_AREA_Y, DISCARD_AREA_X, "Discard Area:");
    
    for (int p = 0; p < 4; p++) {
        int start_y = DISCARD_AREA_Y + 1 + p * 3;
        mvprintw(start_y, DISCARD_AREA_X, "%s:", players[p]->name);
        
        for (int i = 0; i < players[p]->discard_count && i < 10; i++) {
            int tile_x = DISCARD_AREA_X + 10 + i * 3;
            draw_tile_ui(players[p]->discard_pile[i], start_y + 1, tile_x, false);
        }
    }
}

void draw_wall_tiles(Tile* wall_tiles, int wall_count, int y, int x) {
    mvprintw(y, x, "Wall tiles: %d", wall_count);
    
    // Hiển thị một số quân bài đầu tiên
    int display_count = (wall_count > 10) ? 10 : wall_count;
    for (int i = 0; i < display_count; i++) {
        int tile_x = x + i * 3;
        draw_tile_ui(wall_tiles[i], y + 1, tile_x, false);
    }
    
    if (wall_count > 10) {
        mvprintw(y + 1, x + 35, "...");
    }
}

void draw_tile_ui(Tile tile, int y, int x, bool highlight) {
    int color = get_tile_color(tile);
    const char* symbol = get_tile_symbol(tile);
    
    if (highlight) {
        attron(A_REVERSE);
    }
    
    if (color > 0) {
        attron(COLOR_PAIR(color));
    }
    
    mvprintw(y, x, "[%s]", symbol);
    
    if (color > 0) {
        attroff(COLOR_PAIR(color));
    }
    
    if (highlight) {
        attroff(A_REVERSE);
    }
}

void draw_melds(Player* player, int y, int x) {
    if (player->meld_count == 0) return;
    
    mvprintw(y, x, "Melds:");
    for (int i = 0; i < player->meld_count; i++) {
        int meld_x = x + i * 12;
        mvprintw(y + 1, meld_x, "(");
        
        for (int j = 0; j < player->melds[i].tile_count; j++) {
            draw_tile_ui(player->melds[i].tiles[j], y + 1, meld_x + 1 + j * 3, false);
        }
        
        mvprintw(y + 1, meld_x + 1 + player->melds[i].tile_count * 3, ")");
    }
}

int get_player_input(Player* player) {
    int ch = getch();
    
    switch (ch) {
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9': case '0':
            return ch - '0';
        case 'q': case 'Q':
            return -1; // Quit
        case 'r': case 'R':
            return -2; // Riichi
        case 'p': case 'P':
            return -3; // Pass
        default:
            return 0;
    }
}

void show_message(const char* message) {
    int y = SCREEN_HEIGHT - 3;
    mvprintw(y, 0, "Message: %s", message);
    refresh();
    sleep(2);
}

void show_action_menu(Player* player, Tile discarded_tile) {
    int y = SCREEN_HEIGHT - 5;
    mvprintw(y, 0, "Action menu for discarded tile:");
    draw_tile_ui(discarded_tile, y, 35, true);
    mvprintw(y + 1, 0, "1: Chi  2: Pon  3: Kan  4: Ron  5: Pass");
    refresh();
}

int show_hand_selection(Player* player) {
    mvprintw(SCREEN_HEIGHT - 2, 0, "Select tile to discard (1-%d): ", player->hand_size);
    refresh();
    return get_player_input(player);
}

void clear_screen() {
    clear();
}

void refresh_screen() {
    refresh();
}

int get_tile_color(Tile tile) {
    if (tile.type == TILE_MANZU) {
        return COLOR_MANZU;
    } else if (tile.type == TILE_PINZU) {
        return COLOR_PINZU;
    } else if (tile.type == TILE_SOUZU) {
        return COLOR_SOUZU;
    } else if (tile.type == TILE_HONOR) {
        if (tile.value == HONOR_HAKU) {
            return COLOR_HAKU;
        } else if (tile.value == HONOR_HATSU) {
            return COLOR_HATSU;
        } else if (tile.value == HONOR_CHUN) {
            return COLOR_CHUN;
        } else {
            return COLOR_HONOR;
        }
    }
    return 0;
}

const char* get_tile_symbol(Tile tile) {
    if (tile.type == TILE_HONOR) {
        return get_tile_display_string(tile);
    } else {
        static char buffer[4];
        snprintf(buffer, sizeof(buffer), "%d", tile.value);
        return buffer;
    }
} 