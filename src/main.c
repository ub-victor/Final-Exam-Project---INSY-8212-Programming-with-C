#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "order.h"
#include "billing.h"

// Global widgets
GtkWidget *menu_table;
GtkWidget *cart_table;
GtkWidget *status_label;
GtkWidget *total_label;
GtkListStore *menu_store;
GtkListStore *cart_store;

// Function prototypes for callbacks
void on_add_menu_item_clicked(GtkButton *button, gpointer data);
void on_view_order_history_clicked(GtkButton *button, gpointer data);
void on_add_to_cart_clicked(GtkButton *button, gpointer data);
void on_remove_from_cart_clicked(GtkButton *button, gpointer data);
void on_calculate_bill_clicked(GtkButton *button, gpointer data);
void on_finalize_order_clicked(GtkButton *button, gpointer data);
void on_search_item_clicked(GtkButton *button, gpointer data);
void on_show_sales_report_clicked(GtkButton *button, gpointer data);
void on_show_highest_price_clicked(GtkButton *button, gpointer data);
void refresh_menu_table();
void refresh_cart_table();

// Refresh menu table with data - SIMPLE VERSION
void refresh_menu_table() {
    gtk_list_store_clear(menu_store);
    
    MenuItem *items = get_all_menu_items();
    int count = get_menu_count();
    
    for (int i = 0; i < count; i++) {
        GtkTreeIter iter;
        char price_str[30]; // Increased buffer size
        
        // Highlight premium items in the price string
        if (items[i].is_premium) {
            snprintf(price_str, sizeof(price_str), "🔥 $%.2f 🔥", items[i].price);
        } else {
            snprintf(price_str, sizeof(price_str), "$%.2f", items[i].price);
        }
        
        gtk_list_store_append(menu_store, &iter);
        gtk_list_store_set(menu_store, &iter,
                          0, items[i].id,
                          1, items[i].name,
                          2, items[i].category,
                          3, price_str,
                          -1);
    }
}

// Refresh cart table
void refresh_cart_table() {
    gtk_list_store_clear(cart_store);
    
    CartItem *cart_items = get_cart_items();
    int count = get_cart_item_count();
    float subtotal = calculate_subtotal();
    
    for (int i = 0; i < count; i++) {
        GtkTreeIter iter;
        char price_str[20], total_str[20];
        snprintf(price_str, sizeof(price_str), "$%.2f", cart_items[i].unit_price);
        snprintf(total_str, sizeof(total_str), "$%.2f", cart_items[i].line_total);
        
        gtk_list_store_append(cart_store, &iter);
        gtk_list_store_set(cart_store, &iter,
                          0, cart_items[i].menu_id,
                          1, cart_items[i].name,
                          2, price_str,
                          3, cart_items[i].quantity,
                          4, total_str,
                          -1);
    }
    
    // Update total label
    char total_text[50];
    snprintf(total_text, sizeof(total_text), "Subtotal: $%.2f", subtotal);
    gtk_label_set_text(GTK_LABEL(total_label), total_text);
}

