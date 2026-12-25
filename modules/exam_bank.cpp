// ============================================================================
// modules/exam_bank.cpp - Ngân hàng câu hỏi & Tổ chức đề thi (Khoa)
//
//  CTDL      : Cây (ds/tree.h), DSLK đôi (ds/linked_list.h), Bảng băm (ds/hashtable.h)
//  Thuật toán: - Lưu trữ & phân loại câu hỏi theo NHIỀU MÔN:
//                  ROOT -> <subjectID> -> <độ khó 1|2|3> -> DSLK đôi câu hỏi
//              - Sinh đề: chọn ngẫu nhiên không trùng theo từng mức độ (Fisher-Yates
//                từng phần), trộn thứ tự câu + trộn đáp án (Fisher-Yates), sinh mã đề
//              - Đề thi là một DSLK đôi -> điều hướng câu trước/sau/nhảy tới câu bất kỳ
//
//  Quy ước SPEC: hàm chỉ nhận tham số & trả kết quả (không menu, không đọc/ghi file),
//  không dùng STL container/algorithm/<random> -> bộ sinh số ngẫu nhiên tự cài đặt.
//  Cùng một mã đề (examCode) luôn sinh ra cùng một đề với cùng ngân hàng câu hỏi.
//
//  ---------------------------------------------------------------------------
//  Mã trả về (0 = thành công, âm = lỗi)
//    addQuestion      -1 dữ liệu không hợp lệ | -2 trùng questionID
//    removeQuestion   -1 không có questionID đó
//    listQuestions    -1 difficultyFilter không thuộc 0..3 (0 = mọi độ khó)
//    generateExam     -1 tham số sai | -2 trùng mã đề | -3 ngân hàng không đủ câu hỏi
//    listExams        luôn 0 (subjectID rỗng = mọi môn)
//    selectExam       -1 không có mã đề đó
//    next/prev/find   -1 chưa chọn đề hoặc đã hết câu / chỉ số ngoài khoảng
//
//  findQuestion(index): index tính từ 0. Sau selectExam() con trỏ đứng ở câu đầu tiên;
//  nextQuestion/prevQuestion trả về câu KẾ TIẾP / TRƯỚC đó (dùng findQuestion(0) hoặc
//  findQuestion(currentQuestionIndex()) để lấy câu hiện tại).
//
//  Ghép với phần còn lại của dự án: xem khối "KHAI BÁO API" ngay bên dưới.
// ============================================================================
#include "../include/module.h"

// ============================================================================
// KHAI BÁO API (đúng theo SPEC.md mục 2.3 + vài hàm hỗ trợ giao diện)
//
//  Hiện module.h chưa có phần này nên khai báo tạm ở đây để file tự biên dịch được.
//  Khi tích hợp (bindings.cpp cần thấy các khai báo): chép NGUYÊN khối giữa
//  BEGIN/END sang include/module.h, thêm dòng
//        #define EXAM_BANK_DECLARED_IN_MODULE_H
//  ngay phía trên khối đó. Khối tạm này sẽ tự bị bỏ qua, không bị khai báo trùng.
// ============================================================================
#ifndef EXAM_BANK_DECLARED_IN_MODULE_H
// ----------------------------- BEGIN: ngân hàng câu hỏi ---------------------
struct Question {
    int questionID = 0;
    std::string subjectID;
    int difficulty = 1;         // 1 = Dễ, 2 = Trung bình, 3 = Khó (theo SPEC)
    std::string content;        // đề bài
    std::string options[4];     // 4 lựa chọn A, B, C, D
    char correctAns = 'A';      // 'A', 'B', 'C', 'D'
};

struct ExamPaperInfo {
    std::string examCode;
    std::string subjectID;
    int time = 0;               // thời gian làm bài (phút)
    int totalQuestions = 0;
};

// Cơ cấu đề mặc định (mức 1 : mức 2 : mức 3 = 20 : 15 : 5 = 40 câu)
const int DEFAULT_EASY_CNT = 20;
const int DEFAULT_MED_CNT = 15;
const int DEFAULT_HARD_CNT = 5;

// --- Theo SPEC ---
int addQuestion(const Question& q);
int removeQuestion(int questionID);
int listQuestions(const std::string& subjectID, int difficultyFilter, DynamicArray<Question>& outList);

