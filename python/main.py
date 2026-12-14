import json
import os
import random
import questionary
import subprocess
from datetime import date, timedelta
from rich import box
from rich.console import Console
from rich.panel import Panel
from rich.table import Table
from generate_data import generate_student, generate_room, used_id

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)
SCHEDULER_BIN = os.path.join(ROOT_DIR, "bin", "scheduler_cli")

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

def load_json(filename):
    path = os.path.join(SCRIPT_DIR, filename)
    if not os.path.exists(path):
        return []
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)

def load_all_data():
    students = load_json("student.json")
    rooms = load_json("room.json")
    subs = {}
    for item in load_json("FaMI.json") + load_json("SoICT.json"):
        subs[item["code"]] = item
    return students, rooms, list(subs.values())

def call_scheduler_cpp(students, rooms, subjects, cmd_line):
    lines = [f"SUBJECT|{s['code']}|{s['name']}|{s['year']}" for s in subjects]
    lines += [f"ROOM|{r['roomId']}|{r['rows']}|{r['cols']}" for r in rooms]
    lines += [f"STUDENT|{s['studentId']}|{s['name']}|{s['dob']}|{';'.join(s['subjectIDs'])}" for s in students]
    lines.append(cmd_line)

    res = subprocess.run(
        [SCHEDULER_BIN],
        input="\n".join(lines),
        text=True,
        capture_output=True
    )
    return res.stdout.splitlines()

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


def show_schedule(students, rooms, subjects):
    if not os.path.exists(SCHEDULER_BIN):
        console.print("[bold red]Một lỗi đã xảy ra[/bold red]")
        return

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

    with console.status("[bold green]Đang lập lịch thi...[/bold green]", spinner="dots"):
        output_lines = call_scheduler_cpp(students, rooms, subjects, "SCHEDULE")

    rows = []
    for line in output_lines:
        if line.startswith("SLOT|"):
            _, slot_id, sub_id, sub_name, cnt, room_id = line.split("|", 5)
            rows.append((int(slot_id), sub_id, sub_name, cnt, room_id))
    rows.sort()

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

    prev_day = None
    for slot_id, sub_id, sub_name, cnt, room_id in rows:
        day_str, shift_str = get_exam_datetime(slot_id, start_date, shift_times)
        if prev_day is not None and day_str != prev_day:
            table.add_section()
        prev_day = day_str
        table.add_row(day_str, shift_str, sub_id, sub_name, cnt, room_id)

    console.print(table)



def show_header(students, rooms, subjects):
    console.clear()
    info = (
        f"[bold #38bdf8]HỆ THỐNG TỔ CHỨC & QUẢN LÝ KỲ THI[/bold #38bdf8]\n"
        f"[#cbd5e1]Sinh viên:[/#cbd5e1] [bold #ffffff]{len(students)}[/bold #ffffff]   "
        f"[#cbd5e1]Phòng thi:[/#cbd5e1] [bold #ffffff]{len(rooms)}[/bold #ffffff]   "
        f"[#cbd5e1]Môn học:[/#cbd5e1] [bold #ffffff]{len(subjects)}[/bold #ffffff]"
    )
    console.print(Panel(info, box=box.ROUNDED, border_style="#38bdf8", expand=False))

def pause():
    questionary.press_any_key_to_continue("Nhấn phím bất kỳ để tiếp tục...", style=CUSTOM_STYLE).ask()

def main():
    students, rooms, subjects = load_all_data()

    while True:
        show_header(students, rooms, subjects)
        choice = questionary.select(
            "Chọn chức năng:",
            choices=[
                "1. Quản lý thí sinh",
                "2. Quản lý phòng thi",
                "3. Lập lịch thi",
                "4. Thống kê & Phân tích",
                "5. Tạo dữ liệu giả lập",
                "0. Thoát"
            ],
            style=CUSTOM_STYLE,
            pointer=">",
            instruction="Dùng phím mũi tên để di chuyển, Enter để chọn"
        ).ask()

        if choice is None or choice.startswith("0"):
            console.print("[bold #34d399]Tạm biệt![/bold #34d399]")
            break

        elif choice.startswith("5"):
            with console.status("[bold #38bdf8]Đang sinh dữ liệu mẫu...[/bold #38bdf8]", spinner="dots"):
                used_id.clear()
                with open(os.path.join(SCRIPT_DIR, "room.json"), "w", encoding="utf-8") as f:
                    json.dump(generate_room(), f, ensure_ascii=False, indent=4)
                with open(os.path.join(SCRIPT_DIR, "student.json"), "w", encoding="utf-8") as f:
                    json.dump([generate_student() for _ in range(random.randint(8000, 9000))], f, ensure_ascii=False, indent=4)
                students, rooms, subjects = load_all_data()
            console.print("[bold #34d399]Tạo dữ liệu giả lập thành công![/bold #34d399]")
        elif choice.startswith("3"):
            show_schedule(students, rooms, subjects)
        else:
            console.print("[bold #facc15]Chức năng này đang được phát triển...[/bold #facc15]")
        pause()

if __name__ == "__main__":
    main()