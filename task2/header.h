#ifndef QUEUE_H
#define QUEUE_H

#include <string>
#include <vector>

using namespace std;

struct Visitor {
    int id;
    int duration;
    string ticket;
};
struct Window {
    int id;
    int totalTime;
    vector<Visitor> visitors;
};

string generateTicketNumber(int id);
void enqueue(vector<Visitor>& queue, int duration, int& nextTicketId);
void distribution(vector<Visitor>& queue, vector<Window>& windows);
void displayDistribution(const vector<Window>& windows);

#endif