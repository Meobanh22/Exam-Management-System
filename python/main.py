import json
import os
import random
import questionary
from rich import box
from rich.panel import Panel
from core import CUSTOM_STYLE, SCRIPT_DIR, console, init_engine, load_all_data, pause
from generate_data import generate_room, generate_student, used_id
from scheduler import show_schedule
from student_mgr import show_students


def show_header(students, rooms, subjects):
    console.clear()
    info = (
        f"[bold #38bdf8]HỆ THỐNG TỔ CHỨC & QUẢN LÝ KỲ THI[/bold #38bdf8]\n"
        f"[#cbd5e1]Sinh viên:[/#cbd5e1] [bold #ffffff]{len(students)}[/bold #ffffff]   "
        f"[#cbd5e1]Phòng thi:[/#cbd5e1] [bold #ffffff]{len(rooms)}[/bold #ffffff]   "
        f"[#cbd5e1]Môn học:[/#cbd5e1] [bold #ffffff]{len(subjects)}[/bold #ffffff]"
    )
    console.print(Panel(info, box=box.ROUNDED, border_style="#38bdf8", expand=False))


def main():
    students, rooms, subjects = load_all_data()
    mgr = init_engine(students, rooms, subjects)

    while True:
        show_header(students, rooms, subjects)
        choice = questionary.select(
            "Chọn chức năng:",
            choices=[
                "1. Quản lý thí sinh",
                "2. Quản lý phòng thi",
                "3. Lập lịch thi",
                "4. Tạo dữ liệu giả lập",
                "0. Thoát"
            ],
            style=CUSTOM_STYLE,
            pointer=">",
            instruction="Dùng phím mũi tên để chọn, Enter để chọn"
        ).ask()

        if choice is None or choice.startswith("0"):
            console.print("[bold #34d399]Tạm biệt![/bold #34d399]")
            break
        elif choice.startswith("1"):
            show_students(mgr)
        elif choice.startswith("2"):
            pass
        elif choice.startswith("3"):
            show_schedule(mgr)
        elif choice.startswith("4"):
            with console.status("[bold #38bdf8]Đang sinh dữ liệu mẫu...[/bold #38bdf8]", spinner="dots"):
                used_id.clear()
                with open(os.path.join(SCRIPT_DIR, "room.json"), "w", encoding="utf-8") as f:
                    json.dump(generate_room(), f, ensure_ascii=False, indent=4)
                with open(os.path.join(SCRIPT_DIR, "student.json"), "w", encoding="utf-8") as f:
                    json.dump([generate_student() for _ in range(random.randint(8000, 9000))], f, ensure_ascii=False, indent=4)
                students, rooms, subjects = load_all_data()
            mgr = init_engine(students, rooms, subjects)
            console.print("[bold #34d399]Tạo dữ liệu giả lập thành công![/bold #34d399]")
        pause()


if __name__ == "__main__":
    main()
