#include <iostream>
#include "inventory.h"
#include "validation.h"
#include "fileops.h"
using namespace std;

int main()
{   
    int choice;
    do
    {
        cout << "*******************************" << endl;
        cout << "* Inventory Management System *" << endl;
        cout << "*******************************" << endl << endl << endl;
        cout << "1] Add new item" << endl;
        cout << "2] Display all items" << endl;
        cout << "3] Search an item" << endl;
        cout << "4] Update an item" << endl;
        cout << "5] View total inventory value" << endl;
        cout << "6] Save Inventory to File" << endl;
        cout << "7] Exit" << endl << endl;
        cout << "-----------------------------------------------------------" << endl << endl;
        cout << "Choose an action: " << endl;
        cin >> choice;
        cin.ignore(1000, '\n');
        if(numeric_validation()) 
        {
            cout << "Invalid input. You entered a non-numeric input. Please type a number from the menu:" << endl << endl;
            continue;
        }
            
        switch(choice)
        {
            case 1:
                add_item();
                break;
            case 2: 
                display_all_items();
                break;
            case 3:
                search_item();
                break;
            case 4:
                update_item();
                break;
            case 5:
                calculate_total_inventory_value();
                break;
            case 6:
                save_to_file();
                break;
            case 7:
                cout << "Exiting program. Thank you for using the Inventory Management System. Goodbye O7." << endl << endl;
                break;
            default:
                cout << "Invalid choice. Please type a number from the menu: " << endl <<endl;
        }
    }
    while (choice != 7);

    return 0;
}
