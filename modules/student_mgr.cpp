#include "../include/module.h"
#include "../ds/hashtable.h"

using namespace std;

static Student cloneStudent(const Student &src) {
    Student dest;
    dest.studentID = src.studentID;
    dest.name = src.name;
    dest.gender = src.gender;
    dest.dob = src.dob;
    dest.school = src.school;
    for (int i = 0; i < src.subjects.size; ++i) {
        dest.subjects.pushBack(src.subjects.data[i]);
    }
    return dest;
}

static bool hasSubject(const Student &st, const string &subjectId) {
    for (int i = 0; i < st.subjects.size; ++i) {
        if (st.subjects.data[i] == subjectId) {
            return true;
        }
    }
    return false;
}

static void quickSortList(DynamicArray<Student> &list, int left, int right) {
    if (left >= right) return;

    Student pivot = list.data[right];
    int i = left - 1;

    for (int j = left; j < right; ++j) {
        if (list.data[j].studentID < pivot.studentID) {
            i++;
            Student temp = list.data[i];
            list.data[i] = list.data[j];
            list.data[j] = temp;
        }
    }

    Student temp = list.data[i + 1];
    list.data[i + 1] = list.data[right];
    list.data[right] = temp;

    quickSortList(list, left, i);
    quickSortList(list, i + 2, right);
}

int StudentManager::addStudent(const Student &st) {
    if(st.studentID.empty()) return -1;
    
    int existingIdx = -1;
    if(studentIndexMap.find(st.studentID, existingIdx)) {
        return -1;
    }

    int newIndex = studentList.size;
    studentList.pushBack(cloneStudent(st));
    studentIndexMap.insert(st.studentID, newIndex);
    return 0;
}

int StudentManager::updateStudent(const Student &st) {
    int idx = -1;
    if(!studentIndexMap.find(st.studentID, idx)) {
        return -1;
    }

    studentList.data[idx].subjects.free();
    studentList.data[idx] = cloneStudent(st);
    return 0;
}

int StudentManager::removeStudent(const string &studentID) {
    int idx = -1;
    if(!studentIndexMap.find(studentID, idx)) {
        return -1;
    }

    studentList.data[idx].subjects.free();
    int lastIdx = studentList.size - 1;
    if(idx != lastIdx) {
        studentList.data[idx] = studentList.data[lastIdx];
        studentIndexMap.insert(studentList.data[idx].studentID, idx);
    }

    studentList.size--;
    studentIndexMap.remove(studentID);
    return 0;
}

int StudentManager::findStudent(const string &studentID, Student &outStudent) {
    int idx = -1;
    if(!studentIndexMap.find(studentID, idx)) {
        return -1;
    }

    outStudent.subjects.free();
    outStudent = cloneStudent(studentList.data[idx]);
    return 0;
}

int StudentManager::getAllStudents(DynamicArray<Student> &outList) {
    for(int i = 0; i < outList.size; i++) {
        outList.data[i].subjects.free();
    }
    outList.size = 0;
    for(int i = 0; i < studentList.size; i++) {
        outList.pushBack(cloneStudent(studentList.data[i]));
    }
    quickSortList(outList, 0, outList.size - 1);
    return 0;
}

int StudentManager::addRoom(const Room &room) {
    if(room.roomId.empty()||room.rows <= 0 || room.cols <= 0) return -1;

    for(int i = 0; i < roomList.size; i++) {
        if(roomList.data[i].roomId == room.roomId) {
            return -1;
        }
    }

    roomList.pushBack(room);
    return 0;
}

int StudentManager::getAllRooms(DynamicArray<Room> &outList) {
    outList.size = 0;
    for(int i = 0; i < roomList.size; i++) {
        outList.pushBack(roomList.data[i]);
    }
    return 0;
}

int StudentManager::assignRooms(const string &subjectId, const DynamicArray<string> &rooms, DynamicArray<RoomAssignment> &outList) {
    outList.size = 0;
    
    DynamicArray<Student> candidates;
    for(int i = 0; i < studentList.size; i++) {
        if(hasSubject(studentList.data[i], subjectId)) {
            candidates.pushBack(studentList.data[i]);
        }
    }

    if(candidates.size == 0) {
        return -1;
    }

    quickSortList(candidates, 0, candidates.size - 1);
    int candidateIdx = 0;
    for(int r = 0; r < rooms.size && candidateIdx < candidates.size; r++) {
        string targetRoomId = rooms.data[r];

        int roomIdx = -1;
        for(int i = 0; i < roomList.size; i++) {
            if(roomList.data[i].roomId == targetRoomId) {
                roomIdx = i;
                break;
            }
        }

        if(roomIdx == -1) {
            continue;
        }

        Room currentRoom = roomList.data[roomIdx];
        for(int row = 1; row <= currentRoom.rows && candidateIdx < candidates.size; row++) {
            for(int col = 1; col <= currentRoom.cols && candidateIdx < candidates.size; col++) {
                RoomAssignment seat;
                seat.studentID = candidates.data[candidateIdx].studentID;
                seat.name = candidates.data[candidateIdx].name;
                seat.subjectId = subjectId;
                seat.roomId = currentRoom.roomId;
                seat.row = row;
                seat.col = col;

                outList.pushBack(seat);
                candidateIdx++;
            }
        }
    }
    
    int totalCandidates = candidates.size;
    candidates.size = 0;
    candidates.free();

    if(candidateIdx < totalCandidates) {
        return -1;
    }

    return 0;
}