int generateExam(const std::string& subjectID, const std::string& examCode, int easyCnt, int medCnt, int hardCnt);
int listExams(const std::string& subjectID, DynamicArray<ExamPaperInfo>& outList);

int selectExam(const std::string& examCode);
int nextQuestion(Question& outQ);
int prevQuestion(Question& outQ);
int findQuestion(int index, Question& outQ);

// --- Hàm hỗ trợ thêm (giao diện có thể dùng hoặc bỏ qua) ---
int countQuestions(const std::string& subjectID, int difficulty);   // difficulty 0 = tất cả
int generateExamCode(const std::string& subjectID, std::string& outCode);   // mã chưa dùng: "<môn>-101"...
// Sinh numCodes mã đề cùng một cơ cấu; trả về số đề tạo được (>= 0) hoặc mã lỗi âm như generateExam
int generateExamSet(const std::string& subjectID, int numCodes, int easyCnt, int medCnt, int hardCnt,
                    DynamicArray<ExamPaperInfo>& outInfos);
int currentQuestionIndex();     // chỉ số câu hiện tại của đề đang chọn, -1 nếu chưa chọn đề
void resetExamBank();           // xóa toàn bộ câu hỏi & đề thi (dùng khi nạp lại dữ liệu)
// ----------------------------- END: ngân hàng câu hỏi -----------------------
#endif

namespace {

const int MINUTES_PER_QUESTION = 1;     // thời gian làm bài = số câu x 1 phút (SPEC chưa quy định)
const int MIN_CODE_SUFFIX = 101;        // mã đề tự sinh: <subjectID>-101 ... <subjectID>-999
const int MAX_CODE_SUFFIX = 999;

// ---------------------------------------------------------------------------
// Bộ chuyển đổi DynamicArray
//   Trong dự án đang tồn tại hai cách gọi: kiểu trường (pushBack, .size, .data[i])
//   của ds/vector.h hiện tại, và kiểu hàm thành viên theo SPEC/ranking.cpp
//   (push_back, size(), [i], clear()). Chỉ các hàm dưới đây chạm vào DynamicArray,
//   và tự chọn đúng cách gọi, nên module biên dịch được với cả hai.
// ---------------------------------------------------------------------------
template <typename A, typename V>
auto pushImpl(A& a, const V& v, int) -> decltype(a.pushBack(v), void()) { a.pushBack(v); }
template <typename A, typename V>
auto pushImpl(A& a, const V& v, long) -> decltype(a.push_back(v), void()) { a.push_back(v); }
template <typename A, typename V>
void arrPush(A& a, const V& v) { pushImpl(a, v, 0); }

template <typename A>
auto clearImpl(A& a, int) -> decltype(a.clear(), void()) { a.clear(); }
template <typename A>
void clearImpl(A& a, long) { a.size = 0; }
template <typename A>
void arrClear(A& a) { clearImpl(a, 0); }

// ---------------------------------------------------------------------------
// Hash chuỗi (FNV-1a) và bộ sinh số ngẫu nhiên tự cài đặt (splitmix64)
// ---------------------------------------------------------------------------
unsigned long long hashString(const std::string& s) {
    unsigned long long h = 1469598103934665603ULL;
    for (size_t i = 0; i < s.size(); ++i) {
        h ^= static_cast<unsigned char>(s[i]);
        h *= 1099511628211ULL;
    }
    return h;
}

struct Rng {
    unsigned long long state;

    explicit Rng(unsigned long long seed) : state(seed) {}

    unsigned long long next() {
        state += 0x9E3779B97F4A7C15ULL;
        unsigned long long z = state;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }

    // Số nguyên ngẫu nhiên trong [0, n), yêu cầu n > 0
    int below(int n) {
        return static_cast<int>(next() % static_cast<unsigned long long>(n));
    }
};

// Mảng con trỏ câu hỏi tạm thời (tự giải phóng)
struct QuestionPtrs {
    const Question** items;
    int count;

    explicit QuestionPtrs(int capacity)
        : items(capacity > 0 ? new const Question*[capacity] : nullptr), count(0) {}
    QuestionPtrs(const QuestionPtrs&) = delete;
    QuestionPtrs& operator=(const QuestionPtrs&) = delete;
    ~QuestionPtrs() { delete[] items; }

