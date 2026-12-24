#pragma once

#include <string>
#include "../ds/vector.h"
#include "../ds/hashtable.h"
#include "ds.h"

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

struct StudentManager {
    DynamicArray<Student> studentList;
    HashTable studentIndexMap;
    DynamicArray<Room> roomList;

    int addStudent(const Student &st);
    int updateStudent(const Student &st);
    int removeStudent(const string &studentID);
    int findStudent(const string &studentID, Student &outStudent);
    int getAllStudents(DynamicArray<Student> &outList);

    int addRoom(const Room &room);
    int getAllRooms(DynamicArray<Room> &outList);
    int assignRooms(const string &subjectId, const DynamicArray<string> &rooms, DynamicArray<RoomAssignment> &outList);
};

struct Subject {
    std::string subjectID;
    std::string subjectName;
};

struct ExamSlot {
    std::string subjectID;
    std::string subjectName;
    std::string roomID;
    int slotID;
    int studentCount;
};

int addSubject(const Subject& subj);
int getAllSubjects(DynamicArray<Subject>& outList);
int buildConflictGraph();
bool hasConflict(const std::string& subjA, const std::string& subjB);
int generateSchedule(DynamicArray<ExamSlot>& outSlots);

