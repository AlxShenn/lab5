#include <iostream>
#include "header.h"
#include <map>

using namespace std;

bool parseAddress(const string& addr, Address& outAddr) {
    if (addr.length() < 5) return false;

    outAddr.zone = addr[0];
    if (outAddr.zone != 'A') return false;

    size_t pos = 1;
    outAddr.rack = stoi(addr.substr(pos,2));
    pos += 2;
    outAddr.section = stoi(addr.substr(pos,1));
    pos += 1;
    outAddr.shelf = stoi(addr.substr(pos,1));

    return (outAddr.rack >= 1 && outAddr.rack <= RACKS &&
            outAddr.section >= 1 && outAddr.section <= SECTIONS &&
            outAddr.shelf >= 1 && outAddr.shelf <= SHELVES);
}

string makeKey(const Address& addr) {
    return string(1, addr.zone) + to_string(addr.rack) +
    to_string(addr.section) + to_string(addr.shelf);
}

void addItems(map<string, CellContent>& storage, 
    const string& product, int quantity, const Address& addr) {
        string key = makeKey(addr);
        if (quantity > MAX_UNITS_IN_CELL) {
            cout << "Error: cannot add more than" << MAX_UNITS_IN_CELL << "units to one cell!" << endl;
        }

        auto it = storage.find(key);
        if (it != storage.end()) {

            if (it->second.productName != product) {
                cout << "Error: there is another product in this cell(" << it->second.productName << ")" << endl;
            } else {
                int newItem = it->second.quantity + quantity;

                if (newItem > MAX_UNITS_IN_CELL) {
                    cout << "Error: cannot add more than" << MAX_UNITS_IN_CELL << "units to one cell!" << endl;
             
                } else {
                    it->second.quantity = newItem;

                    cout << "Added" << quantity << " " << product << " to " << 
                    addr.zone << addr.rack << addr.section << addr.shelf << endl;

                }
            }
        } else {
            storage[key] = {product,quantity};

            cout << "Added " << quantity << " " << product << " to " << 
            addr.zone << addr.rack << addr.section << addr.shelf << endl;
        }
    }

void removeItems(map<string, CellContent>& storage, const string& product,
    int quantity, const Address& addr) {
        string key = makeKey(addr);
        auto it = storage.find(key);

        if (it == storage.end()) {
            cout << "Error: cell is empty" << endl;
        } else if (it->second.productName != product) {
            cout << "Error: cell contains different product (" << it->second.productName << ")" << endl;
        } else if (it->second.quantity < quantity) {
            cout << "Error: not enough stock (" << it->second.quantity << " available)" << endl;
        } else {
            it->second.quantity -= quantity;
            if (it->second.quantity == 0) {
                storage.erase(it);
            }
            cout << "Removed " << quantity << " " << product << " from " <<
            addr.zone << addr.rack << addr.section << addr.shelf << endl;
        }
    }

void storageInfo(const map<string, CellContent>& storage) {
    int totalCells = ZONES*RACKS*SECTIONS*SHELVES;
    int usedCells = 0;
    int totalUnits = 0;

    for (const auto& entry : storage) {
        usedCells++;
        totalUnits += entry.second.quantity;
    }

    double fullness = (totalUnits * 100.0) / (totalCells * MAX_UNITS_IN_CELL);

    cout << "Storage occupancy: " << fullness << "%\n";
    cout << "Zone A occupancy: " << fullness << "%\n";
    cout << "Occupied cells:\n";
    for (const auto& entry : storage) {
        cout << "Cell " << entry.first << " : "
             << entry.second.productName << " ("
             << entry.second.quantity << "/" << MAX_UNITS_IN_CELL << ")\n";
    }

    cout << "Empty cells:";
    bool hasEmpty = false;
    for (int r = 1; r <= RACKS; ++r) {
        for (int s = 1; s <= SECTIONS; ++s) {
            for (int sh = 1; sh <= SHELVES; ++sh) {
                Address addr = {'A', r, s, sh};
                string key = makeKey(addr);
                if (storage.find(key) == storage.end()) {
                    cout << "A" << r << s << sh << " ";
                    hasEmpty = true;
                }
            }
        }
    }
    if (!hasEmpty) {
        cout << "(no empty cells)";
    }
}