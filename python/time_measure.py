import functools
import matplotlib.pyplot as plt
import time
import random
from core import console, CUSTOM_STYLE , init_engine, exam_core, load_all_data
from generate_data import generate_room, generate_student, used_id

def measure_time(func):
    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        t0 = time.perf_counter()
        result = func(*args, **kwargs)
        elapsed_ms = (time.perf_counter() - t0) * 1000
        return result, elapsed_ms
    return wrapper


def main():
    datas = [100, 500, 1000, 2000, 4000, 6000, 8000, 10000]    
    t_schedules, t_find_student, t_topK, t_exam = [], [], [], []
    rooms = generate_room()
    _, _, subjects, questions = load_all_data()
    all_subject = [108, 164, 220, 276, 332, 388, 444, 500]  
    all_students = [generate_student() for _ in range(max(datas))]
    all_questions = [30, 100, 200, 300, 450, 600, 750, 900]
    questions += [
        {"questionID": 100000 + i, "subjectID": "BENCH", "difficulty": (i % 3) + 1,
         "content": f"Q{i}", "options": ["A", "B", "C", "D"], "correctAns": "A"}
        for i in range(900)
    ]
    prev = 0
    for data, question in zip(datas, all_questions):
        used_id.clear()
        students = all_students[:data]
        mgr = init_engine(students, rooms, subjects, questions)

        # schedule
        exam_core.build_conflict_graph(mgr)
        _, ms_s = measure_time(exam_core.generate_schedule)(mgr)
        subjects += [{"code": random.choices(["MI", "IT"])[0] + str(random.randint(1, 1000)), "name": str(random.randint(1,1000)), "year": random.randint(1, 4)} for _ in range(56)]

        # find student
        t0 = time.perf_counter()
        for i in range(5000):
            mgr.find_student(students[i % data]["studentId"])
        us_f = (time.perf_counter() - t0) * 1e6 / 5000

        # top K
        for s in all_students[prev:data]:
            for item in s["subjectIDs"]:
                for sub, sc in item.items():
                    exam_core.upsert_score(s["studentId"], sub, sc)
        prev = data
        t0 = time.perf_counter()
        for _ in range(100):
            exam_core.get_top_k("MI3060", 10)
        ms_t = (time.perf_counter() - t0) * 1000 / 100

        # generate exam
        k = question // 3
        ms_exam = min(
            measure_time(exam_core.generate_exam)("BENCH", f"B-{question}-{r}", k, k, k)[1]
            for r in range(5)
        )

        t_topK.append(ms_t)
        t_find_student.append(us_f)
        t_schedules.append(ms_s)
        t_exam.append(ms_exam)

    plt.rcParams.update({
        "figure.facecolor": "#ffffff",
        "axes.facecolor": "#f8fafc",
        "axes.edgecolor": "#cbd5e1",
        "axes.labelcolor": "#1e293b",
        "text.color": "#0f172a",
        "xtick.color": "#334155",
        "ytick.color": "#334155",
    })

    def save_chart(x, y, title, xlabel, ylabel, color, label, filename):
        fig, ax = plt.subplots(figsize=(6.5, 4.5))
        ax.plot(x, y, marker="o", color=color, linewidth=2, label=label)
        ax.set_title(title, fontweight="bold")
        ax.set_xlabel(xlabel)
        ax.set_ylabel(ylabel)
        ax.set_ylim(0, max(y) * 2)
        ax.grid(color="#e2e8f0", linestyle="--")
        ax.legend(facecolor="#ffffff", edgecolor="#cbd5e1")
        plt.tight_layout()
        plt.savefig(filename, dpi=200, facecolor="#ffffff")
        plt.close(fig)

    save_chart(all_subject, t_schedules, "Đồ thị thời gian lập lịch thi (ms)", "Số môn học (V)", "Thời gian (ms)", "#0284c7", "generateSchedule (Welsh-Powell)", "bench_schedule.png")
    save_chart(datas, t_find_student, "Đồ thị thời gian tra cứu SV trung bình (µs)", "Số sinh viên (N)", "Thời gian (µs)", "#059669", "findStudent (HashTable)", "bench_find_student.png")
    save_chart(datas, t_topK, "Đồ thị thời gian tìm Top-10 SV (ms)", "Số sinh viên (N)", "Thời gian (ms)", "#d97706", "getTopK (MinHeap)", "bench_topk.png")
    save_chart(all_questions, t_exam, "Đồ thị thời gian sinh & trộn đề thi (ms)", "Số câu hỏi trong đề (Q)", "Thời gian (ms)", "#7c3aed", "generateExam (Fisher-Yates)", "bench_exam.png")


if __name__ == "__main__":
    main()


