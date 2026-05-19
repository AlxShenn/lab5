#ifndef TROLLEYBUS_H
#define TROLLEYBUS_H

#include <vector>
#include <string>
#include <map>
#include <set>

using namespace std;

enum class CommandType {
    CREATE_TRL,
    TRLS_IN_STOP,
    STOPS_IN_TRL,
    TRLS
};

struct Trolleybus {
    string name;
    vector<string> stops;
};

void createTrolleybus(map<string, Trolleybus>& trolleybuses, 
                      const string& name, 
                      const vector<string>& stops);

void showTrolleybusesInStop(const map<string, Trolleybus>& trolleybuses,
                            const string& stop);

void showStopsInTrolleybus(const map<string, Trolleybus>& trolleybuses,
                           const string& name);

void showAllTrolleybuses(const map<string, Trolleybus>& trolleybuses);

CommandType parseCommand(const string& command);

#endif