    void add(const Question* q) { items[count++] = q; }
};

void swapPtr(const Question*& a, const Question*& b) {
    const Question* t = a;
    a = b;
    b = t;
}

// Fisher-Yates: xáo trộn đồng đều trong O(n)
void shuffleQuestions(QuestionPtrs& arr, Rng& rng) {
    for (int i = arr.count - 1; i > 0; --i) {
        swapPtr(arr.items[i], arr.items[rng.below(i + 1)]);
    }
}

// ---------------------------------------------------------------------------
// Trạng thái của module
//   bank  : ROOT -> subjectID -> "1"|"2"|"3" -> DSLK đôi câu hỏi
//   exams : ROOT -> subjectID -> examCode -> DSLK đôi câu hỏi của đề (đã trộn)
// ---------------------------------------------------------------------------
struct ExamBankState {
    Tree<Question> bank;
    HashTable questionIndex;    // questionID -> (chỉ số nút môn trong bank) * 4 + độ khó
    Tree<Question> exams;
    HashTable examIndex;        // examCode -> chỉ số nút môn trong exams
    TreeNode<Question>* curExam;        // đề đang được chọn
    ListNode<Question>* cursor;         // câu hiện tại của đề đang chọn
    int cursorIndex;

    ExamBankState() : curExam(nullptr), cursor(nullptr), cursorIndex(-1) {}
    ExamBankState(const ExamBankState&) = delete;
    ExamBankState& operator=(const ExamBankState&) = delete;
    ~ExamBankState() {
        questionIndex.clear();
        examIndex.clear();
    }

    void reset() {
        bank.clear();
        exams.clear();
        questionIndex.clear();
        examIndex.clear();
        curExam = nullptr;
        cursor = nullptr;
        cursorIndex = -1;
    }
};

ExamBankState& state() {
    static ExamBankState s;
    return s;
}

bool validDifficulty(int d) {
    return d >= 1 && d <= 3;
}

// Vị trí (0-based) của nút con trong danh sách con của parent, -1 nếu không phải con
int indexOfChild(const TreeNode<Question>* parent, const TreeNode<Question>* child) {
    int i = 0;
    for (const TreeNode<Question>* c = parent->firstChild; c != nullptr; c = c->nextSibling, ++i) {
        if (c == child) return i;
    }
    return -1;
}

// Kiểm tra yêu cầu sinh đề: 0 hợp lệ, -1 tham số sai, -3 không đủ câu hỏi
int checkExamRequest(const std::string& subjectID, const int need[3]) {
    if (subjectID.empty()) return -1;
    for (int d = 0; d < 3; ++d) {
        if (need[d] < 0) return -1;
    }
    if (need[0] + need[1] + need[2] == 0) return -1;

    TreeNode<Question>* subj = state().bank.root->findChild(subjectID);
    for (int d = 0; d < 3; ++d) {
        if (need[d] == 0) continue;
        TreeNode<Question>* level = (subj != nullptr) ? subj->childAt(d) : nullptr;
        int available = (level != nullptr) ? level->items.size() : 0;
        if (available < need[d]) return -3;
    }
    return 0;
}

// Tạo đề (đã kiểm tra hợp lệ và mã đề chưa tồn tại). Cùng examCode => cùng đề.
void buildExam(const std::string& subjectID, const std::string& examCode, const int need[3]) {
    ExamBankState& st = state();
    TreeNode<Question>* subj = st.bank.root->findChild(subjectID);
    Rng rng(hashString(examCode));

    // 1) Chọn ngẫu nhiên không trùng need[d] câu ở mỗi mức (Fisher-Yates từng phần)
    QuestionPtrs chosen(need[0] + need[1] + need[2]);
    for (int d = 0; d < 3; ++d) {
        if (need[d] == 0) continue;
        TreeNode<Question>* level = subj->childAt(d);
        int available = level->items.size();
        QuestionPtrs pool(available);
        for (ListNode<Question>* p = level->items.head; p != nullptr; p = p->next) {
            pool.add(&p->data);
        }
        for (int i = 0; i < need[d]; ++i) {
            int j = i + rng.below(available - i);
            swapPtr(pool.items[i], pool.items[j]);
            chosen.add(pool.items[i]);
        }
    }

    // 2) Trộn thứ tự câu hỏi (các mức độ xen kẽ nhau)
    shuffleQuestions(chosen, rng);

    // 3) Lưu đề vào DSLK đôi; mỗi câu được sao chép và trộn thứ tự đáp án
    TreeNode<Question>* examSubj = st.exams.root->getOrAddChild(subjectID);
    TreeNode<Question>* examNode = examSubj->addChild(examCode);
    for (int i = 0; i < chosen.count; ++i) {
        const Question& src = *chosen.items[i];
        Question copy = src;

        int perm[4] = {0, 1, 2, 3};
        for (int k = 3; k > 0; --k) {
            int j = rng.below(k + 1);
            int t = perm[k];
            perm[k] = perm[j];
            perm[j] = t;
        }
        int oldCorrect = src.correctAns - 'A';
        for (int k = 0; k < 4; ++k) {
            copy.options[k] = src.options[perm[k]];
            if (perm[k] == oldCorrect) copy.correctAns = static_cast<char>('A' + k);
        }
        examNode->items.pushBack(copy);
    }

    st.examIndex.insert(examCode, indexOfChild(st.exams.root, examSubj));
}

ExamPaperInfo makeInfo(const TreeNode<Question>* examNode) {
    ExamPaperInfo info;
    info.examCode = examNode->key;
    info.subjectID = examNode->parent->key;
    info.totalQuestions = examNode->items.size();
    info.time = info.totalQuestions * MINUTES_PER_QUESTION;
    return info;
}

}  // namespace

