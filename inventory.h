#ifndef INVENTORY_H
#define INVENTORY_H

#include "item.h"

extern item inventory[100];
extern int item_count;

void add_item();
void display_all_items();
void search_item();
void update_item();
void calculate_total_inventory_value();

#endif
