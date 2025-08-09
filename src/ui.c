#include "ui.h"
#include "rules.h"
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <gtk/gtk.h>

GameUI* create_game_ui(Game* game) {
    GameUI* ui = malloc(sizeof(GameUI));
    ui->game = game;
    ui->selected_tile_index = -1;
    ui->waiting_for_tile_selection = false;
    ui->waiting_for_action = false;
    ui->action_callback_player = -1;
    ui->tile_width = 40;
    ui->tile_height = 60;
    ui->tile_surface = NULL;
    return ui;
}

void init_ui(GameUI* ui) {
    gtk_init(NULL, NULL);
    
    // Add CSS styling for highlighted buttons
    GtkCssProvider* provider = gtk_css_provider_new();
    const char* css = 
        ".highlight-button {\n"
        "    background-color: #4CAF50;\n"
        "    color: white;\n"
        "    border: 2px solid #45a049;\n"
        "    font-weight: bold;\n"
        "}\n"
        ".normal-button {\n"
        "    background-color: #f0f0f0;\n"
        "    color: black;\n"
        "    border: 1px solid #ccc;\n"
        "}\n"
        ".normal-button:disabled {\n"
        "    background-color: #cccccc;\n"
        "    color: #666666;\n"
        "}\n";
    gtk_css_provider_load_from_data(provider, css, -1, NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
    
    // Tạo cửa sổ chính
    ui->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(ui->window), "Riichi Mahjong");
    gtk_window_set_default_size(GTK_WINDOW(ui->window), 1200, 800);
    g_signal_connect(ui->window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    // Tạo layout chính
    ui->main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(ui->window), ui->main_box);
    
    // Tạo vùng thông tin người chơi
    GtkWidget* info_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(ui->main_box), info_box, FALSE, FALSE, 5);
    
    for (int i = 0; i < 4; i++) {
        char info_text[100];
        snprintf(info_text, sizeof(info_text), "%s: %d", 
                ui->game->players[i]->name, ui->game->players[i]->score);
        GtkWidget* label = gtk_label_new(info_text);
        gtk_box_pack_start(GTK_BOX(info_box), label, TRUE, TRUE, 5);
    }
    
    // Tạo vùng game chính
    ui->game_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(ui->game_area, 1000, 400);
    g_signal_connect(ui->game_area, "draw", G_CALLBACK(on_draw), ui);
    g_signal_connect(ui->game_area, "button-press-event", G_CALLBACK(on_game_area_button_press), ui);
    gtk_widget_add_events(ui->game_area, GDK_BUTTON_PRESS_MASK);
    gtk_box_pack_start(GTK_BOX(ui->main_box), ui->game_area, TRUE, TRUE, 5);
    
    // Tạo vùng điều khiển
    ui->control_area = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(ui->main_box), ui->control_area, FALSE, FALSE, 5);
    
    // Tạo buttons cho bài trong tay
    GtkWidget* hand_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
    gtk_box_pack_start(GTK_BOX(ui->control_area), hand_box, TRUE, TRUE, 5);
    
    for (int i = 0; i < 14; i++) {
        char button_text[10];
        snprintf(button_text, sizeof(button_text), "%d", i + 1);
        ui->hand_buttons[i] = gtk_button_new_with_label(button_text);
        gtk_widget_set_size_request(ui->hand_buttons[i], 40, 60);
        g_signal_connect(ui->hand_buttons[i], "clicked", 
                        G_CALLBACK(on_tile_button_clicked), ui);
        gtk_box_pack_start(GTK_BOX(hand_box), ui->hand_buttons[i], FALSE, FALSE, 2);
        gtk_widget_hide(ui->hand_buttons[i]);
    }
    
    // Tạo action buttons
    GtkWidget* action_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(ui->control_area), action_box, FALSE, FALSE, 5);
    
    const char* action_names[] = {"Chi", "Pon", "Kan", "Ron", "Pass"};
    for (int i = 0; i < 5; i++) {
        ui->action_buttons[i] = gtk_button_new_with_label(action_names[i]);
        g_signal_connect(ui->action_buttons[i], "clicked", 
                        G_CALLBACK(on_action_button_clicked), ui);
        gtk_box_pack_start(GTK_BOX(action_box), ui->action_buttons[i], FALSE, FALSE, 2);
        gtk_widget_hide(ui->action_buttons[i]);
    }
    
    // Tạo Riichi button
    ui->riichi_button = gtk_button_new_with_label("Riichi");
    g_signal_connect(ui->riichi_button, "clicked", 
                    G_CALLBACK(on_riichi_button_clicked), ui);
    gtk_box_pack_start(GTK_BOX(ui->control_area), ui->riichi_button, FALSE, FALSE, 5);
    
    // Tạo Draw Tile button
    ui->draw_tile_button = gtk_button_new_with_label("Draw Tile");
    g_signal_connect(ui->draw_tile_button, "clicked", 
                    G_CALLBACK(on_draw_tile_button_clicked), ui);
    gtk_box_pack_start(GTK_BOX(ui->control_area), ui->draw_tile_button, FALSE, FALSE, 5);
    
    // Tạo Quit button
    ui->quit_button = gtk_button_new_with_label("Quit");
    g_signal_connect(ui->quit_button, "clicked", 
                    G_CALLBACK(on_quit_button_clicked), ui);
    gtk_box_pack_start(GTK_BOX(ui->control_area), ui->quit_button, FALSE, FALSE, 5);
    
    // Tạo message label
    ui->message_label = gtk_label_new("Welcome to Riichi Mahjong!");
    gtk_box_pack_start(GTK_BOX(ui->main_box), ui->message_label, FALSE, FALSE, 5);
    
    gtk_widget_show_all(ui->window);
}

