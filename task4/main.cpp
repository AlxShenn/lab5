#include "header.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    vector<Student> students;
    int nextId = 1;
    int numQueries;
    
    cout << "Enter number of queries (N):" << endl;
    cout << ">>> ";
    cin >> numQueries;
    cin.ignore();
    
    cout << "\nCommands:" << endl;
    cout << "  NEW_STUDENTS <number> - Add/remove students" << endl;
    cout << "  SUSPICIOUS <number> - Mark student as candidate for expulsion" << endl;
    cout << "  IMMORTAL <number> - Mark student as immortal" << endl;
    cout << "  TOP-LIST - Show expulsion list" << endl;
    cout << "Example: NEW_STUDENTS 20" << endl << endl;
    
    for (int i = 0; i < numQueries; i++) {
        string line;
        cout << ">>> ";
        getline(cin, line);
        
        if (line.empty()) {
            i--;
            continue;
        }
        
        istringstream iss(line);
        string command;
        iss >> command;
        
        CommandType cmd = parseCommand(command);
        
        switch (cmd) {
            case CommandType::NEW_STUDENTS: {
                int number;
                iss >> number;
                addStudents(students, number, nextId);
                break;
            }
            
            case CommandType::SUSPICIOUS: {
                int studentNumber;
                iss >> studentNumber;
                markSuspicious(students, studentNumber);
                break;
            }
            
            case CommandType::IMMORTAL: {
                int studentNumber;
                iss >> studentNumber;
                markImmortal(students, studentNumber);
                break;
            }
            
            case CommandType::TOP_LIST: {
                showTopList(students);
                break;
            }
        }
    }
    
    return 0;
}