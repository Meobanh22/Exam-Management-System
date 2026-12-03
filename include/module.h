#pragma once
#include <string>
#include "../ds/vector.h"

using namespace std;

struct Student {
    string studentID;
    string name;
    string gender;
    string dob;
    string school;
    DynamicArray<string> subjects;
};

struct Room {
    string roomId;
    int rows;
    int cols;
};

struct RoomAssignment {
    string studentID;
    string name;
    string subjectId;
    string roomId;
    int row;
    int col;
};

int addStudent(const Student &st);
int updateStudent(const Student &st);
int removeStudent(const string &studentID);
int findStudent(const string &studentID, Student &outStudent);
int getAllStudents(DynamicArray<Student> &outList);

int addRoom(const Room &room);
int getAllRooms(DynamicArray<Room> &outList);
int assignRooms(const string &subjectId, DynamicArray<RoomAssignment> &outList);