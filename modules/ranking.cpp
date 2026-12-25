#include "../include/module.h"
namespace {
struct ExamScoreHigher {
    bool operator()(const ExamScore& a, const ExamScore& b) const {
        if (a.score != b.score) return a.score > b.score;
        return a.studentID < b.studentID;
    }
};
struct ExamScoreLower {
    bool operator()(const ExamScore& a, const ExamScore& b) const {
        if (a.score != b.score) return a.score < b.score;
        return a.studentID > b.studentID;
    }
};

struct RankingState {
    DynamicArray<ExamScore> scores;
    DynamicArray<AppealRequest> appeals;
    Queue<int> pendingQueue;
    int nextRequestID = 1;
};
RankingState& state() {
    static RankingState s;
    return s;
}

int findScoreIndex(const DynamicArray<ExamScore>& arr,
                   const std::string& studentID,
                   const std::string& subjectID) {
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i].studentID == studentID && arr[i].subjectID == subjectID) {
            return i;
        }
    }
    return -1;
}

int findAppealIndex(const DynamicArray<AppealRequest>& arr, int requestID) {
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i].requestID == requestID) {
            return i;
        }
    }
    return -1;
}

void assignRanks(DynamicArray<ExamScore>& sortedList) {
    for (int i = 0; i < sortedList.size(); ++i) {
        if (i == 0) {
            sortedList[i].rank = 1;
        } else if (sortedList[i].score == sortedList[i - 1].score) {
            sortedList[i].rank = sortedList[i - 1].rank;
        } else {
            sortedList[i].rank = i + 1;
        }
    }
}
} // namespace

int upsertScore(const ExamScore& sc) {
    if (sc.studentID.empty() || sc.subjectID.empty()) {
        return -1;
    }
    RankingState& st = state();
    int idx = findScoreIndex(st.scores, sc.studentID, sc.subjectID);
    ExamScore entry = sc;
    entry.rank = 0;
    if (idx != -1) {
        st.scores[idx] = entry;
    } else {
        st.scores.push_back(entry);
    }
    return 0;
}

int findScore(const std::string& studentID, const std::string& subjectID, ExamScore& outSc) {
    RankingState& st = state();
    int idx = findScoreIndex(st.scores, studentID, subjectID);
    if (idx == -1) {
        return -1;
    }
    outSc = st.scores[idx];
    int rank = 1;
    for (int i = 0; i < st.scores.size(); ++i) {
        if (i == idx) continue;
        if (st.scores[i].subjectID == subjectID && st.scores[i].score > outSc.score) {
            ++rank;
        }
    }
    outSc.rank = rank;
    return 0;
}

int getLeaderboard(const std::string& subjectID, DynamicArray<ExamScore>& outList) {
    outList.clear();
    RankingState& st = state();
    Heap<ExamScore, ExamScoreHigher> maxHeap;
    for (int i = 0; i < st.scores.size(); ++i) {
        if (st.scores[i].subjectID == subjectID) {
            maxHeap.push(st.scores[i]);
        }
    }
    while (!maxHeap.empty()) {
        outList.push_back(maxHeap.top());
        maxHeap.pop();
    }
    assignRanks(outList);
    return 0;
}

 getTopK(const std::string& subjectID, int k, DynamicArray<ExamScore>& outList) {
    outList.clear();
    if (k <= 0) {
        return 0;
    }
    RankingState& st = state();
    ExamScoreHigher better;
    Heap<ExamScore, ExamScoreLower> minHeap;
    for (int i = 0; i < st.scores.size(); ++i) {
        if (st.scores[i].subjectID != subjectID) continue;
        if (minHeap.size() < k) {
            minHeap.push(st.scores[i]);
        } else if (better(st.scores[i], minHeap.top())) {
            minHeap.pop();
            minHeap.push(st.scores[i]);
        }
    }
    int m = minHeap.size();
    if (m == 0) {
        return 0;
    }
    DynamicArray<ExamScore> temp;
    temp.reserve(m);
    while (!minHeap.empty()) {
        temp.push_back(minHeap.top());
        minHeap.pop();
    }
    for (int i = m - 1; i >= 0; --i) {
        outList.push_back(temp[i]);
    }
    assignRanks(outList);
    return 0;
}

int submitAppeal(const std::string& studentID, const std::string& subjectID, const std::string& reason) {
    if (studentID.empty() || subjectID.empty()) {
        return -1;
    }
    RankingState& st = state();
    double currentScore = 0.0;
    int sIdx = findScoreIndex(st.scores, studentID, subjectID);
    if (sIdx != -1) {
        currentScore = st.scores[sIdx].score;
    }
    AppealRequest req;
    req.requestID = st.nextRequestID++;
    req.studentID = studentID;
    req.subjectID = subjectID;
    req.reason = reason;
    req.oldScore = currentScore;
    req.newScore = currentScore;
    req.status = 0; // 0 = Dang xu ly
    st.appeals.push_back(req);
    st.pendingQueue.push(req.requestID);
    return req.requestID;
}

int peekAppeal(AppealRequest& outReq) {
    RankingState& st = state();
    int reqID = 0;
    while (st.pendingQueue.peek(reqID)) {
        int aIdx = findAppealIndex(st.appeals, reqID);
        if (aIdx != -1 && st.appeals[aIdx].status == 0) {
            outReq = st.appeals[aIdx];
            return 0;
        }
        st.pendingQueue.pop(reqID);
    }
    return -1;
}

int processNextAppeal(bool approve, double updatedScore, AppealRequest& outProcessed) {
    RankingState& st = state();
    int reqID = 0;
    while (st.pendingQueue.pop(reqID)) {
        int aIdx = findAppealIndex(st.appeals, reqID);
        if (aIdx == -1 || st.appeals[aIdx].status != 0) {
            continue;
        }
        AppealRequest& req = st.appeals[aIdx];
        if (approve) {
            req.status = 1; // 1 = Chap nhan
            req.newScore = updatedScore;
            ExamScore updatedEntry;
            updatedEntry.studentID = req.studentID;
            updatedEntry.subjectID = req.subjectID;
            updatedEntry.score = updatedScore;
            updatedEntry.rank = 0;
            upsertScore(updatedEntry);
        } else {
            req.status = 2; // 2 = Tu choi
            req.newScore = req.oldScore;
        }
        outProcessed = req;
        return 0;
    }
    return -1;
}

int listPendingAppeals(DynamicArray<AppealRequest>& outList) {
    outList.clear();
    RankingState& st = state();
    for (int i = 0; i < st.appeals.size(); ++i) {
        if (st.appeals[i].status == 0) {
            outList.push_back(st.appeals[i]);
        }
    }
    return 0;
}