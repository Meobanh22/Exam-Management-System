#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <sstream>
#include <string>
#include <vector>
#include "include/module.h"

namespace py = pybind11;
using namespace pybind11::literals;

static void splitStr(const std::string& s, char delim, DynamicArray<std::string>& out) {
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) {
        if (!item.empty()) out.pushBack(item);
    }
}

static Student makeStudent(const std::string& id, const std::string& name,
                           const std::string& gender, const std::string& dob,
                           const std::string& major, const std::vector<std::string>& subs) {
    Student st;
    st.studentID = id;
    st.name = name;
    st.gender = gender;
    st.dob = dob;
    st.major = major;
    for (const auto& s : subs) st.subjects.pushBack(s);
    return st;
}

static py::dict slotToDict(const ExamSlot& sl) {
    return py::dict(
        "slotID"_a = sl.slotID,
        "subjectID"_a = sl.subjectID,
        "subjectName"_a = sl.subjectName,
        "studentCount"_a = sl.studentCount,
        "roomIDs"_a = sl.roomIDs
    );
}

static py::list seatsToList(const DynamicArray<RoomAssignment>& seats) {
    py::list res;
    for (int i = 0; i < seats.size; ++i) {
        const RoomAssignment& s = seats.data[i];
        res.append(py::dict(
            "studentID"_a = s.studentID,
            "name"_a = s.name,
            "subjectID"_a = s.subjectId,
            "roomID"_a = s.roomID,
            "row"_a = s.row,
            "col"_a = s.col
        ));
    }
    return res;
}

PYBIND11_MODULE(exam_core, m) {
    m.doc() = "C++ core DSA module for Exam Management System";

    py::class_<StudentManager>(m, "StudentManager")
        .def(py::init<>())
        .def("add_room", [](StudentManager& mgr, const std::string& id, int rows, int cols) {
            return mgr.addRoom({id, rows, cols});
        })
        .def("add_student", [](StudentManager& mgr, const std::string& id,
                               const std::string& name, const std::string& gender,
                               const std::string& dob, const std::string& major,
                               const std::vector<std::string>& subs) {
            return mgr.addStudent(makeStudent(id, name, gender, dob, major, subs));
        })
        .def("update_student", [](StudentManager& mgr, const std::string& id,
                                  const std::string& name, const std::string& gender,
                                  const std::string& dob, const std::string& major,
                                  const std::vector<std::string>& subs) {
            return mgr.updateStudent(makeStudent(id, name, gender, dob, major, subs));
        })
        .def("remove_student", &StudentManager::removeStudent)
        .def("find_student", [](StudentManager& mgr, const std::string& id) -> py::object {
            Student st;
            if (mgr.findStudent(id, st) != 0) return py::none();
            std::vector<std::string> subs;
            for (int i = 0; i < st.subjects.size; ++i) {
                subs.push_back(st.subjects.data[i]);
            }
            return py::dict(
                "studentId"_a = st.studentID,
                "name"_a = st.name,
                "gender"_a = st.gender,
                "dob"_a = st.dob,
                "major"_a = st.major,
                "subjectIDs"_a = subs
            );
        })
        .def("assign_rooms", [](StudentManager& mgr, const std::string& subjectId,
                                const std::vector<std::string>& allowedRoomIDs) {
            DynamicArray<std::string> allowed;
            for (const auto& r : allowedRoomIDs) allowed.pushBack(r);
            DynamicArray<RoomAssignment> seats;
            mgr.assignRooms(subjectId, allowed, seats);
            return seatsToList(seats);
        })
        .def("get_all_students", [](StudentManager& mgr) {
            DynamicArray<Student> students;
            mgr.getAllStudents(students);
            py::list res;
            for (int i = 0; i < students.size; ++i) {
                const Student& st = students.data[i];
                std::vector<std::string> subs;
                for (int j = 0; j < st.subjects.size; ++j) {
                    subs.push_back(st.subjects.data[j]);
                }
                res.append(py::dict(
                    "studentId"_a = st.studentID,
                    "name"_a = st.name,
                    "gender"_a = st.gender,
                    "dob"_a = st.dob,
                    "major"_a = st.major,
                    "subjectIDs"_a = subs
                ));
            }
            return res;
        });

    m.def("add_subject", [](const std::string& id, const std::string& name) {
        return addSubject({id, name});
    });

    m.def("build_conflict_graph", &buildConflictGraph);
    m.def("has_conflict", &hasConflict);

    m.def("generate_schedule", [](StudentManager& mgr) {
        DynamicArray<ExamSlot> slots;
        generateSchedule(mgr, slots);
        py::list res;
        for (int i = 0; i < slots.size; ++i) {
            res.append(slotToDict(slots.data[i]));
        }
        return res;
    });

    m.def("assign_all", [](StudentManager& mgr, const py::list& slots) {
        py::dict examDetails;
        for (auto item : slots) {
            py::dict sl = item.cast<py::dict>();
            std::string subId = sl["subjectID"].cast<std::string>();
            std::string subName = sl["subjectName"].cast<std::string>();
            int slotId = sl["slotID"].cast<int>();
            std::string roomIDs = sl["roomIDs"].cast<std::string>();

            DynamicArray<std::string> allowed;
            splitStr(roomIDs, ',', allowed);
            DynamicArray<RoomAssignment> seats;
            mgr.assignRooms(subId, allowed, seats);

            for (int j = 0; j < seats.size; ++j) {
                const RoomAssignment& s = seats.data[j];
                py::str sid(s.studentID);
                if (!examDetails.contains(sid)) {
                    examDetails[sid] = py::list();
                }
                examDetails[sid].cast<py::list>().append(py::dict(
                    "subjectID"_a = subId,
                    "subjectName"_a = subName,
                    "slotID"_a = slotId,
                    "roomID"_a = s.roomID,
                    "row"_a = s.row,
                    "col"_a = s.col
                ));
            }
        }
        return examDetails;
    });
}
