#include "header.h"
#include <iostream>
#include <algorithm>
#include <set>

using namespace std;

void createTrolleybus(map<string, Trolleybus>& trolleybuses, 
                      const string& name, 
                      const vector<string>& stops) {
    if (trolleybuses.find(name) != trolleybuses.end()) {
        cout << "Error: Trolleybus with name " << name << " already exists" << endl;
        return;
    }
    
    if (stops.size() <= 1) {
        cout << "Error: Trolleybus cannot be created with " << stops.size() << " stop(s)" << endl;
        return;
    }
    
    for (size_t i = 0; i < stops.size() - 1; i++) {
        if (stops[i] == stops[i + 1]) {
            cout << "Error: Trolleybus cannot be created with two identical consecutive stops" << endl;
            return;
        }
    }
    
    Trolleybus newTrolleybus;
    newTrolleybus.name = name;
    newTrolleybus.stops = stops;
    
    trolleybuses[name] = newTrolleybus;
    cout << "Trolleybus " << name << " created" << endl;
}

void showTrolleybusesInStop(const map<string, Trolleybus>& trolleybuses,
                            const string& stop) {
    vector<string> result;
    
    for (const auto& pair : trolleybuses) {
        const Trolleybus& trl = pair.second;
        for (const auto& s : trl.stops) {
            if (s == stop) {
                result.push_back(trl.name);
                break;
            }
        }
    }
    
    if (result.empty()) {
        cout << "Error: Stop " << stop << " not found" << endl;
    } else {
        cout << "Trolleybuses at stop " << stop << ": ";
        for (size_t i = 0; i < result.size(); i++) {
            cout << result[i];
            if (i < result.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

void showStopsInTrolleybus(const map<string, Trolleybus>& trolleybuses,
                           const string& name) {
    auto it = trolleybuses.find(name);
    
    if (it == trolleybuses.end()) {
        cout << "Error: Trolleybus " << name << " not found" << endl;
        return;
    }
    
    const Trolleybus& trl = it->second;
    
    cout << "Stops of trolleybus " << name << ": ";
    for (size_t i = 0; i < trl.stops.size(); i++) {
        cout << trl.stops[i];
        if (i < trl.stops.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
    
    for (const auto& stop : trl.stops) {
        vector<string> otherTrolleybuses;
        
        for (const auto& pair : trolleybuses) {
            if (pair.first == name) continue;
            
            for (const auto& s : pair.second.stops) {
                if (s == stop) {
                    otherTrolleybuses.push_back(pair.first);
                    break;
                }
            }
        }
        
        cout << "Stop " << stop << ": ";
        if (otherTrolleybuses.empty()) {
            cout << "-";
        } else {
            for (size_t i = 0; i < otherTrolleybuses.size(); i++) {
                cout << otherTrolleybuses[i];
                if (i < otherTrolleybuses.size() - 1) {
                    cout << ", ";
                }
            }
        }
        cout << endl;
    }
}

void showAllTrolleybuses(const map<string, Trolleybus>& trolleybuses) {
    if (trolleybuses.empty()) {
        cout << "Error: No trolleybuses found" << endl;
        return;
    }
    
    for (const auto& pair : trolleybuses) {
        const Trolleybus& trl = pair.second;
        cout << "Trolleybus " << trl.name << ": ";
        for (size_t i = 0; i < trl.stops.size(); i++) {
            cout << trl.stops[i];
            if (i < trl.stops.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
}

CommandType parseCommand(const string& command) {
    if (command == "CREATE_TRL") return CommandType::CREATE_TRL;
    if (command == "TRLS_IN_STOP") return CommandType::TRLS_IN_STOP;
    if (command == "STOPS_IN_TRL") return CommandType::STOPS_IN_TRL;
    if (command == "TRLS") return CommandType::TRLS;
    return CommandType::TRLS; // default
}