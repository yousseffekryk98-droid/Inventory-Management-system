#ifndef VALIDATION_H
#define VALIDATION_H

#include <iostream>
#include <string>
using namespace std;

bool numeric_validation();
bool cancel(int cancellation_value);
bool cancel(string cancellation_value);
bool duplicate(int duplicate_num, const int* inventory, int item_count);
bool duplicate(string duplicate_name, const int* inventory, int item_count);

#endif
