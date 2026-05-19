#include "header.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    map<string, Trolleybus> trolleybuses;
    string line;
    
    cout << "Transport Management System" << endl;
    cout << "Commands:" << endl;
    cout << "  CREATE_TRL <name> <N> <stop1> <stop2> ... <stopN>" << endl;
    cout << "  TRLS_IN_STOP <stop>" << endl;
    cout << "  STOPS_IN_TRL <name>" << endl;
    cout << "  TRLS" << endl;
    cout << "Example: CREATE_TRL 15 4 Student Cosmos TVset Titova" << endl << endl;
    
    while (true) {
        cout << ">>> ";
        getline(cin, line);
        
        if (line.empty()) continue;
        
        istringstream iss(line);
        string command;
        iss >> command;
        
        CommandType cmd = parseCommand(command);
        
        switch (cmd) {
            case CommandType::CREATE_TRL: {
                string name;
                int numStops;
                iss >> name >> numStops;
                
                vector<string> stops;
                for (int i = 0; i < numStops; i++) {
                    string stop;
                    iss >> stop;
                    stops.push_back(stop);
                }
                
                createTrolleybus(trolleybuses, name, stops);
                break;
            }
            
            case CommandType::TRLS_IN_STOP: {
                string stop;
                iss >> stop;
                showTrolleybusesInStop(trolleybuses, stop);
                break;
            }
            
            case CommandType::STOPS_IN_TRL: {
                string name;
                iss >> name;
                showStopsInTrolleybus(trolleybuses, name);
                break;
            }
            
            case CommandType::TRLS: {
                showAllTrolleybuses(trolleybuses);
                break;
            }
        }
    }
    
    return 0;
}