// Main window creation
static void activate(GtkApplication *app, gpointer user_data) {
    (void)user_data; // Suppress unused parameter warning
    
    // Load data from files
    load_menu_from_file();
    
    // Create main window
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Restaurant Ordering System - Final Exam");
    gtk_window_set_default_size(GTK_WINDOW(window), 1200, 700);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    
    // Create main container (vertical box)
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), main_box);
    
    // ========== TOP SECTION: Header ==========
    GtkWidget *header_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(main_box), header_box, FALSE, FALSE, 10);
    
    GtkWidget *title_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(title_label), 
        "<span size='x-large' weight='bold'>🍽️ Restaurant Ordering &amp; Billing System</span>\n"
        "<span size='small'>INSY 8212: Programming with C - Final Exam Project</span>");
    gtk_box_pack_start(GTK_BOX(header_box), title_label, FALSE, FALSE, 0);
    
    // ========== MIDDLE SECTION: Menu & Cart Tables ==========
    GtkWidget *tables_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(main_box), tables_box, TRUE, TRUE, 10);
    
    // Left panel: Menu Table
    GtkWidget *menu_frame = gtk_frame_new("📋 MENU ITEMS (Premium items show 🔥)");
    gtk_box_pack_start(GTK_BOX(tables_box), menu_frame, TRUE, TRUE, 5);
    
    // Create scrolled window for menu table
    GtkWidget *menu_scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(menu_scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(menu_frame), menu_scrolled);
    
    // Create menu table (TreeView)
    menu_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, 
                                     G_TYPE_STRING, G_TYPE_STRING);
    menu_table = gtk_tree_view_new_with_model(GTK_TREE_MODEL(menu_store));
    
    // Add columns to menu table
    GtkTreeViewColumn *columns[4];
    columns[0] = gtk_tree_view_column_new_with_attributes("ID", 
        gtk_cell_renderer_text_new(), "text", 0, NULL);
    columns[1] = gtk_tree_view_column_new_with_attributes("Name", 
        gtk_cell_renderer_text_new(), "text", 1, NULL);
    columns[2] = gtk_tree_view_column_new_with_attributes("Category", 
        gtk_cell_renderer_text_new(), "text", 2, NULL);
    columns[3] = gtk_tree_view_column_new_with_attributes("Price", 
        gtk_cell_renderer_text_new(), "text", 3, NULL);
    
    for (int i = 0; i < 4; i++) {
        gtk_tree_view_append_column(GTK_TREE_VIEW(menu_table), columns[i]);
    }
    
    gtk_container_add(GTK_CONTAINER(menu_scrolled), menu_table);
    
    // Right panel: Order Cart
    GtkWidget *cart_frame = gtk_frame_new("🛒 ORDER CART");
    gtk_box_pack_start(GTK_BOX(tables_box), cart_frame, TRUE, TRUE, 5);
    
    GtkWidget *cart_scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(cart_scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(cart_frame), cart_scrolled);
    
    cart_store = gtk_list_store_new(5, G_TYPE_INT, G_TYPE_STRING, 
                                     G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    cart_table = gtk_tree_view_new_with_model(GTK_TREE_MODEL(cart_store));
    
    // Add columns to cart table
    GtkTreeViewColumn *cart_columns[5];
    cart_columns[0] = gtk_tree_view_column_new_with_attributes("ID", 
        gtk_cell_renderer_text_new(), "text", 0, NULL);
    cart_columns[1] = gtk_tree_view_column_new_with_attributes("Name", 
        gtk_cell_renderer_text_new(), "text", 1, NULL);
    cart_columns[2] = gtk_tree_view_column_new_with_attributes("Unit Price", 
        gtk_cell_renderer_text_new(), "text", 2, NULL);
    cart_columns[3] = gtk_tree_view_column_new_with_attributes("Qty", 
        gtk_cell_renderer_text_new(), "text", 3, NULL);
    cart_columns[4] = gtk_tree_view_column_new_with_attributes("Total", 
        gtk_cell_renderer_text_new(), "text", 4, NULL);
    
    for (int i = 0; i < 5; i++) {
        gtk_tree_view_append_column(GTK_TREE_VIEW(cart_table), cart_columns[i]);
    }
    
    gtk_container_add(GTK_CONTAINER(cart_scrolled), cart_table);
    
    // ========== BOTTOM SECTION: Control Buttons ==========
    GtkWidget *controls_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(main_box), controls_box, FALSE, FALSE, 10);
    
    // Create buttons for all main functions
    struct {
        const char *label;
        GCallback callback;
        const char *tooltip;
    } buttons[] = {
        {"➕ Add Menu Item", G_CALLBACK(on_add_menu_item_clicked), "Feature 1: Add new menu items"},
        {"🔍 Search Item", G_CALLBACK(on_search_item_clicked), "Feature 8: Search menu by ID/Name"},
        {"➡️ Add to Cart", G_CALLBACK(on_add_to_cart_clicked), "Feature 3: Add selected item to cart"},
        {"❌ Remove Item", G_CALLBACK(on_remove_from_cart_clicked), "Feature 4: Remove from cart"},
        {"🧮 Calculate Bill", G_CALLBACK(on_calculate_bill_clicked), "Feature 5 & 6: Bill + Promo codes"},
        {"✅ Finalize Order", G_CALLBACK(on_finalize_order_clicked), "Feature 7: Complete order"},
        {"📜 Order History", G_CALLBACK(on_view_order_history_clicked), "Feature 9: View all orders"},
        {"📊 Sales Report", G_CALLBACK(on_show_sales_report_clicked), "Feature 10: Generate report"},
        {"🏆 Highest Price", G_CALLBACK(on_show_highest_price_clicked), "Show highest priced item"}
    };
    
    for (int i = 0; i < 9; i++) {
        GtkWidget *btn = gtk_button_new_with_label(buttons[i].label);
        g_signal_connect(btn, "clicked", buttons[i].callback, NULL);
        gtk_widget_set_tooltip_text(btn, buttons[i].tooltip);
        gtk_box_pack_start(GTK_BOX(controls_box), btn, TRUE, TRUE, 5);
    }
    
    // Status and total display
    GtkWidget *status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(main_box), status_box, FALSE, FALSE, 5);
    
    status_label = gtk_label_new("✅ Ready - All 10 Features Implemented");
    total_label = gtk_label_new("Total: $0.00");
    
    gtk_box_pack_start(GTK_BOX(status_box), status_label, TRUE, TRUE, 5);
    gtk_box_pack_end(GTK_BOX(status_box), total_label, FALSE, FALSE, 5);
    
    // Initialize and refresh tables
    refresh_menu_table();
    refresh_cart_table();
    
    gtk_widget_show_all(window);
}

int main(int argc, char **argv) {
    GtkApplication *app;
    int status;
    
    // Initialize data systems
    init_menu_system();
    init_cart();
    
    // NOTE: Comment out the next line for COMPLETELY DYNAMIC data (starts empty)
    // Uncomment if you want to start with sample data for testing
    // init_sample_data_if_empty();
    
    // Create GTK application
    app = gtk_application_new("com.restaurant.system", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    
    // Save data before exit
    save_menu_to_file();
    
    return status;
}