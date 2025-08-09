#ifndef UI_H
#define UI_H

#include "player.h"
#include "tiles.h"
#include "game.h"
#include <gtk/gtk.h>

// Cấu trúc UI chính
typedef struct {
    GtkWidget *window;
    GtkWidget *main_box;
    GtkWidget *game_area;
    GtkWidget *player_hand_area;
    GtkWidget *ai_hands_area;
    GtkWidget *discard_area;
    GtkWidget *wall_area;
    GtkWidget *control_area;
    GtkWidget *message_label;
    GtkWidget *action_buttons[5]; // Chi, Pon, Kan, Ron, Pass
    GtkWidget *hand_buttons[14];  // Buttons cho bài trong tay
    GtkWidget *riichi_button;
    GtkWidget *quit_button;
    GtkWidget *draw_tile_button;
    
    // Callback data
    Game *game;
    int selected_tile_index;
    bool waiting_for_tile_selection;
    bool waiting_for_action;
    Tile last_discarded_tile;
    int action_callback_player;
    
    // Drawing context
    cairo_surface_t *tile_surface;
    int tile_width;
    int tile_height;
} GameUI;

// Màu sắc cho GTK
#define COLOR_MANZU_RED 0.8
#define COLOR_MANZU_GREEN 0.2
#define COLOR_MANZU_BLUE 0.2

#define COLOR_PINZU_RED 0.2
#define COLOR_PINZU_GREEN 0.8
#define COLOR_PINZU_BLUE 0.2

#define COLOR_SOUZU_RED 0.2
#define COLOR_SOUZU_GREEN 0.2
#define COLOR_SOUZU_BLUE 0.8

#define COLOR_HAKU_RED 1.0
#define COLOR_HAKU_GREEN 1.0
#define COLOR_HAKU_BLUE 1.0

#define COLOR_HATSU_RED 0.2
#define COLOR_HATSU_GREEN 0.8
#define COLOR_HATSU_BLUE 0.2

#define COLOR_CHUN_RED 0.8
#define COLOR_CHUN_GREEN 0.2
#define COLOR_CHUN_BLUE 0.2

#define COLOR_HONOR_RED 1.0
#define COLOR_HONOR_GREEN 1.0
#define COLOR_HONOR_BLUE 0.0

// Hàm khởi tạo và kết thúc UI
GameUI* create_game_ui(Game* game);
void init_ui(GameUI* ui);
void cleanup_ui(GameUI* ui);
void setup_colors();

// Hàm vẽ giao diện
void draw_game_board(GameUI* ui);
void draw_player_hand(GameUI* ui);
void draw_ai_hands(GameUI* ui);
void draw_discard_area(GameUI* ui);
void draw_wall_area(GameUI* ui);
void draw_tile_ui(cairo_t* cr, Tile tile, int x, int y, int width, int height, bool highlight);
void draw_melds(GameUI* ui, Player* player, int y, int x);

// Hàm tương tác
void show_message(GameUI* ui, const char* message);
void show_action_menu(GameUI* ui, Player* player, Tile discarded_tile);
void show_hand_selection(GameUI* ui, Player* player);
void hide_action_buttons(GameUI* ui);
void hide_hand_buttons(GameUI* ui);
void update_button_states(GameUI* ui);
void highlight_buttons(GameUI* ui);

// Callback functions
void on_tile_button_clicked(GtkWidget* widget, gpointer data);
void on_action_button_clicked(GtkWidget* widget, gpointer data);
void on_riichi_button_clicked(GtkWidget* widget, gpointer data);
void on_draw_tile_button_clicked(GtkWidget* widget, gpointer data);
void on_quit_button_clicked(GtkWidget* widget, gpointer data);
gboolean on_draw(GtkWidget* widget, cairo_t* cr, gpointer data);
gboolean on_game_area_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data);

// Hàm tiện ích
void clear_screen(GameUI* ui);
void refresh_screen(GameUI* ui);
void get_tile_color(Tile tile, double* r, double* g, double* b);
const char* get_tile_symbol(Tile tile);

#endif // UI_H 