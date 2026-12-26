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
    t_schedules, t_find_student, t_topK = [], [], []
    rooms = generate_room()
    _, _, subjects, questions = load_all_data()
    subject = [108, 164, 220, 276, 332, 388, 444, 500]  
    all_students = [generate_student() for _ in range(max(datas))]
    prev = 0
    for data in datas:
        used_id.clear()
        students = all_students[:data]
        mgr = init_engine(students, rooms, subjects, questions)
        exam_core.build_conflict_graph(mgr)
        _, ms_s = measure_time(exam_core.generate_schedule)(mgr)
        subjects += [{"code": random.choices(["MI", "IT"])[0] + str(random.randint(1, 1000)), "name": str(random.randint(1,1000)), "year": random.randint(1, 4)} for _ in range(56)]


        t0 = time.perf_counter()
        for i in range(5000):
            mgr.find_student(students[i % data]["studentId"])
        us_f = (time.perf_counter() - t0) * 1e6 / 5000

        for s in all_students[prev:data]:
            for item in s["subjectIDs"]:
                for sub, sc in item.items():
                    exam_core.upsert_score(s["studentId"], sub, sc)
        prev = data
        t0 = time.perf_counter()
        for _ in range(100):
            exam_core.get_top_k("MI3060", 10)
        ms_t = (time.perf_counter() - t0) * 1000 / 100

        t_topK.append(ms_t)
        t_find_student.append(us_f)
        t_schedules.append(ms_s)

    plt.rcParams.update({
        "figure.facecolor": "#ffffff",
        "axes.facecolor": "#f8fafc",
        "axes.edgecolor": "#cbd5e1",
        "axes.labelcolor": "#1e293b",
        "text.color": "#0f172a",
        "xtick.color": "#334155",
        "ytick.color": "#334155",
    })

    fig, (ax1, ax2, ax3) = plt.subplots(1, 3, figsize=(18, 4.8))

    ax1.plot(subject, t_schedules, marker="o", color="#0284c7", linewidth=2, label="generateSchedule (Welsh-Powell)")
    ax1.set_title("Thời gian lập lịch thi (ms)", fontweight="bold")
    ax1.set_xlabel("Số môn học (V)")
    ax1.set_ylabel("Thời gian (ms)")
    ax1.set_ylim(0, max(t_schedules) * 2)
    ax1.grid(color="#e2e8f0", linestyle="--")
    ax1.legend(facecolor="#ffffff", edgecolor="#cbd5e1")

    ax2.plot(datas, t_find_student, marker="o", color="#059669", linewidth=2, label="findStudent (HashTable)")
    ax2.set_title("Thời gian tra cứu SV trung bình (µs)", fontweight="bold")
    ax2.set_xlabel("Số sinh viên (N)")
    ax2.set_ylabel("Thời gian (µs)")
    ax2.set_ylim(0, max(t_find_student) * 2)
    ax2.grid(color="#e2e8f0", linestyle="--")
    ax2.legend(facecolor="#ffffff", edgecolor="#cbd5e1")

    ax3.plot(datas, t_topK, marker="o", color="#d97706", linewidth=2, label="getTopK (MinHeap)")
    ax3.set_title("Thời gian tìm Top-10 SV (ms)", fontweight="bold")
    ax3.set_xlabel("Số sinh viên (N)")
    ax3.set_ylabel("Thời gian (ms)")
    ax3.set_ylim(0, max(t_topK) * 2)
    ax3.grid(color="#e2e8f0", linestyle="--")
    ax3.legend(facecolor="#ffffff", edgecolor="#cbd5e1")

    plt.tight_layout()
    plt.savefig("benchmark.png", dpi=200, facecolor="#ffffff")
    console.print("[bold #059669]Đã xuất benchmark.png![/bold #059669]")

