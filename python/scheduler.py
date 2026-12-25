import json
import os
from datetime import date, timedelta
import questionary
from rich import box
from rich.table import Table
from core import CUSTOM_STYLE, SCRIPT_DIR, console, exam_core, measure_time, quicksort

SHIFT_PRESETS = {
    "4": ["07:00-09:00", "09:30-11:30", "12:30-14:30", "15:00-17:00"],
    "5": ["07:00-08:30", "09:00-10:30", "12:30-14:00", "14:15-15:45", "16:00-17:30"],
    "6": ["07:00-08:30", "08:45-10:15", "10:30-12:00", "12:30-14:00", "14:15-15:45", "16:00-17:30"],
}


def get_exam_datetime(slot_id, start_date, shift_times):
    slots_per_day = len(shift_times)
    day_index = (slot_id - 1) // slots_per_day
    shift_index = (slot_id - 1) % slots_per_day

    exam_date = start_date + timedelta(days=day_index)

    thu = ["T2", "T3", "T4", "T5", "T6", "T7", "CN"][exam_date.weekday()]
    return f"{thu} {exam_date.strftime('%d/%m/%Y')}", f"Ca {shift_index + 1} ({shift_times[shift_index]})"



def show_schedule(mgr):
    preset_choice = questionary.select(
        "Số ca thi mỗi ngày:",
        choices=[
            "4 ca/ngày",
            "5 ca/ngày",
            "6 ca/ngày",
        ],
        style=CUSTOM_STYLE,
        pointer=">",
        instruction="Dùng phím mũi tên để chọn, Enter để xác nhận",
    ).ask()
    if preset_choice is None:
        return
    shift_times = SHIFT_PRESETS[preset_choice[0]]

    exam_core.build_conflict_graph(mgr)
    slots = exam_core.generate_schedule(mgr)
    exam_details = exam_core.assign_all(mgr, slots)

    with open(os.path.join(SCRIPT_DIR, "exam_details.json"), "w", encoding="utf-8") as f:
        json.dump(exam_details, f, ensure_ascii=False, indent=4)

    rows = [
        (sl["slotID"], sl["subjectID"], sl["subjectName"], str(sl["studentCount"]), sl["roomIDs"])
        for sl in slots
    ]
    rows = quicksort(rows, key=lambda x: x[0])

    total_slots = max((r[0] for r in rows), default=0)
    total_days = (total_slots - 1) // len(shift_times) + 1 if total_slots else 0
    start_date = date.today() + timedelta(days=7)

    table = Table(
        title=f"[bold #38bdf8]Lịch thi: {total_days} ngày, {len(shift_times)} ca/ngày[/bold #38bdf8]",
        box=box.ROUNDED,
        border_style="#38bdf8",
        header_style="bold #ffffff",
    )
    table.add_column("Ngày thi", style="bold #facc15", no_wrap=True)
    table.add_column("Ca & Giờ thi", style="bold #38bdf8", no_wrap=True)
    table.add_column("Mã môn", style="bold #34d399")
    table.add_column("Tên môn", style="#ffffff", max_width=34)
    table.add_column("Số SV", justify="right", style="bold #c084fc")
    table.add_column("Phòng thi", style="#e2e8f0", max_width=32)

    schedule = []
    prev_day = None
    for slot_id, sub_id, sub_name, cnt, room_id in rows:
        day_str, shift_str = get_exam_datetime(slot_id, start_date, shift_times)
        if prev_day is not None and day_str != prev_day:
            table.add_section()
        prev_day = day_str
        schedule.append({
            "day": day_str,
            "shift": shift_str,
            "subject_id": sub_id,
            "subject_name": sub_name,
            "student_count": cnt,
            "room_id": room_id,
        })
        table.add_row(day_str, shift_str, sub_id, sub_name, cnt, room_id)

    with open(os.path.join(SCRIPT_DIR, "exam_schedule.json"), "w", encoding="utf-8") as f:
        json.dump(schedule, f, ensure_ascii=False, indent=4)
    console.print(table)