void cleanup_ui(GameUI* ui) {
    if (ui->tile_surface) {
        cairo_surface_destroy(ui->tile_surface);
    }
    free(ui);
}

void setup_colors() {
    // Colors are handled by GTK/Cairo
}

gboolean on_draw(GtkWidget* widget, cairo_t* cr, gpointer data) {
    GameUI* ui = (GameUI*)data;
    draw_game_board(ui);
    return FALSE;
}

void draw_game_board(GameUI* ui) {
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    
    // Clear background
    cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
    cairo_paint(cr);
    
    // Draw section labels
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);
    
    // AI Hands section
    cairo_move_to(cr, 50, 30);
    cairo_show_text(cr, "AI Hands:");
    
    // Discard Area section
    cairo_move_to(cr, 400, 30);
    cairo_show_text(cr, "Discard Area:");
    
    // Wall section
    cairo_move_to(cr, 800, 30);
    cairo_show_text(cr, "Wall:");
    
    // Player Hand section
    cairo_move_to(cr, 50, 480);
    cairo_show_text(cr, "Your Hand:");
    
    // Draw AI hands
    draw_ai_hands(ui);
    
    // Draw discard area
    draw_discard_area(ui);
    
    // Draw wall area
    draw_wall_area(ui);
    
    // Draw player hand
    draw_player_hand(ui);
    
    cairo_destroy(cr);
    
    // Update button states after drawing
    highlight_buttons(ui);
}

void draw_player_hand(GameUI* ui) {
    Player* player = ui->game->players[0];
    int start_x = 50;
    int y = 500; // Move down to avoid overlap
    
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    
    // Draw hand tiles
    for (int i = 0; i < player->hand_size; i++) {
        int x = start_x + i * (ui->tile_width + 8); // Increased spacing
        bool highlight = (ui->waiting_for_tile_selection && i == ui->selected_tile_index);
        draw_tile_ui(cr, player->hand[i], x, y, ui->tile_width, ui->tile_height, highlight);
        
        // Add clickable area for each tile
        if (ui->waiting_for_tile_selection) {
            // Draw a subtle border to indicate clickable area
            cairo_set_source_rgb(cr, 1.0, 1.0, 0.0);
            cairo_set_line_width(cr, 2.0);
            cairo_rectangle(cr, x-2, y-2, ui->tile_width+4, ui->tile_height+4);
            cairo_stroke(cr);
        }
    }
    
    // Draw melds
    draw_melds(ui, player, y - 100, start_x);
    
    cairo_destroy(cr);
}

