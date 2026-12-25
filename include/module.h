#pragma once

#include <string>
#include "ds.h"

struct Student {
    std::string studentID;
    std::string name;
    std::string gender;
    std::string dob;
    std::string major;
    DynamicArray<std::string> subjects;
};

struct Room {
    std::string roomID;
    int rows;
    int cols;
};

struct RoomAssignment {
    std::string studentID;
    std::string name;
    std::string subjectId;
    std::string roomID;
    int row;
    int col;
};

struct StudentManager {
    DynamicArray<Student> studentList;
    HashTable studentIndexMap;
    DynamicArray<Room> roomList;

    int addStudent(const Student &st);
    int updateStudent(const Student &st);
    int removeStudent(const std::string &studentID);
    int findStudent(const std::string &studentID, Student &outStudent);
    int getAllStudents(DynamicArray<Student> &outList);

    int addRoom(const Room &room);
    int getAllRooms(DynamicArray<Room> &outList);
    int assignRooms(const std::string &subjectId, const DynamicArray<std::string> &allowedRoomIDs, DynamicArray<RoomAssignment> &outList);
};

struct Subject {
    std::string subjectID;
    std::string subjectName;
};

struct ExamSlot {
    std::string subjectID;
    std::string subjectName;
    std::string roomIDs;
    int slotID;
    int studentCount;
};

int addSubject(const Subject& subj);
int getAllSubjects(DynamicArray<Subject>& outList);
int buildConflictGraph(StudentManager& mgr);
bool hasConflict(const std::string& subjA, const std::string& subjB);
int generateSchedule(StudentManager& mgr, DynamicArray<ExamSlot>& outSlots);

