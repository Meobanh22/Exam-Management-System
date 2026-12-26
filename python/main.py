import json
import os
import random
import questionary
from rich import box
from rich.panel import Panel
from core import CUSTOM_STYLE, SCRIPT_DIR, console, init_engine, load_all_data, pause
from generate_data import generate_exam_bank, generate_room, generate_student, used_id
from scheduler import show_schedule
from student_mgr import show_students
from ranking import show_stat
from exam_bank import do_exam, exam


def show_header(students, rooms, ):
    console.clear()
    info = (
        f"[bold #38bdf8]HỆ THỐNG TỔ CHỨC & QUẢN LÝ KỲ THI[/bold #38bdf8]\n"
        f"[#cbd5e1]Sinh viên:[/#cbd5e1] [bold #ffffff]{len(students)}[/bold #ffffff]   "
        f"[#cbd5e1]Phòng thi:[/#cbd5e1] [bold #ffffff]{len(rooms)}[/bold #ffffff]   "
    )
    console.print(Panel(info, box=box.ROUNDED, border_style="#38bdf8", expand=False))


def main():
    students, rooms, subjects, questions = load_all_data()
    mgr = init_engine(students, rooms, subjects, questions)

    while True:
        show_header(students, rooms)
        choice = questionary.select(
            "Chọn chức năng:",
            choices=[
                "1. Quản lý thí sinh",
                "2. Xem danh sách xếp hạng theo môn học",
                "3. Thi",
                "4. Tạo dữ liệu giả lập",
                "5. Đo thời gian thực thi",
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
            show_stat()
        elif choice.startswith("3"):
            func = questionary.select(
                "Chọn chức năng:",
                choices=[
                    "1. Xếp lịch thi",
                    "2. Tạo đề thi",
                    "3. Thi",
                    "0. Quay lại"
                ],
                style=CUSTOM_STYLE,
                pointer=">",
                instruction="Dùng phím mũi tên để chọn, Enter để chọn"
            ).ask()
            if func is None or func.startswith("0"):
                continue
            elif func.startswith("1"):
                show_schedule(mgr)
            elif func.startswith("2"):
                exam()
            elif func.startswith("3"):
                do_exam()
        elif choice.startswith("4"):
            with console.status("[bold #38bdf8]Đang sinh dữ liệu mẫu...[/bold #38bdf8]", spinner="dots"):
                used_id.clear()
                with open(os.path.join(SCRIPT_DIR, "room.json"), "w", encoding="utf-8") as f:
                    json.dump(generate_room(), f, ensure_ascii=False, indent=4)
                with open(os.path.join(SCRIPT_DIR, "student.json"), "w", encoding="utf-8") as f:
                    json.dump([generate_student() for _ in range(random.randint(8000, 9000))], f, ensure_ascii=False, indent=4)
                with open(os.path.join(SCRIPT_DIR, "exam_bank.json"), "w", encoding="utf-8") as f:
                    json.dump(generate_exam_bank(100,100,100), f, ensure_ascii=False, indent=4)
                students, rooms, subjects, questions = load_all_data()
            mgr = init_engine(students, rooms, subjects, questions)
            console.print("[bold #34d399]Tạo dữ liệu giả lập thành công![/bold #34d399]")
        elif choice.startswith("5"):
            with console.status("[bold #38bdf8]Đang đo thời gian thực thi...[/bold #38bdf8]", spinner="dots"):
                from time_measure import main as measure_main
                measure_main()
            console.print("[bold #34d399]Đo thời gian thực thi hoàn tất![/bold #34d399]")
        pause()


if __name__ == "__main__":
    main()