// Add mouse click handler
gboolean on_game_area_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data) {
    GameUI* ui = (GameUI*)data;
    
    if (event->button == 1 && ui->waiting_for_tile_selection) { // Left click
        int start_x = 50;
        int y = 500; // Updated position
        
        // Check if click is in player hand area
        if (event->y >= y && event->y <= y + ui->tile_height) {
            for (int i = 0; i < ui->game->players[0]->hand_size; i++) {
                int x = start_x + i * (ui->tile_width + 8); // Updated spacing
                if (event->x >= x && event->x <= x + ui->tile_width) {
                    // Tile clicked
                    ui->selected_tile_index = i;
                    hide_hand_buttons(ui);
                    
                    // Handle tile selection - discard the selected tile
                    if (ui->selected_tile_index >= 0 && ui->selected_tile_index < ui->game->players[0]->hand_size) {
                        Player* player = ui->game->players[0];
                        Tile discarded_tile = remove_tile_from_hand(player, ui->selected_tile_index);
                        game_discard_tile(ui->game, 0, discarded_tile);
                        
                        show_message(ui, "Tile discarded. Waiting for other players...");
                        draw_game_board(ui);
                        
                        // Move to next player
                        next_player(ui->game);
                        
                        // Reset waiting state
                        ui->waiting_for_tile_selection = false;
                        
                        // Update button states
                        highlight_buttons(ui);
                    }
                    return TRUE;
                }
            }
        }
    }
    
    return FALSE;
}

void draw_ai_hands(GameUI* ui) {
    int start_x = 50;
    int start_y = 50;
    
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    
    for (int i = 1; i < 4; i++) {
        Player* player = ui->game->players[i];
        int y = start_y + (i - 1) * 100; // Increased spacing
        
        // Draw AI hand (hidden tiles)
        for (int j = 0; j < player->hand_size; j++) {
            int x = start_x + j * (ui->tile_width + 5);
            // Draw back of tile
            cairo_set_source_rgb(cr, 0.3, 0.3, 0.3);
            cairo_rectangle(cr, x, y, ui->tile_width, ui->tile_height);
            cairo_fill(cr);
            cairo_set_source_rgb(cr, 0.7, 0.7, 0.7);
            cairo_rectangle(cr, x, y, ui->tile_width, ui->tile_height);
            cairo_stroke(cr);
        }
        
        // Draw melds for AI
        if (player->meld_count > 0) {
            draw_melds(ui, player, y + ui->tile_height + 10, start_x);
        }
    }
    
    cairo_destroy(cr);
}

void draw_discard_area(GameUI* ui) {
    int start_x = 400;
    int start_y = 50;
    
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    
    for (int p = 0; p < 4; p++) {
        Player* player = ui->game->players[p];
        int y = start_y + p * 100; // Increased spacing
        
        // Draw label for each player's discard area
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
        cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 12);
        char label[50]; // Increased buffer size
        snprintf(label, sizeof(label), "%s's discards:", player->name);
        cairo_move_to(cr, start_x - 150, y + ui->tile_height/2);
        cairo_show_text(cr, label);
        
        // Draw discarded tiles
        for (int i = 0; i < player->discard_count && i < 12; i++) { // Limit to 12 tiles per row
            int row = i / 6;
            int col = i % 6;
            int x = start_x + col * (ui->tile_width + 5);
            int tile_y = y + row * (ui->tile_height + 5);
            draw_tile_ui(cr, player->discard_pile[i], x, tile_y, ui->tile_width, ui->tile_height, false);
        }
    }
    
    cairo_destroy(cr);
}

void draw_wall_area(GameUI* ui) {
    int start_x = 800;
    int start_y = 50;
    
    // Draw wall tiles count
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 16);
    
    char wall_text[50];
    snprintf(wall_text, sizeof(wall_text), "Wall: %d tiles", ui->game->wall_count);
    cairo_move_to(cr, start_x, start_y);
    cairo_show_text(cr, wall_text);
    
    // Draw some wall tiles
    int display_count = (ui->game->wall_count > 10) ? 10 : ui->game->wall_count;
    for (int i = 0; i < display_count; i++) {
        int x = start_x + i * (ui->tile_width + 5);
        int y = start_y + 30;
        draw_tile_ui(cr, ui->game->wall_tiles[i], x, y, ui->tile_width, ui->tile_height, false);
    }
    
    cairo_destroy(cr);
}