// ============================================================================
// Ngân hàng câu hỏi
// ============================================================================
int addQuestion(const Question& q) {
    ExamBankState& st = state();

    if (q.subjectID.empty() || q.content.empty()) return -1;
    if (!validDifficulty(q.difficulty)) return -1;
    for (int i = 0; i < 4; ++i) {
        if (q.options[i].empty()) return -1;
    }
    char ans = q.correctAns;
    if (ans >= 'a' && ans <= 'd') ans = static_cast<char>(ans - 'a' + 'A');
    if (ans < 'A' || ans > 'D') return -1;

    std::string key = std::to_string(q.questionID);
    int existing = 0;
    if (st.questionIndex.find(key, existing)) return -2;

    TreeNode<Question>* subj = st.bank.root->findChild(q.subjectID);
    if (subj == nullptr) {
        subj = st.bank.root->addChild(q.subjectID);
        subj->addChild("1");        // thứ tự con = độ khó 1, 2, 3
        subj->addChild("2");
        subj->addChild("3");
    }
    int subjIdx = indexOfChild(st.bank.root, subj);

    Question copy = q;
    copy.correctAns = ans;
    subj->childAt(q.difficulty - 1)->items.pushBack(copy);
    st.questionIndex.insert(key, subjIdx * 4 + q.difficulty);
    return 0;
}

int removeQuestion(int questionID) {
    ExamBankState& st = state();
    std::string key = std::to_string(questionID);
    int code = 0;
    if (!st.questionIndex.find(key, code)) return -1;

    TreeNode<Question>* subj = st.bank.root->childAt(code / 4);
    TreeNode<Question>* level = (subj != nullptr) ? subj->childAt(code % 4 - 1) : nullptr;
    if (level != nullptr) {
        for (ListNode<Question>* p = level->items.head; p != nullptr; p = p->next) {
            if (p->data.questionID == questionID) {
                level->items.remove(p);     // O(1) nhờ DSLK đôi
                break;
            }
        }
    }
    st.questionIndex.remove(key);
    return 0;   // các đề đã sinh có bản sao riêng nên không bị ảnh hưởng
}

int listQuestions(const std::string& subjectID, int difficultyFilter, DynamicArray<Question>& outList) {
    arrClear(outList);
    if (difficultyFilter < 0 || difficultyFilter > 3) return -1;

    TreeNode<Question>* subj = state().bank.root->findChild(subjectID);
    if (subj == nullptr) return 0;

    for (int d = 1; d <= 3; ++d) {
        if (difficultyFilter != 0 && difficultyFilter != d) continue;
        TreeNode<Question>* level = subj->childAt(d - 1);
        for (ListNode<Question>* p = level->items.head; p != nullptr; p = p->next) {
            arrPush(outList, p->data);
        }
    }
    return 0;
}

int countQuestions(const std::string& subjectID, int difficulty) {
    if (difficulty < 0 || difficulty > 3) return -1;
    TreeNode<Question>* subj = state().bank.root->findChild(subjectID);
    if (subj == nullptr) return 0;
    if (difficulty == 0) return subj->countItems();
    return subj->childAt(difficulty - 1)->items.size();
}

