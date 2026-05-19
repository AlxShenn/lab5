#include "header.h"
#include <iostream>

using namespace std;

int main() {
    int numWindows;
    cout << "Enter number of windows:" << endl;
    cout << ">>> ";
    cin >> numWindows;

    vector<Window> windows;
    for (int i = 1; i <= numWindows; i++) {
        Window w;
        w.id = i;
        w.totalTime = 0;
        windows.push_back(w);
    }

    vector<Visitor> queue;
    int nextTicketId = 1;
    string command;

    cout << "\nCommands:" << endl;
    cout << "ENQUEUE <minutes> - Add visitor to queue" << endl;
    cout << "DISTRIBUTE - Distribute visitors to windows" << endl;
    cout << "Example: ENQUEUE 10" << endl << endl;

    while (true) {
        cin >> command;

        if (command == "ENQUEUE") {
            int duration;
            cin >> duration;
            enqueue(queue, duration, nextTicketId);
        } 
        else if (command == "DISTRIBUTE") {
            distribution(queue, windows);
            displayDistribution(windows);
            break;
        } 
        else {
            cout << "Unknown command. Use ENQUEUE or DISTRIBUTE" << endl;
        }
    }
    
    return 0;
}