void draw_tile_ui(cairo_t* cr, Tile tile, int x, int y, int width, int height, bool highlight) {
    if (!cr) {
        // Không thể tạo cairo context mà không có widget
        return;
    }
    
    // Set tile color
    double r, g, b;
    get_tile_color(tile, &r, &g, &b);
    
    if (highlight) {
        cairo_set_source_rgb(cr, 1.0, 1.0, 0.0); // Yellow highlight
    } else {
        cairo_set_source_rgb(cr, r, g, b);
    }
    
    // Draw tile background
    cairo_rectangle(cr, x, y, width, height);
    cairo_fill(cr);
    
    // Draw tile border
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
    cairo_rectangle(cr, x, y, width, height);
    cairo_stroke(cr);
    
    // Draw tile symbol
    const char* symbol = get_tile_symbol(tile);
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 14);
    
    cairo_text_extents_t extents;
    cairo_text_extents(cr, symbol, &extents);
    int text_x = x + (width - extents.width) / 2;
    int text_y = y + (height + extents.height) / 2;
    
    cairo_move_to(cr, text_x, text_y);
    cairo_show_text(cr, symbol);
}

void draw_melds(GameUI* ui, Player* player, int y, int x) {
    if (player->meld_count == 0) return;
    
    cairo_t* cr = gdk_cairo_create(gtk_widget_get_window(ui->game_area));
    
    // Draw melds label
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 10);
    char meld_label[20];
    snprintf(meld_label, sizeof(meld_label), "Melds:");
    cairo_move_to(cr, x - 50, y - 5);
    cairo_show_text(cr, meld_label);
    
    for (int i = 0; i < player->meld_count; i++) {
        int meld_x = x + i * 120; // Increased spacing between melds
        
        // Draw meld background
        cairo_set_source_rgba(cr, 0.2, 0.2, 0.2, 0.5);
        cairo_rectangle(cr, meld_x - 5, y - 5, player->melds[i].tile_count * (ui->tile_width + 2) + 10, ui->tile_height + 10);
        cairo_fill(cr);
        
        for (int j = 0; j < player->melds[i].tile_count; j++) {
            int tile_x = meld_x + j * (ui->tile_width + 2);
            draw_tile_ui(cr, player->melds[i].tiles[j], tile_x, y, ui->tile_width, ui->tile_height, false);
        }
    }
    
    cairo_destroy(cr);
}

void show_message(GameUI* ui, const char* message) {
    gtk_label_set_text(GTK_LABEL(ui->message_label), message);
    gtk_widget_queue_draw(ui->game_area);
}

void show_action_menu(GameUI* ui, Player* player, Tile discarded_tile) {
    ui->waiting_for_action = true;
    ui->last_discarded_tile = discarded_tile;
    
    // Show action buttons
    for (int i = 0; i < 5; i++) {
        gtk_widget_show(ui->action_buttons[i]);
    }
    
    // Update button states and highlight
    highlight_buttons(ui);
    
    show_message(ui, "Choose an action for the discarded tile");
}

void show_hand_selection(GameUI* ui, Player* player) {
    ui->waiting_for_tile_selection = true;
    ui->selected_tile_index = -1;
    
    // Show hand buttons (optional - for backup)
    for (int i = 0; i < player->hand_size; i++) {
        gtk_widget_show(ui->hand_buttons[i]);
    }
    
    show_message(ui, "Select a tile to discard (click directly on tiles)");
    draw_game_board(ui); // Redraw to show clickable areas
}

void hide_action_buttons(GameUI* ui) {
    for (int i = 0; i < 5; i++) {
        gtk_widget_hide(ui->action_buttons[i]);
    }
    ui->waiting_for_action = false;
}

void hide_hand_buttons(GameUI* ui) {
    for (int i = 0; i < 14; i++) {
        gtk_widget_hide(ui->hand_buttons[i]);
    }
    ui->waiting_for_tile_selection = false;
}

