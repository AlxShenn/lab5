#ifndef STUDENTS_H
#define STUDENTS_H

#include <vector>
#include <string>
#include <set>

using namespace std;

enum class CommandType {
    NEW_STUDENTS,
    SUSPICIOUS,
    IMMORTAL,
    TOP_LIST
};

struct Student {
    int id;
    bool isSuspicious;
    bool isImmortal;
};

void addStudents(vector<Student>& students, int number, int& nextId);
void removeStudents(vector<Student>& students, int number);
void markSuspicious(vector<Student>& students, int studentNumber);
void markImmortal(vector<Student>& students, int studentNumber);
void showTopList(const vector<Student>& students);
CommandType parseCommand(const string& command);

#endif