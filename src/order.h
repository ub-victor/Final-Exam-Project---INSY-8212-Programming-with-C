#ifndef ORDER_H
#define ORDER_H

#include "menu.h"

#define MAX_ORDER_ITEMS 50
#define MAX_ORDERS_HISTORY 1000
#define VAT_RATE 0.18      // Add this
#define SERVICE_CHARGE_RATE 0.05  // Add this

// Structure for items in current cart
typedef struct {
    int menu_id;
    char name[MAX_NAME_LEN];
    float unit_price;
    int quantity;
    float line_total;
} CartItem;

// Structure for finalized orders
typedef struct {
    CartItem items[MAX_ORDER_ITEMS];
    int item_count;
    char timestamp[20];
    float subtotal;
    float vat;
    float service_charge;
    float discount;
    float grand_total;
    char promo_code[20];
} FinalizedOrder;

// Cart management
void init_cart();
int add_to_cart(int menu_id, int quantity);
int remove_from_cart(int index);
void clear_cart();
float calculate_subtotal();
int get_cart_item_count();
CartItem* get_cart_items();

// Order history
void finalize_current_order(const char* promo_code);
int get_order_history_count();
FinalizedOrder* get_order_history();

// File operations
void save_orders_to_file();     // Add these declarations
void load_orders_from_file();

// Reporting
void generate_sales_report(int* total_orders, float* total_sales, 
                          float* highest_bill, char* best_seller);

#endif