void update_button_states(GameUI* ui) {
    Player* player = ui->game->players[0];
    
    // Check Riichi conditions
    if (check_riichi_conditions(player) && !player->is_riichi) {
        gtk_widget_set_sensitive(ui->riichi_button, TRUE);
        gtk_style_context_add_class(gtk_widget_get_style_context(ui->riichi_button), "highlight-button");
        gtk_style_context_remove_class(gtk_widget_get_style_context(ui->riichi_button), "normal-button");
    } else {
        gtk_widget_set_sensitive(ui->riichi_button, FALSE);
        gtk_style_context_remove_class(gtk_widget_get_style_context(ui->riichi_button), "highlight-button");
        gtk_style_context_add_class(gtk_widget_get_style_context(ui->riichi_button), "normal-button");
    }
    
    // Check Draw Tile conditions
    if (player->hand_size < 14 && ui->game->wall_count > 0) {
        gtk_widget_set_sensitive(ui->draw_tile_button, TRUE);
        gtk_style_context_add_class(gtk_widget_get_style_context(ui->draw_tile_button), "highlight-button");
        gtk_style_context_remove_class(gtk_widget_get_style_context(ui->draw_tile_button), "normal-button");
    } else {
        gtk_widget_set_sensitive(ui->draw_tile_button, FALSE);
        gtk_style_context_remove_class(gtk_widget_get_style_context(ui->draw_tile_button), "highlight-button");
        gtk_style_context_add_class(gtk_widget_get_style_context(ui->draw_tile_button), "normal-button");
    }
    
    // Check action buttons if there's a discarded tile
    if (ui->waiting_for_action) {
        for (int i = 0; i < 5; i++) {
            bool can_action = false;
            
            switch (i) {
                case 0: // Chi
                    can_action = can_chi(player, ui->last_discarded_tile);
                    break;
                case 1: // Pon
                    can_action = can_pon(player, ui->last_discarded_tile);
                    break;
                case 2: // Kan
                    can_action = can_kan(player, ui->last_discarded_tile);
                    break;
                case 3: // Ron
                    can_action = can_ron(player, ui->last_discarded_tile);
                    break;
                case 4: // Pass
                    can_action = true; // Always can pass
                    break;
            }
            
            if (can_action) {
                gtk_widget_set_sensitive(ui->action_buttons[i], TRUE);
                gtk_style_context_add_class(gtk_widget_get_style_context(ui->action_buttons[i]), "highlight-button");
                gtk_style_context_remove_class(gtk_widget_get_style_context(ui->action_buttons[i]), "normal-button");
            } else {
                gtk_widget_set_sensitive(ui->action_buttons[i], FALSE);
                gtk_style_context_remove_class(gtk_widget_get_style_context(ui->action_buttons[i]), "highlight-button");
                gtk_style_context_add_class(gtk_widget_get_style_context(ui->action_buttons[i]), "normal-button");
            }
        }
    }
}

void highlight_buttons(GameUI* ui) {
    // This function will be called after any game state change
    update_button_states(ui);
    
    // Force redraw of buttons
    for (int i = 0; i < 5; i++) {
        gtk_widget_queue_draw(ui->action_buttons[i]);
    }
    gtk_widget_queue_draw(ui->riichi_button);
    gtk_widget_queue_draw(ui->draw_tile_button);
}

// Callback functions
void on_tile_button_clicked(GtkWidget* widget, gpointer data) {
    GameUI* ui = (GameUI*)data;
    
    // Find which button was clicked
    for (int i = 0; i < 14; i++) {
        if (widget == ui->hand_buttons[i]) {
            if (ui->waiting_for_tile_selection) {
                ui->selected_tile_index = i;
                hide_hand_buttons(ui);
                
                // Handle tile selection - discard the selected tile
                if (ui->selected_tile_index >= 0 && ui->selected_tile_index < ui->game->players[0]->hand_size) {
                    Player* player = ui->game->players[0];
                    Tile discarded_tile = remove_tile_from_hand(player, ui->selected_tile_index);
                    game_discard_tile(ui->game, 0, discarded_tile);
                    
                    show_message(ui, "Tile discarded. Waiting for other players...");
                    draw_game_board(ui);
                    
                    // Move to next player
                    next_player(ui->game);
                    
                    // Update button states
                    highlight_buttons(ui);
                }
            }
            break;
        }
    }
}

