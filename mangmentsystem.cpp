//yousseffekry
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream> // Required for file operations
using namespace std;

struct item {string name; int id; int quantity; double price;};
int item_count = 0;
const int max_size = 100;
item inventory[max_size];

// --- YOUR EXISTING VALIDATION FUNCTIONS ---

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

bool duplicate(int duplicate_num)
{
    for(int i = 0; i < item_count; i++)
    {
        if(inventory[i].id == duplicate_num)
        {
            cout << "Error: ID " << duplicate_num << " already exists." << endl;
            return true;
        }
    }
    return false;
}

bool duplicate(string duplicate_name)
{
    for(int i = 0; i < item_count; i++)
    {
        if(inventory[i].name == duplicate_name)
        {
            cout << "Error: Name " << duplicate_name << " already exists." << endl;
            return true;
        }
    }
    return false;
}

// --- NEW SAVE FUNCTION (ADD THIS BEFORE ADD_ITEM) ---

void save_to_file()
{
    ofstream outFile("inventory_report.txt");
    if (outFile.is_open())
    {
        outFile << "------------ INVENTORY DATA REPORT ------------" << endl << endl;
        outFile << left << setw(20) << "ID" << setw(25) << "Name" << setw(20) << "Quantity" << setw(20) << "Price" << endl;
        outFile << "---------------------------------------------------------------------------" << endl;
        
        for(int i = 0; i < item_count; i++)
        {
            outFile << left << setw(20) << inventory[i].id << setw(25) << inventory[i].name 
                    << setw(20) << inventory[i].quantity << "$" << fixed << setprecision(2) << inventory[i].price << endl;
        }
        
        outFile.close();
        cout << "Inventory successfully saved to 'inventory_report.txt'!" << endl << endl;
    }
    else
    {
        cout << "Error: Could not create file." << endl;
    }
}

// --- YOUR EXISTING CORE FUNCTIONS --

void add_item()
{
    if(item_count >= 100)
    {
        cout << "Inventory is full! Cannot add more items." << endl << endl;
        return;
    }

    int temp_id;
    string temp_name;
    int temp_quantity;
    double temp_price;

    cout << endl << "------------ Adding a new item to inventory ------------" << endl << endl;

    cout << "Please enter item ID (or -1 to cancel): ";
    cin >> temp_id;
    if(numeric_validation() || cancel(temp_id) || duplicate(temp_id) || temp_id < -1) return;
    
    cin.ignore(1000, '\n'); 
    cout << "Please enter item name (or -1 to cancel): ";
    getline(cin, temp_name);
    if(cancel(temp_name) || duplicate(temp_name)) return;

    cout << "please enter item quantity (or -1 to cancel): ";
    cin >> temp_quantity;
    if(numeric_validation() || cancel(temp_quantity) || temp_quantity < -1) return; 

    cout << "Please enter item price (or -1 to cancel): ";
    cin >> temp_price;
    if(numeric_validation() || cancel((int)temp_price) || temp_price < 0) return;
    cout << endl;

    inventory[item_count].id = temp_id;
    inventory[item_count].name = temp_name;
    inventory[item_count].quantity = temp_quantity;
    inventory[item_count].price = temp_price;

    cout << "The item's ID is: " << inventory[item_count].id << endl;
    cout << "The item's name is: " << inventory[item_count].name << endl;
    cout << "The item's quantity is: " << inventory[item_count].quantity << endl;
    cout << "The item's price is: $" << fixed << setprecision(2) << inventory[item_count].price << endl << endl;


    item_count++;
    cout << "Current item count in inventory is: " << item_count << endl << endl;
    cout << "------------ A new item has been added ------------" << endl << endl << endl;
}

void display_all_items()
{
    cout << endl << "------------ Displaying all items in inventory ------------" << endl << endl;

    if(item_count == 0)
    {
        cout << "Inventory is empty. No items to display" << endl << endl;
        return;
    }

    cout << "---------------------------------------------------------------------------" << endl;
    cout << left << setw(20) << "ID" << setw(25) << "Name" << setw(20) << "Quantity" << setw(20) << "Price" << endl;

    for(int i = 0; i < item_count; i++)
    {
        cout << left << setw(20) << inventory[i].id << setw(25) << inventory[i].name 
             << setw(20) << inventory[i].quantity << "$" << fixed << setprecision(2) << inventory[i].price << endl;
    }
    cout << "---------------------------------------------------------------------------" << endl << endl << endl;

}

