#include "header.h"
#include <iostream>
#include <algorithm>

using namespace std;

void addStudents(vector<Student>& students, int number, int& nextId) {
    if (number > 0) {
        for (int i = 0; i < number; i++) {
            Student newStudent;
            newStudent.id = nextId;
            newStudent.isSuspicious = false;
            newStudent.isImmortal = false;
            students.push_back(newStudent);
            nextId++;
        }
        cout << "Added " << number << " students" << endl;
    } 
    else if (number < 0) {
        int toRemove = -number;
        
        vector<int> suspiciousIds;
        for (const auto& student : students) {
            if (student.isSuspicious && !student.isImmortal) {
                suspiciousIds.push_back(student.id);
            }
        }
        
        if (suspiciousIds.empty()) {
            cout << "Error: No candidates for expulsion" << endl;
            return;
        }
        
        if (toRemove > (int)suspiciousIds.size()) {
            cout << "Error: Cannot expel more students than are on the expulsion lists" << endl;
            return;
        }
        
        int removed = 0;
        for (size_t i = 0; i < students.size() && removed < toRemove; i++) {
            if (students[i].isSuspicious && !students[i].isImmortal) {
                students.erase(students.begin() + i);
                removed++;
                i--;
            }
        }
        
        cout << "Removed " << removed << " students" << endl;
    }
}

void removeStudents(vector<Student>& students, int number) {
    int toRemove = -number;
    
    vector<int> suspiciousIds;
    for (const auto& student : students) {
        if (student.isSuspicious && !student.isImmortal) {
            suspiciousIds.push_back(student.id);
        }
    }
    
    if (suspiciousIds.empty()) {
        cout << "Error: No candidates for expulsion" << endl;
        return;
    }
    
    if (toRemove > (int)suspiciousIds.size()) {
        cout << "Error: Cannot expel more students than are on the expulsion lists" << endl;
        return;
    }
    
    int removed = 0;
    for (size_t i = 0; i < students.size() && removed < toRemove; i++) {
        if (students[i].isSuspicious && !students[i].isImmortal) {
            students.erase(students.begin() + i);
            removed++;
            i--;
        }
    }
    
    cout << "Removed " << removed << " students" << endl;
}

void markSuspicious(vector<Student>& students, int studentNumber) {
    bool found = false;
    
    for (auto& student : students) {
        if (student.id == studentNumber) {
            found = true;
            if (student.isSuspicious) {
                cout << "Error: Student " << studentNumber << " is already a candidate for expulsion" << endl;
                return;
            }
            student.isSuspicious = true;
            student.isImmortal = false;
            cout << "Student " << studentNumber << " became a candidate for expulsion" << endl;
            return;
        }
    }
    
    if (!found) {
        cout << "Error: Student " << studentNumber << " not found" << endl;
    }
}

void markImmortal(vector<Student>& students, int studentNumber) {
    bool found = false;
    
    for (auto& student : students) {
        if (student.id == studentNumber) {
            found = true;
            if (!student.isSuspicious) {
                cout << "Error: Student " << studentNumber << " cannot become immortal because he is not on the expulsion lists" << endl;
                return;
            }
            student.isImmortal = true;
            student.isSuspicious = false;
            cout << "Student " << studentNumber << " became immortal" << endl;
            return;
        }
    }
    
    if (!found) {
        cout << "Error: Student " << studentNumber << " not found" << endl;
    }
}

void showTopList(const vector<Student>& students) {
    vector<int> suspiciousIds;
    
    for (const auto& student : students) {
        if (student.isSuspicious && !student.isImmortal) {
            suspiciousIds.push_back(student.id);
        }
    }
    
    if (suspiciousIds.empty()) {
        cout << "Expulsion list: No students" << endl;
        return;
    }
    
    sort(suspiciousIds.begin(), suspiciousIds.end());
    
    cout << "Expulsion list: ";
    for (size_t i = 0; i < suspiciousIds.size(); i++) {
        cout << "Student " << suspiciousIds[i];
        if (i < suspiciousIds.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

CommandType parseCommand(const string& command) {
    if (command == "NEW_STUDENTS") return CommandType::NEW_STUDENTS;
    if (command == "SUSPICIOUS") return CommandType::SUSPICIOUS;
    if (command == "IMMORTAL") return CommandType::IMMORTAL;
    if (command == "TOP-LIST") return CommandType::TOP_LIST;
    return CommandType::TOP_LIST;
}