#include "fileops.h"
#include "inventory.h"
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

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
