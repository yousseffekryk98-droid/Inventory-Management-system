#include "validation.h"
#include "item.h"

bool numeric_validation() 
{
    if (cin.fail()) 
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a numeric value." << endl;
        return true;
    }
    return false;
}

bool cancel(int cancellation_value)
{
    if(cancellation_value == -1)
    {
        cout << "Cancelled action. Returning to menu." << endl;
        return true;
    }
    else
        return false;
}

bool cancel(string cancellation_value)
{
    if(cancellation_value == "-1")
    {
        cout << "Cancelled action. Returning to menu." << endl;
        return true;
    }
    else
        return false;
}

bool duplicate(int duplicate_num, const int* inventory_ptr, int item_count)
{
    const item* inv = (const item*)inventory_ptr;
    for(int i = 0; i < item_count; i++)
    {
        if(inv[i].id == duplicate_num)
        {
            cout << "Error: ID " << duplicate_num << " already exists." << endl;
            return true;
        }
    }
    return false;
}

bool duplicate(string duplicate_name, const int* inventory_ptr, int item_count)
{
    const item* inv = (const item*)inventory_ptr;
    for(int i = 0; i < item_count; i++)
    {
        if(inv[i].name == duplicate_name)
        {
            cout << "Error: Name " << duplicate_name << " already exists." << endl;
            return true;
        }
    }
    return false;
}