void search_item()
{
    cout << endl << "------------ Searching for an item in the inventory ------------" << endl;
    cout << "     (Please note that the search by name option is case sensitive)" << endl << endl; 

    if(item_count == 0)
    {
        cout << "Inventory is empty. No items to search" << endl << endl;
        return;
    }


    int search_choice;
    cout << "1] Search by ID" << endl;
    cout << "2] Search by name" << endl;
    cout << "3] Exit to main menu" << endl;
    cout << endl << "Choose a search option: ";
    cin >> search_choice;
    

    bool found = false;

    switch(search_choice)
    {
        case 1:
        {
            int search_id;
            cout << "Enter item's ID: " << endl;
            cin >> search_id;
            if(numeric_validation() || cancel(search_id) || search_id < -1) return;

            for(int i = 0; i < item_count; i++)
            {
                if(inventory[i].id == search_id)
                {
                    cout << endl << "Item found!" << endl;
                    cout << "---------------------------------------------------------------------------" << endl;
                    cout << left << setw(20) << "ID" << setw(25) << "Name" << setw(20) << "Quantity" << "Price" << endl;
                    
                    cout << left << setw(20) << inventory[i].id << setw(25) << inventory[i].name 
                         << setw(20) << inventory[i].quantity << "$" << fixed << setprecision(2) << inventory[i].price << endl;
                    cout << "---------------------------------------------------------------------------" << endl << endl;

                    found = true;
                    break;
                }
                
            }
            break;

        }
            
        case 2:
        {
            string search_name;
            cin.ignore(1000, '\n');
            cout <<"Enter item's name: " << endl;
            getline(cin , search_name);
            if(cancel(search_name)) return;
            

            for(int i = 0; i < item_count; i++)
            {
                if(inventory[i].name == search_name)
                {
                    cout << endl << "Item found!" << endl;
                    cout <<  "---------------------------------------------------------------------------" << endl;
                    cout << left << setw(20) << "ID" << setw(25) << "Name" << setw(20) << "Quantity" << "Price" << endl;
                    
                    cout << left << setw(20) << inventory[i].id << setw(25) << inventory[i].name 
                         << setw(20) << inventory[i].quantity << "$" << fixed << setprecision(2) << inventory[i].price << endl;
                    cout << "---------------------------------------------------------------------------" << endl << endl;

                    found = true;
                    break;
                }

            }
            break;
        }
        case 3:
        {
            cout << "Returning to main menu" << endl << endl;
            return;
        }
        default:
            cout << "Invalid search choice. Please enter a number from the menu.";
           
    }
    if (!found) 
    {
        cout << "Error: No matching item found in the inventory." << endl << endl;
    }
}
// omar hany
void update_item()
{
    cout << endl << "------------ Updating an item in inventory ------------"  << endl << endl;

    if(item_count == 0)
    {
        cout << "Inventory is empty. No items to update." << endl << endl;
        return;
    }

    int search_id;
    cout << "Enter the ID of the item you want to update (or -1 to cancel): ";
    cin >> search_id;
    if(numeric_validation() || cancel(search_id) || search_id < -1) return;

    int index = -1;
    for(int i = 0; i < item_count; i++)
    {
        if(inventory[i].id == search_id)
        {
            index = i;
            break;
        }
    }

    if(index == -1)
    {
        cout << "Error: Item ID " << search_id << " not found." << endl;
        return;
    }

    cout << "Item found: " << inventory[index].name << " (Current Quantity: " 
         << inventory[index].quantity << ", Current Price: $" << fixed << setprecision(2) << inventory[index].price << ")" << endl;

    int update_choice;
    cout << "1] Update Quantity" << endl;
    cout << "2] Update Price" << endl;
    cout << "3] Update Both" << endl;
    cout << "4] Cancel" << endl;
    cout << "Choose an option: ";
    cin >> update_choice;
    if(numeric_validation()) return;

    switch(update_choice)
    {
        case 1:
        {
            int temp_quantity;
            cout << "Enter new quantity (or -1 to cancel): ";
            cin >> temp_quantity;
            if(numeric_validation() || cancel(temp_quantity) || temp_quantity < -1) return;
            
            inventory[index].quantity = temp_quantity;
            cout << "Item's quantity updated to: " << inventory[index].quantity << endl;
            break;
        }
        case 2:
        {
            double temp_price;
            cout << "Enter new price (or -1 to cancel): ";
            cin >> temp_price;
            if(numeric_validation() || cancel((int)temp_price) || temp_price < 0) return;
            
            inventory[index].price = temp_price; 
            cout << "Item's price updated to: $" << fixed << setprecision(2) << inventory[index].price << endl;
            break;
        }
        case 3:
        {
            int temp_quantity;
            double temp_price;
            
            cout << "Enter new quantity (or -1 to cancel): ";
            cin >> temp_quantity;
            if(numeric_validation() || cancel(temp_quantity) || temp_quantity < -1) return;

            cout << "Enter new price (or -1 to cancel): ";
            cin >> temp_price;
            if(numeric_validation() || cancel((int)temp_price) || temp_price < 0) return;

            inventory[index].quantity = temp_quantity;
            inventory[index].price = temp_price;
            
            cout << "Item's quantity updated to: " << inventory[index].quantity 
                 << " and price updated to: $" << fixed << setprecision(2) << inventory[index].price << endl;
            break;
        }
        case 4:
        {
            cout << "Update cancelled." << endl;
            return;
        }
        default:
        {
            cout << "Invalid choice." << endl;
            return;
        }
    }

    cout << "------------ Item updated successfully! ------------" << endl << endl;
}

void calculate_total_inventory_value()
{
    cout << endl << "------------ Calculating Total Inventory Value ------------" << endl << endl;

    if(item_count == 0)
    {
        cout << "Inventory is empty. Total value is $0.00" << endl;
        return;
    }

    double total_inventory_value = 0.0;

    for(int i = 0; i < item_count; i++)
    {
        double item_total = inventory[i].quantity * inventory[i].price;
        total_inventory_value += item_total;
    }

    cout << "Total items in stock: " << item_count << endl;
    cout << "The total value of all items in the inventory is: $" << fixed << setprecision(2) << total_inventory_value << endl;
    cout << "-----------------------------------------------------------" << endl << endl;
}

// --- UPDATED MAIN ---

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
        cout << "6] Save Inventory to File" << endl; // Added Option
        cout << "7] Exit" << endl << endl; // Moved Exit to 7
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
            case 6: // New Case
                save_to_file();
                break;
            case 7: // Changed from 6 to 7
                cout << "Exiting program. Thank you for using the Inventory Management System. Goodbye O7." << endl << endl;
                break;
            default:
                cout << "Invalid choice. Please type a number from the menu: " << endl <<endl;
        }
    }
    while (choice != 7); // Changed from 6 to 7


    return 0;
}