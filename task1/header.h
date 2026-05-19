#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <map>

using namespace std;

const int MAX_UNITS_IN_CELL = 10;
const int ZONES = 1;
const int RACKS = 19;
const int SECTIONS = 5;
const int SHELVES = 3;

struct Address {
    char zone;
    int rack;
    int section;
    int shelf;
};
struct CellContent {
    string productName;
    int quantity;
};

bool parseAddress(const string& addr, Address& outAddr);
string makeKey(const Address& addr);
void addItems(map<string, CellContent>& storage, const string& product, int quantity, const Address& addr);
void removeItems(map<string, CellContent>& storage, const string& product, int quantity, const Address& addr);
void storageInfo(const map<string, CellContent>& storage);

#endif