void on_action_button_clicked(GtkWidget* widget, gpointer data) {
    GameUI* ui = (GameUI*)data;
    
    // Find which action button was clicked
    for (int i = 0; i < 5; i++) {
        if (widget == ui->action_buttons[i]) {
            if (ui->waiting_for_action) {
                hide_action_buttons(ui);
                
                // Handle action selection
                switch (i) {
                    case 0: // Chi
                        show_message(ui, "Chi action selected");
                        break;
                    case 1: // Pon
                        show_message(ui, "Pon action selected");
                        break;
                    case 2: // Kan
                        show_message(ui, "Kan action selected");
                        break;
                    case 3: // Ron
                        show_message(ui, "Ron action selected");
                        break;
                    case 4: // Pass
                        show_message(ui, "Pass action selected");
                        break;
                }
            }
            break;
        }
    }
}

void on_riichi_button_clicked(GtkWidget* widget, gpointer data) {
    GameUI* ui = (GameUI*)data;
    Player* player = ui->game->players[0];
    
    if (check_riichi_conditions(player)) {
        player->is_riichi = true;
        ui->game->riichi_sticks++;
        show_message(ui, "Riichi declared!");
        highlight_buttons(ui);
    } else {
        show_message(ui, "Cannot declare Riichi!");
    }
}

void on_draw_tile_button_clicked(GtkWidget* widget, gpointer data) {
    GameUI* ui = (GameUI*)data;
    Player* player = ui->game->players[0];
    
    // Draw a tile if hand is not full
    if (player->hand_size < 14) {
        Tile drawn_tile = draw_tile(ui->game);
        add_tile_to_hand(player, drawn_tile);
        sort_hand(player);
        show_message(ui, "Tile drawn. Click on a tile to discard:");
        draw_game_board(ui);
        show_hand_selection(ui, player);
        highlight_buttons(ui);
    } else {
        show_message(ui, "Hand is full. Click on a tile to discard:");
        show_hand_selection(ui, player);
        highlight_buttons(ui);
    }
}

void on_quit_button_clicked(GtkWidget* widget, gpointer data) {
    GameUI* ui = (GameUI*)data;
    ui->game->state = GAME_STATE_END;
    gtk_main_quit();
}

void clear_screen(GameUI* ui) {
    gtk_widget_queue_draw(ui->game_area);
}

void refresh_screen(GameUI* ui) {
    gtk_widget_queue_draw(ui->game_area);
}

void get_tile_color(Tile tile, double* r, double* g, double* b) {
    if (tile.type == TILE_MANZU) {
        *r = COLOR_MANZU_RED;
        *g = COLOR_MANZU_GREEN;
        *b = COLOR_MANZU_BLUE;
    } else if (tile.type == TILE_PINZU) {
        *r = COLOR_PINZU_RED;
        *g = COLOR_PINZU_GREEN;
        *b = COLOR_PINZU_BLUE;
    } else if (tile.type == TILE_SOUZU) {
        *r = COLOR_SOUZU_RED;
        *g = COLOR_SOUZU_GREEN;
        *b = COLOR_SOUZU_BLUE;
    } else if (tile.type == TILE_HONOR) {
        if (tile.value == HONOR_HAKU) {
            *r = COLOR_HAKU_RED;
            *g = COLOR_HAKU_GREEN;
            *b = COLOR_HAKU_BLUE;
        } else if (tile.value == HONOR_HATSU) {
            *r = COLOR_HATSU_RED;
            *g = COLOR_HATSU_GREEN;
            *b = COLOR_HATSU_BLUE;
        } else if (tile.value == HONOR_CHUN) {
            *r = COLOR_CHUN_RED;
            *g = COLOR_CHUN_GREEN;
            *b = COLOR_CHUN_BLUE;
        } else {
            *r = COLOR_HONOR_RED;
            *g = COLOR_HONOR_GREEN;
            *b = COLOR_HONOR_BLUE;
        }
    } else {
        *r = 0.8;
        *g = 0.8;
        *b = 0.8;
    }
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