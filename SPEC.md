## 1. Quy ước chung
- Code đúng nhánh (`feat/...`) và đúng file được giao trong `ds/` và `modules/`.
- **100% CTDL tự cài đặt** (không dùng `vector`, `map`, `unordered_map`, `set`, `list`, `queue`, `stack`, `algorithm` của STL). Được dùng `std::string` và thư viện I/O, chuỗi cơ bản.
- Hàm chỉ nhận tham số và trả kết quả (không cần viết menu `cin`/`cout` hay đọc/ghi file bên trong thuật toán).
- Các hàm trả về danh sách đều truyền (vd: `DynamicArray<...>& outList`) theo tham chiếu để tránh copy con trỏ thô.
- Các tham số có tiền tố `out` (`outStudent`, `outList`, `outSlots`, `outQ`, `outSc`, `outReq`...) là **tham số đầu ra** (truyền tham chiếu `&`, không `const`) để hàm ghi kết quả vào đó cho bên gọi nhận về; còn giá trị `return` dùng để báo trạng thái thành công/lỗi (ví dụ: `Student st; if (findStudent("20240001", st) == 0) ...`).
- Thêm `#pragma once` vào trước mỗi file `.h` (để tránh lỗi include trùng).
- Các CTDL trong `ds/` viết dạng `struct` có **method thành viên** (`.size()`, `.push_back()`, `operator[]`...) đồng bộ với `ds/graph.h`.
- `DynamicArray<T>` cần cài đủ **Copy Constructor, `operator=`, Destructor (Rule of Three)** để tránh lỗi con trỏ thô (Double Free) khi lồng `DynamicArray<std::string>` bên trong `Student`.
- Thêm file CTDL mới (`vector.h`, `hashtable.h`...) vào `include/ds.h`; các file `modules/*.cpp` chỉ cần `#include "module.h"` (đã gồm sẵn `ds.h`), hoặc `#include "ds.h"` nếu chỉ cần test riêng CTDL (tránh dùng `using namespace std;` trong file `.h`).
* Giả sử số sinh viên là từ 8000-9000 thuộc hoặc FaMI hoặc SoICT (cụ thể là ngành IT1 hoặc MI1), tổng số môn thi hiện tại là 108 môn, số môn/SV từ 1->7 (tùy năm học), số phòng thi 30->40 phòng, sức chứa của phòng 30->80 chỗ.
---

## 2. I/O

### 1) Lộc (`ds/vector.h`, `ds/hashtable.h`, `modules/student_mgr.cpp`)
```cpp
struct Student {
    std::string studentID;
    std::string name;
    std::string dob; //Ngày tháng năm sinh
    DynamicArray<std::string> subjects; //Mã của tất cả môn sinh viên này thi
};

struct Room {
    std::string roomID;
    int rows;       // Số hàng
    int cols;       // Số cột
};

struct RoomAssignment {
    std::string studentID;
    std::string name;
    std::string subjectID;
    int row;        // Vị trí hàng (1...rows)
    int col;        // Vị trí cột (1..cols)
};

int addStudent(const Student& st);
int updateStudent(const Student& st);
int removeStudent(const std::string& studentID);
int findStudent(const std::string& studentID, Student& outStudent);
int getAllStudents(DynamicArray<Student>& outList);

int addRoom(const Room& room);
int getAllRooms(DynamicArray<Room>& outList);
int assignRooms(const std::string& subjectID, DynamicArray<RoomAssignment>& outList);
```
*(Ghi chú: `assignRooms` lọc thí sinh đăng ký `subjectID`, tự sort theo `studentID`/`name` rồi chia vào lưới chỗ ngồi `(row, col)` của các phòng theo `rows * cols`.)*

---

### 2) Mạnh (`ds/graph.h`, `modules/scheduler.cpp`)
```cpp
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
int buildConflictGraph();
bool hasConflict(const std::string& subjA, const std::string& subjB);
int generateSchedule(DynamicArray<ExamSlot>& outSlots);
```
*(Ghi chú: `buildConflictGraph` gọi `getAllStudents()`, nối cạnh 2 môn nếu có ít nhất 1 thí sinh thi cả 2 môn; `generateSchedule` tô màu đồ thị Welsh-Powell kết hợp phân bổ phòng thi tham lam theo từng ca (`ExamSlot.roomIDs`).)*

---

### 3) Khoa (`ds/tree.h`, `ds/linked_list.h`, `modules/exam_bank.cpp`)
```cpp
struct Question {
    int questionID;
    std::string subjectID;
    int difficulty;         // 1 = Dễ, 2 = Trung bình, 3 = Khó
    std::string content; // Đề bài
    std::string options[4]; // 4 lựa chọn
    char correctAns;        // 'A', 'B', 'C', 'D'
};

struct ExamPaperInfo {
    std::string examCode;
    std::string subjectID;
    int time;
    int totalQuestions;
};

int addQuestion(const Question& q);
int removeQuestion(int questionID);
int listQuestions(const std::string& subjectID, int difficultyFilter, DynamicArray<Question>& outList);

int generateExam(const std::string& subjectID, const std::string& examCode, int easyCnt, int medCnt, int hardCnt); // dùng thuật toán Fisher-Yates shuffle để xáo câu hỏi
int listExams(const std::string& subjectID, DynamicArray<ExamPaperInfo>& outList);

int selectExam(const std::string& examCode);
int nextQuestion(Question& outQ);
int prevQuestion(Question& outQ);
int findQuestion(int index, Question& outQ);
```
*(Ghi chú: `generateExam` rút ngẫu nhiên không trùng, xáo trộn câu + đáp án rồi lưu vào DSLK đôi để điều hướng(dùng để thí sinh chuyển đổi câu hỏi trong lúc làm bài kiểm tra).)*

---

### 4) Lâm (`ds/heap.h`, `ds/queue.h`, `modules/ranking.cpp`)
```cpp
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
    int status;             // 0 = Đang xử lý, 1 = Chấp nhận, 2 = Từ chối
};

int upsertScore(const ExamScore& sc);
int findScore(const std::string& studentID, const std::string& subjectID, ExamScore& outSc);
int getLeaderboard(const std::string& subjectID, DynamicArray<ExamScore>& outList);
int getTopK(const std::string& subjectID, int k, DynamicArray<ExamScore>& outList);

int submitAppeal(const std::string& studentID, const std::string& subjectID, const std::string& reason); // trả về requestID > 0
int peekAppeal(AppealRequest& outReq);
int processNextAppeal(bool approve, double updatedScore, AppealRequest& outProcessed);
int listPendingAppeals(DynamicArray<AppealRequest>& outList);
```
*(Ghi chú: Xếp hạng ưu tiên `score` giảm -> `studentID` tăng; `getTopK` dùng Heap; `processNextAppeal` lấy đầu Queue theo FIFO, nếu `approve == true` thì cập nhật lại điểm vào bảng điểm.)*

---

## 3. Quy ước định dạng chuỗi / file text
- Cột ngăn cách bằng `|`, danh sách môn đăng ký ngăn cách bằng `;`.

```text
Subject:       IT3011|Cau truc du lieu va Giai thuat (IT)
Room:          P101|6|5
Student:       20250001|Nguyen Van An|15/03/2005|IT3011;MI3010
Question:      1|IT3011|1|Do phuc tap cua tim kiem nhi phan?|O(1)|O(log n)|O(n)|O(n log n)|B
ExamScore:     20250001|IT3011|9.25|1420
AppealRequest: 20250001|IT3011|De nghi kiem tra lai cau 12
```
