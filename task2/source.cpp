#include "header.h"
#include <iostream>

using namespace std;

string ticketNumber(int id) {
    string res = "T";
    if (id < 10) {
        res += "00" + to_string(id);
    } else if (id < 100) {
        res += "0" + to_string(id);
    } else { 
        res += to_string(id); 
    }
    return res;
}

void enqueue(vector<Visitor>& queue, int duration, int& nextTicketId) {
    Visitor newVisitor;
    newVisitor.id = nextTicketId;
    newVisitor.ticket = ticketNumber(nextTicketId);
    newVisitor.duration = duration;

    queue.push_back(newVisitor);
    cout << newVisitor.ticket << endl;

    nextTicketId++;
}

void distribution(vector<Visitor>& queue, vector<Window>& windows) {
    vector<Visitor> sortedQueue = queue;
    for (size_t i = 0; i < sortedQueue.size(); i++) {
        for (size_t j = i + 1; j < sortedQueue.size(); j++) {
            if (sortedQueue[j].duration > sortedQueue[i].duration) {
                Visitor temp = sortedQueue[i];
                sortedQueue[i] = sortedQueue[j];
                sortedQueue[j] = temp;
            }
        }
    }
    
    for (size_t i = 0; i < sortedQueue.size(); i++) {
        Visitor currentVisitor = sortedQueue[i];
        
        int minTimeIndex = 0;
        for (size_t j = 1; j < windows.size(); j++) {
            if (windows[j].totalTime < windows[minTimeIndex].totalTime) {
                minTimeIndex = j;
            }
        }
        
        windows[minTimeIndex].visitors.push_back(currentVisitor);
        windows[minTimeIndex].totalTime += currentVisitor.duration;
    }
}

void displayDistribution(const vector<Window>& windows) {
    for (const auto& window : windows) {
        cout << "Window " << window.id << " (" << window.totalTime << " minutes): ";
        
        for (size_t i = 0; i < window.visitors.size(); i++) {
            cout << window.visitors[i].ticket;
            if (i < window.visitors.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}