import functools
import json
import os
import sys
import time
import questionary
from rich.console import Console

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)
BIN_DIR = os.path.join(ROOT_DIR, "bin")
if BIN_DIR not in sys.path:
    sys.path.insert(0, BIN_DIR)

import exam_core

console = Console()

CUSTOM_STYLE = questionary.Style([
    ("qmark", "fg:#38bdf8 bold"),
    ("question", "fg:#facc15 bold"),
    ("answer", "fg:#34d399 bold"),
    ("pointer", "fg:#f43f5e bold"),
    ("highlighted", "fg:#38bdf8 bold"),
    ("selected", "fg:#34d399 bold"),
    ("instruction", "fg:#94a3b8"),
    ("text", "fg:#ffffff"),
])


def measure_time(func):
    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        t0 = time.perf_counter()
        result = func(*args, **kwargs)
        elapsed_ms = (time.perf_counter() - t0) * 1000
        if elapsed_ms < 1:
            console.print(f"[#94a3b8]{func.__name__}:[/#94a3b8] [bold #34d399]{elapsed_ms * 1000:.2f} µs[/bold #34d399]")
        else:
            console.print(f"[#94a3b8]{func.__name__}:[/#94a3b8] [bold #34d399]{elapsed_ms:.2f} ms[/bold #34d399]")
        return result
    return wrapper


def load_all_data():
    def load_json(filename):
        path = os.path.join(SCRIPT_DIR, filename)
        if not os.path.exists(path):
            return []
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)

    students = load_json("student.json")
    rooms = load_json("room.json")
    subs = {}
    for item in load_json("MI1.json") + load_json("IT1.json"):
        subs[item["code"]] = item
    return students, rooms, list(subs.values())


def init_engine(students, rooms, subjects):
    mgr = exam_core.StudentManager()
    for s in subjects:
        exam_core.add_subject(s["code"], s["name"])
    for r in rooms:
        mgr.add_room(r["roomId"], r["rows"], r["cols"])
    for s in students:
        mgr.add_student(s["studentId"], s["name"], s["gender"], s["dob"], s["major"], s["subjectIDs"])
    return mgr

def save_students(students):
    with open(os.path.join(SCRIPT_DIR, "student.json"), "w", encoding="utf-8") as f:
        json.dump(students, f, ensure_ascii=False, indent=4)


def quicksort(arr, key=lambda x: x, reverse=False):
    arr = list(arr)
    if len(arr) <= 1:
        return arr
    pivot = key(arr[len(arr) // 2])
    less = [x for x in arr if key(x) < pivot]
    middle = [x for x in arr if key(x) == pivot]
    greater = [x for x in arr if key(x) > pivot]
    if reverse:
        return quicksort(greater, key, reverse) + middle + quicksort(less, key, reverse)
    return quicksort(less, key, reverse) + middle + quicksort(greater, key, reverse)


def pause():
    questionary.press_any_key_to_continue("Nhấn phím bất kỳ để tiếp tục...", style=CUSTOM_STYLE).ask()
