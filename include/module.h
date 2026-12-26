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

struct ExamScore {
    std::string studentID;
    std::string subjectID;
    double score;
    int rank;
};

struct AppealRequest {
    int requestID;
    std::string studentID;
    std::string subjectID;
    std::string reason;
    double oldScore;
    double newScore;
    int status;
};

int upsertScore(const ExamScore& sc);
int findScore(const std::string& studentID, const std::string& subjectID, ExamScore& outSc);
int getLeaderboard(const std::string& subjectID, DynamicArray<ExamScore>& outList);
int getTopK(const std::string& subjectID, int k, DynamicArray<ExamScore>& outList);

int submitAppeal(const std::string& studentID, const std::string& subjectID, const std::string& reason);
int peekAppeal(AppealRequest& outReq);
int processNextAppeal(bool approve, double updatedScore, AppealRequest& outProcessed);
int listPendingAppeals(DynamicArray<AppealRequest>& outList);

struct Question {
    int questionID = 0;
    std::string subjectID;
    int difficulty = 1;
    std::string content;
    std::string options[4];
    char correctAns = 'A';
};

struct ExamPaperInfo {
    std::string examCode;
    std::string subjectID;
    int time = 0;
    int totalQuestions = 0;
};

const int DEFAULT_EASY_CNT = 20;
const int DEFAULT_MED_CNT = 15;
const int DEFAULT_HARD_CNT = 5;

int addQuestion(const Question& q);
int removeQuestion(int questionID);
int listQuestions(const std::string& subjectID, int difficultyFilter, DynamicArray<Question>& outList);

int generateExam(const std::string& subjectID, const std::string& examCode, int easyCnt, int medCnt, int hardCnt);
int listExams(const std::string& subjectID, DynamicArray<ExamPaperInfo>& outList);

int selectExam(const std::string& examCode);
int nextQuestion(Question& outQ);
int prevQuestion(Question& outQ);
int findQuestion(int index, Question& outQ);

int countQuestions(const std::string& subjectID, int difficulty);
int generateExamCode(const std::string& subjectID, std::string& outCode);
int generateExamSet(const std::string& subjectID, int numCodes, int easyCnt, int medCnt, int hardCnt,
                    DynamicArray<ExamPaperInfo>& outInfos);
int currentQuestionIndex();
void resetExamBank(); 
