#include "order.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <strings.h>
#include <sys/stat.h>

static CartItem current_cart[MAX_ORDER_ITEMS];
static int cart_item_count = 0;
static FinalizedOrder order_history[MAX_ORDERS_HISTORY];
static int order_history_count = 0;
static const char* ORDERS_FILE = "data/orders.dat";

// Static helper function to ensure data directory exists
static void ensure_data_dir() {
    struct stat st = {0};
    if (stat("data", &st) == -1) {
        mkdir("data", 0700);
    }
}

// File operations prototypes
void save_orders_to_file();
void load_orders_from_file();

// Cart Management
void init_cart() {
    cart_item_count = 0;
    ensure_data_dir();
    load_orders_from_file();
}

int add_to_cart(int menu_id, int quantity) {
    if (cart_item_count >= MAX_ORDER_ITEMS || quantity <= 0) {
        return 0;
    }
    
    // Find menu item
    MenuItem* item = find_menu_item(menu_id);
    if (item == NULL) {
        return 0;
    }
    
    // Check if already in cart (update quantity)
    for (int i = 0; i < cart_item_count; i++) {
        if (current_cart[i].menu_id == menu_id) {
            current_cart[i].quantity += quantity;
            current_cart[i].line_total = current_cart[i].unit_price * current_cart[i].quantity;
            return 1;
        }
    }
    
    // Add new item to cart
    CartItem new_item;
    new_item.menu_id = menu_id;
    strncpy(new_item.name, item->name, MAX_NAME_LEN - 1);
    new_item.name[MAX_NAME_LEN - 1] = '\0';
    new_item.unit_price = item->price;
    new_item.quantity = quantity;
    new_item.line_total = item->price * quantity;
    
    current_cart[cart_item_count++] = new_item;
    return 1;
}

int remove_from_cart(int index) {
    if (index < 0 || index >= cart_item_count) {
        return 0;
    }
    
    // Shift items
    for (int i = index; i < cart_item_count - 1; i++) {
        current_cart[i] = current_cart[i + 1];
    }
    cart_item_count--;
    return 1;
}

void clear_cart() {
    cart_item_count = 0;
}

float calculate_subtotal() {
    float subtotal = 0;
    for (int i = 0; i < cart_item_count; i++) {
        subtotal += current_cart[i].line_total;
    }
    return subtotal;
}

int get_cart_item_count() {
    return cart_item_count;
}

CartItem* get_cart_items() {
    return current_cart;
}

// Order History
void finalize_current_order(const char* promo_code) {
    if (cart_item_count == 0) return;
    
    FinalizedOrder order;
    
    // Copy cart items
    order.item_count = cart_item_count;
    for (int i = 0; i < cart_item_count; i++) {
        order.items[i] = current_cart[i];
    }
    
    // Calculate bill
    float subtotal = calculate_subtotal();
    
    // Apply promo code
    float discount_rate = 0;
    if (promo_code != NULL && strlen(promo_code) > 0) {
        if (strcasecmp(promo_code, "MEAL10") == 0) discount_rate = 0.10;
        else if (strcasecmp(promo_code, "VIP20") == 0) discount_rate = 0.20;
    }
    
    order.subtotal = subtotal;
    order.discount = subtotal * discount_rate;
    float after_discount = subtotal - order.discount;
    order.vat = after_discount * VAT_RATE;
    order.service_charge = after_discount * SERVICE_CHARGE_RATE;
    order.grand_total = after_discount + order.vat + order.service_charge;
    
    if (promo_code != NULL) {
        strncpy(order.promo_code, promo_code, 19);
        order.promo_code[19] = '\0';
    } else {
        order.promo_code[0] = '\0';
    }
    
    // Set timestamp
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(order.timestamp, 20, "%Y-%m-%d %H:%M:%S", t);
    
    // Add to history
    if (order_history_count < MAX_ORDERS_HISTORY) {
        order_history[order_history_count++] = order;
        save_orders_to_file();
    }
    
    // Clear cart
    clear_cart();
}

int get_order_history_count() {
    return order_history_count;
}

FinalizedOrder* get_order_history() {
    return order_history;
}

// File Operations
void save_orders_to_file() {
    ensure_data_dir();
    FILE* file = fopen(ORDERS_FILE, "wb");
    if (file == NULL) {
        perror("Error saving orders");
        return;
    }
    
    fwrite(&order_history_count, sizeof(int), 1, file);
    for (int i = 0; i < order_history_count; i++) {
        fwrite(&order_history[i], sizeof(FinalizedOrder), 1, file);
    }
    
    fclose(file);
}

void load_orders_from_file() {
    ensure_data_dir();
    FILE* file = fopen(ORDERS_FILE, "rb");
    if (file == NULL) {
        return; // No orders file yet
    }
    
    // Read order count
    int count;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return;
    }
    
    // Read each order
    order_history_count = 0;
    for (int i = 0; i < count && i < MAX_ORDERS_HISTORY; i++) {
        if (fread(&order_history[order_history_count], sizeof(FinalizedOrder), 1, file) == 1) {
            order_history_count++;
        }
    }
    
    fclose(file);
}

// Sales Reporting - FIXED to handle empty data
void generate_sales_report(int* total_orders, float* total_sales, 
                          float* highest_bill, char* best_seller) {
    *total_orders = order_history_count;
    *total_sales = 0;
    *highest_bill = 0;
    
    // Default best seller
    strncpy(best_seller, "No sales yet", 99);
    best_seller[99] = '\0';
    
    if (order_history_count == 0) {
        return;
    }
    
    // Count item sales
    typedef struct {
        char name[MAX_NAME_LEN];
        int quantity;
    } ItemSales;
    
    ItemSales item_counts[200];
    int item_count = 0;
    
    for (int i = 0; i < order_history_count; i++) {
        FinalizedOrder* order = &order_history[i];
        
        // Update totals
        *total_sales += order->grand_total;
        
        // Update highest bill
        if (order->grand_total > *highest_bill) {
            *highest_bill = order->grand_total;
        }
        
        // Count item quantities
        for (int j = 0; j < order->item_count; j++) {
            CartItem* item = &order->items[j];
            
            int found = 0;
            for (int k = 0; k < item_count; k++) {
                if (strcmp(item_counts[k].name, item->name) == 0) {
                    item_counts[k].quantity += item->quantity;
                    found = 1;
                    break;
                }
            }
            
            if (!found && item_count < 200) {
                strncpy(item_counts[item_count].name, item->name, MAX_NAME_LEN - 1);
                item_counts[item_count].name[MAX_NAME_LEN - 1] = '\0';
                item_counts[item_count].quantity = item->quantity;
                item_count++;
            }
        }
    }
    
    // Find best seller
    if (item_count > 0) {
        int max_quantity = 0;
        int best_index = 0;
        
        for (int i = 0; i < item_count; i++) {
            if (item_counts[i].quantity > max_quantity) {
                max_quantity = item_counts[i].quantity;
                best_index = i;
            }
        }
        strncpy(best_seller, item_counts[best_index].name, 99);
        best_seller[99] = '\0';
    }
}

// NEW FUNCTION: Clear all orders
void clear_all_orders() {
    order_history_count = 0;
    save_orders_to_file();
}