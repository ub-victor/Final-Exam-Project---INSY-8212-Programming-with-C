#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

static MenuItem menu_items[MAX_ITEMS];
static int menu_item_count = 0;
static const char* MENU_FILE = "data/menu.dat";

// Static helper function to ensure data directory exists
static void ensure_data_dir() {
    struct stat st = {0};
    if (stat("data", &st) == -1) {
        mkdir("data", 0700);
    }
}

void init_menu_system() {
    ensure_data_dir();
    load_menu_from_file();
}

int add_menu_item(MenuItem item) {
    if (menu_item_count >= MAX_ITEMS) {
        return 0; // Table full
    }
    
    // Check for duplicate ID
    for (int i = 0; i < menu_item_count; i++) {
        if (menu_items[i].id == item.id) {
            return 0; // ID already exists
        }
    }
    
    // Validate price
    if (item.price <= 0) {
        return 0;
    }
    
    // Validate name and category
    if (strlen(item.name) == 0 || strlen(item.category) == 0) {
        return 0;
    }
    
    // Set premium flag
    item.is_premium = (item.price > PREMIUM_THRESHOLD) ? 1 : 0;
    
    // Add to array
    menu_items[menu_item_count++] = item;
    
    // Save to file
    save_menu_to_file();
    
    return 1; // Success
}

int remove_menu_item(int id) {
    for (int i = 0; i < menu_item_count; i++) {
        if (menu_items[i].id == id) {
            // Shift all items after this one
            for (int j = i; j < menu_item_count - 1; j++) {
                menu_items[j] = menu_items[j + 1];
            }
            menu_item_count--;
            save_menu_to_file();
            return 1; // Success
        }
    }
    return 0; // Not found
}

MenuItem* find_menu_item(int id) {
    for (int i = 0; i < menu_item_count; i++) {
        if (menu_items[i].id == id) {
            return &menu_items[i];
        }
    }
    return NULL;
}

MenuItem* find_menu_item_by_name(const char* name) {
    for (int i = 0; i < menu_item_count; i++) {
        if (strcasecmp(menu_items[i].name, name) == 0) {
            return &menu_items[i];
        }
    }
    return NULL;
}

// NEW FUNCTION: Get highest priced item
MenuItem* get_highest_priced_item() {
    if (menu_item_count == 0) return NULL;
    
    MenuItem* highest = &menu_items[0];
    for (int i = 1; i < menu_item_count; i++) {
        if (menu_items[i].price > highest->price) {
            highest = &menu_items[i];
        }
    }
    return highest;
}

// NEW FUNCTION: Get item by index for sales report
MenuItem* get_menu_item_at(int index) {
    if (index < 0 || index >= menu_item_count) return NULL;
    return &menu_items[index];
}

int get_menu_count() {
    return menu_item_count;
}

MenuItem* get_all_menu_items() {
    return menu_items;
}

void save_menu_to_file() {
    ensure_data_dir();
    FILE* file = fopen(MENU_FILE, "wb");
    if (file == NULL) {
        perror("Error saving menu");
        return;
    }
    
    fwrite(&menu_item_count, sizeof(int), 1, file);
    for (int i = 0; i < menu_item_count; i++) {
        fwrite(&menu_items[i], sizeof(MenuItem), 1, file);
    }
    
    fclose(file);
}

void load_menu_from_file() {
    ensure_data_dir();
    FILE* file = fopen(MENU_FILE, "rb");
    if (file == NULL) {
        // File doesn't exist yet, start with empty menu
        menu_item_count = 0;
        return;
    }
    
    // Clear existing data
    menu_item_count = 0;
    
    // Read item count
    int count;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return;
    }
    
    // Read each item
    for (int i = 0; i < count && i < MAX_ITEMS; i++) {
        MenuItem item;
        if (fread(&item, sizeof(MenuItem), 1, file) == 1) {
            // Validate the loaded item
            if (item.price > 0 && strlen(item.name) > 0) {
                menu_items[menu_item_count++] = item;
            }
        }
    }
    
    fclose(file);
}

// NEW FUNCTION: Clear all menu items
void clear_all_menu_items() {
    menu_item_count = 0;
    save_menu_to_file();
}