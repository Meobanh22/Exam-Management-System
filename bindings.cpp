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

static py::dict appealToDict(const AppealRequest& req) {
    return py::dict(
        "requestID"_a = req.requestID,
        "studentID"_a = req.studentID,
        "subjectID"_a = req.subjectID,
        "reason"_a = req.reason,
        "oldScore"_a = req.oldScore,
        "newScore"_a = req.newScore,
        "status"_a = req.status
    );
}

static py::dict scoreToDict(const ExamScore& sc) {
    return py::dict(
        "studentID"_a = sc.studentID,
        "subjectID"_a = sc.subjectID,
        "score"_a = sc.score,
        "rank"_a = sc.rank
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

static py::dict questionToDict(const Question& q) {
    py::list opts;
    for (int i = 0; i < 4; ++i) opts.append(q.options[i]);
    return py::dict(
        "questionID"_a = q.questionID,
        "subjectID"_a = q.subjectID,
        "difficulty"_a = q.difficulty,
        "content"_a = q.content,
        "options"_a = opts,
        "correctAns"_a = std::string(1, q.correctAns)
    );
}

static py::dict examPaperInfoToDict(const ExamPaperInfo& info) {
    return py::dict(
        "examCode"_a = info.examCode,
        "subjectID"_a = info.subjectID,
        "time"_a = info.time,
        "totalQuestions"_a = info.totalQuestions
    );
}

PYBIND11_MODULE(exam_core, m) {
    m.doc() = "C++ core DSA module for Exam Management System";

    // student manager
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
    
    // schedule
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

    // ranking
    m.def("upsert_score", [](const std::string& studentID, const std::string& subjectID, double score) {
        ExamScore sc;
        sc.studentID = studentID;
        sc.subjectID = subjectID;
        sc.score = score;
        return upsertScore(sc);
    });
    m.def("find_score", [](const std::string& studentID, const std::string& subjectID) -> py::object {
        ExamScore sc;
        if (findScore(studentID, subjectID, sc) != 0) return py::none();
        return scoreToDict(sc);
    });
    m.def("get_leaderboard", [](const std::string& subjectID) -> py::object {
        DynamicArray<ExamScore> outList;
        if (getLeaderboard(subjectID, outList) != 0) return py::none();
        py::list res;
        for (int i = 0; i < outList.size; ++i) {
            res.append(scoreToDict(outList.data[i]));
        }
        return res;
    });
    m.def("get_top_k", [](const std::string& subjectID, int k) -> py::object {
        DynamicArray<ExamScore> outList;
        if (getTopK(subjectID, k, outList) != 0) return py::none();
        py::list res;
        for (int i = 0; i < outList.size; ++i) {
            res.append(scoreToDict(outList.data[i]));
        }
        return res;
    });

    m.def("submit_appeal", [](const std::string& studentID, const std::string& subjectID, const std::string& reason) {
        return submitAppeal(studentID, subjectID, reason);
    });
    m.def("peek_appeal", []() -> py::object {
        AppealRequest outReq;
        if (peekAppeal(outReq) != 0) return py::none();
        return appealToDict(outReq);
    });
    m.def("process_next_appeal", [](bool approve, double updatedScore) -> py::object {
        AppealRequest outProcessed;
        if (processNextAppeal(approve, updatedScore, outProcessed) != 0) return py::none();
        return appealToDict(outProcessed);
    });
    m.def("list_pending_appeals", []() -> py::object {
        DynamicArray<AppealRequest> outList;
        if (listPendingAppeals(outList) != 0) return py::none();
        py::list res;
        for (int i = 0; i < outList.size; ++i) {
            res.append(appealToDict(outList.data[i]));
        }
        return res;
    });

    // exam bank
    m.def("add_question", [](int questionID, const std::string& subjectID, int difficulty, const std::string& content,
                        const std::vector<std::string>& options, char correctAns) {
        Question q;
        q.questionID = questionID;
        q.subjectID = subjectID;
        q.difficulty = difficulty;
        q.content = content;
        for (int i = 0; i < 4 && i < options.size(); ++i) {
            q.options[i] = options[i];
        }
        q.correctAns = correctAns;
        return addQuestion(q);
    });
    m.def("remove_question", &removeQuestion);
    m.def("list_questions", [](const std::string& subjectID, int difficultyFilter) -> py::object {
        DynamicArray<Question> outList;
        if (listQuestions(subjectID, difficultyFilter, outList) != 0) return py::none();
        py::list res;
        for (int i = 0; i < outList.size; ++i) {
            res.append(questionToDict(outList.data[i]));
        }
        return res;
    });
    m.def("generate_exam", &generateExam);
    m.def("list_exams", [](const std::string& subjectID) -> py::object {
        DynamicArray<ExamPaperInfo> outList;
        if (listExams(subjectID, outList) != 0) return py::none();
        py::list res;
        for (int i = 0; i < outList.size; ++i) {
            res.append(examPaperInfoToDict(outList.data[i]));
        }
        return res;
    });
    m.def("select_exam", &selectExam);
    m.def("next_question", []() -> py::object {
        Question outQ;
        if (nextQuestion(outQ) != 0) return py::none();
        return questionToDict(outQ);
    });
    m.def("prev_question", []() -> py::object {
        Question outQ;
        if (prevQuestion(outQ) != 0) return py::none();
        return questionToDict(outQ);
    });
    m.def("find_question", [](int index) -> py::object {
        Question outQ;
        if (findQuestion(index, outQ) != 0) return py::none();
        return questionToDict(outQ);
    });
    m.def("count_questions", &countQuestions);
    m.def("generate_exam_code", [](const std::string& subjectID) -> py::object {
        std::string outCode;
        if (generateExamCode(subjectID, outCode) != 0) return py::none();
        return py::str(outCode);
    });
    m.def("generate_exam_set", [](const std::string& subjectID, int numCodes, int easyCnt, int medCnt, int hardCnt) -> py::object {
        DynamicArray<ExamPaperInfo> outInfos;
        if (generateExamSet(subjectID, numCodes, easyCnt, medCnt, hardCnt, outInfos) < 0) return py::none();
        py::list res;
        for (int i = 0; i < outInfos.size; ++i) {
            res.append(examPaperInfoToDict(outInfos.data[i]));
        }
        return res;
    });
    m.def("current_question_index", &currentQuestionIndex);
    m.def("reset_exam_bank", &resetExamBank);
    }