// ============================================================================
// Tổ chức đề thi
// ============================================================================
int generateExam(const std::string& subjectID, const std::string& examCode,
                 int easyCnt, int medCnt, int hardCnt) {
    int need[3] = {easyCnt, medCnt, hardCnt};
    if (examCode.empty()) return -1;
    int rc = checkExamRequest(subjectID, need);
    if (rc == -1) return -1;

    int existing = 0;
    if (state().examIndex.find(examCode, existing)) return -2;
    if (rc != 0) return rc;

    buildExam(subjectID, examCode, need);
    return 0;
}

int generateExamCode(const std::string& subjectID, std::string& outCode) {
    if (subjectID.empty()) return -1;
    for (int n = MIN_CODE_SUFFIX; n <= MAX_CODE_SUFFIX; ++n) {
        std::string code = subjectID + "-" + std::to_string(n);
        int existing = 0;
        if (!state().examIndex.find(code, existing)) {
            outCode = code;
            return 0;
        }
    }
    return -1;      // đã dùng hết 899 mã của môn này
}

int generateExamSet(const std::string& subjectID, int numCodes, int easyCnt, int medCnt, int hardCnt,
                    DynamicArray<ExamPaperInfo>& outInfos) {
    arrClear(outInfos);
    int need[3] = {easyCnt, medCnt, hardCnt};
    if (numCodes < 1) return -1;
    int rc = checkExamRequest(subjectID, need);
    if (rc != 0) return rc;     // kiểm tra trước nên không tạo dở dang

    int made = 0;
    for (int i = 0; i < numCodes; ++i) {
        std::string code;
        if (generateExamCode(subjectID, code) != 0) break;
        buildExam(subjectID, code, need);

        TreeNode<Question>* examSubj = state().exams.root->findChild(subjectID);
        arrPush(outInfos, makeInfo(examSubj->findChild(code)));
        ++made;
    }
    return made;
}

int listExams(const std::string& subjectID, DynamicArray<ExamPaperInfo>& outList) {
    arrClear(outList);
    TreeNode<Question>* examsRoot = state().exams.root;

    for (TreeNode<Question>* subj = examsRoot->firstChild; subj != nullptr; subj = subj->nextSibling) {
        if (!subjectID.empty() && subj->key != subjectID) continue;
        for (TreeNode<Question>* e = subj->firstChild; e != nullptr; e = e->nextSibling) {
            arrPush(outList, makeInfo(e));
        }
    }
    return 0;
}

// ============================================================================
// Điều hướng câu hỏi trong đề đang chọn (con trỏ trên DSLK đôi)
// ============================================================================
int selectExam(const std::string& examCode) {
    ExamBankState& st = state();
    int subjIdx = 0;
    if (!st.examIndex.find(examCode, subjIdx)) return -1;

    TreeNode<Question>* subj = st.exams.root->childAt(subjIdx);
    TreeNode<Question>* exam = (subj != nullptr) ? subj->findChild(examCode) : nullptr;
    if (exam == nullptr) return -1;

    st.curExam = exam;
    st.cursor = exam->items.head;
    st.cursorIndex = (st.cursor != nullptr) ? 0 : -1;
    return 0;
}

int nextQuestion(Question& outQ) {
    ExamBankState& st = state();
    if (st.curExam == nullptr || st.cursor == nullptr || st.cursor->next == nullptr) return -1;
    st.cursor = st.cursor->next;
    ++st.cursorIndex;
    outQ = st.cursor->data;
    return 0;
}

int prevQuestion(Question& outQ) {
    ExamBankState& st = state();
    if (st.curExam == nullptr || st.cursor == nullptr || st.cursor->prev == nullptr) return -1;
    st.cursor = st.cursor->prev;
    --st.cursorIndex;
    outQ = st.cursor->data;
    return 0;
}

int findQuestion(int index, Question& outQ) {
    ExamBankState& st = state();
    if (st.curExam == nullptr) return -1;
    ListNode<Question>* node = st.curExam->items.at(index);
    if (node == nullptr) return -1;
    st.cursor = node;
    st.cursorIndex = index;
    outQ = node->data;
    return 0;
}

int currentQuestionIndex() {
    ExamBankState& st = state();
    return (st.curExam != nullptr && st.cursor != nullptr) ? st.cursorIndex : -1;
}

void resetExamBank() {
    state().reset();
}
