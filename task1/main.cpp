#include "header.h"
#include <iostream>
#include <string>
#include <map>

using namespace std;

int main() {
    map<string, CellContent> warehouse;
    string command;
    
    cout << "Warehouse Management System\n";
    cout << "Commands: ADD <product> <quantity> <address>\n";
    cout << "          REMOVE <product> <quantity> <address>\n";
    cout << "          INFO\n";
    cout << "Example: ADD Apples 8 A1739\n\n";
    
    while (cin >> command) {
        if (command == "ADD") {
            string product, addrStr;
            int quantity;
            cin >> product >> quantity >> addrStr;
            
            Address addr;
            if (!parseAddress(addrStr, addr)) {
                cout << "Error: Invalid cell address" << endl;
                continue;
            }
            addItems(warehouse, product, quantity, addr);
            
        } else if (command == "REMOVE") {
            string product, addrStr;
            int quantity;
            cin >> product >> quantity >> addrStr;
            
            Address addr;
            if (!parseAddress(addrStr, addr)) {
                cout << "Error: Invalid cell address" << endl;
                continue;
            }
            removeItems(warehouse, product, quantity, addr);
            
        } else if (command == "INFO") {
            storageInfo(warehouse);
            
        } else {
            cout << "Use ADD, REMOVE, or INFO" << endl;
        }
    }
}