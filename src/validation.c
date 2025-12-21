#ifndef VALIDATION_H
#define VALIDATION_H

#include <gtk/gtk.h>
#include "menu.h"

int validate_menu_item(MenuItem *item);
int validate_quantity(int qty);
int validate_price(float price);
int validate_promo_code_format(const char *code);
void show_error_dialog(GtkWindow *parent, const char *message);
void show_success_dialog(GtkWindow *parent, const char *message);

#endif