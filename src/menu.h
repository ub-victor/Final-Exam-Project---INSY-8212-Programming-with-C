#ifndef MENU_H
#define MENU_H

#define MAX_ITEMS 200
#define MAX_NAME_LEN 100
#define MAX_CAT_LEN 20
#define PREMIUM_THRESHOLD 10000.0

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char category[MAX_CAT_LEN]; // "Food", "Drink", or "Dessert"
    float price;
    int is_premium; // 1 if price > PREMIUM_THRESHOLD
} MenuItem;

// Function prototypes
void init_menu_system();
int add_menu_item(MenuItem item);
int remove_menu_item(int id);
MenuItem* find_menu_item(int id);
MenuItem* find_menu_item_by_name(const char* name);
MenuItem* get_highest_priced_item();  // NEW
MenuItem* get_menu_item_at(int index); // NEW
int get_menu_count();
MenuItem* get_all_menu_items();
void save_menu_to_file();
void load_menu_from_file();
void clear_all_menu_items();  // NEW

#endif