import json
import os
import questionary
from rich import box
from rich.table import Table
from core import CUSTOM_STYLE, SCRIPT_DIR, console, save_students


def find_sv(mgr):
    mssv = questionary.text(
        "Nhập mã sinh viên:",
        style=CUSTOM_STYLE,
    ).ask()
    if not mssv:
        return
    sv = mgr.find_student(mssv)
    if sv is None:
        console.print("[bold #f43f5e]Không tìm thấy sinh viên![/bold #f43f5e]")
        return
    return sv

def find_student(mgr):
    sv = find_sv(mgr)
    if sv is None:
        return
    table = Table(box=box.ROUNDED, border_style="#38bdf8")
    table.add_column("Mã sinh viên", style="bold #ffffff")
    table.add_column("Tên sinh viên", style="bold #ffffff")
    table.add_column("Ngày sinh", style="bold #ffffff")
    table.add_column("Giới tính", style="bold #ffffff")
    table.add_column("Ngành học", style="bold #ffffff")
    gender = "Nam" if sv["gender"] == "Male" else "Nữ"
    table.add_row(sv["studentId"], sv["name"], sv["dob"], gender, sv["major"][:3])
    console.print(table)

    details_path = os.path.join(SCRIPT_DIR, "exam_details.json")

    scores = os.path.join(SCRIPT_DIR, "student.json")

    sched_map = {}
    sched_path = os.path.join(SCRIPT_DIR, "exam_schedule.json")
    if os.path.exists(sched_path):
        with open(sched_path, "r", encoding="utf-8") as f:
            sched_map = {item["subject_id"]: item for item in json.load(f)}

    if os.path.exists(details_path):
        with open(details_path, "r", encoding="utf-8") as f:
            exam_details = json.load(f)
        subject_table = Table(box=box.ROUNDED, border_style="#38bdf8")
        subject_table.add_column("Mã môn thi", style="bold #ffffff")
        subject_table.add_column("Tên môn thi", style="bold #ffffff")
        subject_table.add_column("Ngày thi", style="bold #ffffff")
        subject_table.add_column("Ca & Giờ thi", style="bold #ffffff")
        subject_table.add_column("Phòng thi", style="bold #ffffff")
        subject_table.add_column("Chỗ ngồi", style="bold #ffffff")
        subject_table.add_column("Điểm thi", style="bold #ffffff")
        for ex in exam_details.get(sv["studentId"], []):
            sc = sched_map.get(ex["subjectID"], {})
            subject_table.add_row(
                ex["subjectID"],
                ex["subjectName"],
                sc.get("date", "N/A"),
                sc.get("time", "N/A"),
                ex["roomID"],
                f"{ex['row']},{ex['col']}",
                scores["studentID"]["subjectIDs"]
            )
        console.print(subject_table)




def add_student(mgr, id, name, gender, dob, major, subjectIDs):
    if mgr.add_student(id, name, gender, dob, major, subjectIDs) == 0:
        console.print("[bold #34d399]Thêm sinh viên thành công![/bold #34d399]")
        save_students(mgr.get_all_students())
    else:
        console.print("[bold #f43f5e]Thêm sinh viên thất bại![/bold #f43f5e]")


def remove_student(mgr):
    sv = find_sv(mgr)
    if sv is None:
        return
    confirm = questionary.confirm(
        f"Bạn có chắc chắn muốn xóa sinh viên {sv['studentId']} - {sv['name']} không?",
        style=CUSTOM_STYLE,
    ).ask()
    if not confirm:
        return
    if mgr.remove_student(sv["studentId"]) == 0:
        console.print("[bold #34d399]Xóa sinh viên thành công![/bold #34d399]")
        save_students(mgr.get_all_students())
    else:
        console.print("[bold #f43f5e]Xóa sinh viên thất bại![/bold #f43f5e]")




def update_student(mgr, id, name, gender, dob, major, subjectIDs):
    if mgr.update_student(id, name, gender, dob, major, subjectIDs) == 0:
        console.print("[bold #34d399]Cập nhật thông tin sinh viên thành công![/bold #34d399]")
        save_students(mgr.get_all_students())
    else:
        console.print("[bold #f43f5e]Cập nhật thông tin sinh viên thất bại![/bold #f43f5e]")

def student_input():
    id = questionary.text(
        "Nhập mã sinh viên:",
        style=CUSTOM_STYLE,
    ).ask()
    if not id:
        return None
    name = questionary.text(
        "Nhập tên sinh viên:",
        style=CUSTOM_STYLE,
    ).ask()
    if not name:
        return None
    gender = questionary.select(
        "Chọn giới tính:",
        choices=["Nam", "Nữ"],
        style=CUSTOM_STYLE,
    ).ask()
    if not gender:
        return None
    gender = "Male" if gender == "Nam" else "Female"
    dob = questionary.text(
        "Nhập ngày sinh (DD/MM/YYYY):",
        style=CUSTOM_STYLE,
    ).ask()
    if not dob:
        return None
    major = questionary.select(
        "Chọn ngành học:",
        choices=["MI1", "IT1"],
        style=CUSTOM_STYLE,
    ).ask()
    if not major:
        return None
    subjectIDs = questionary.text(
        "Nhập danh sách mã môn học (cách nhau bằng dấu phẩy):",
        style=CUSTOM_STYLE,
    ).ask()
    if not subjectIDs:
        return None
    subjectIDs = [s.strip() for s in subjectIDs.split(",") if s.strip()]
    return id, name, gender, dob, major, subjectIDs

def show_students(mgr):
    choice = questionary.select(
        "Chọn chức năng:",
        choices=[
            "1. Tìm kiếm sinh viên",
            "2. Thêm sinh viên",
            "3. Xóa sinh viên",
            "4. Cập nhật thông tin sinh viên",
            "0. Quay lại"
        ],
        style=CUSTOM_STYLE,
        pointer=">",
        instruction="Dùng phím mũi tên để chọn, Enter để xác nhận",
    ).ask()
    if choice is None or choice.startswith("0"):
        return
    elif choice.startswith("1"):
        find_student(mgr)
    elif choice.startswith("2"):
        input_data = student_input()
        if input_data is None:
            console.print("[bold #f43f5e]Hủy thêm sinh viên![/bold #f43f5e]")
            return
        id, name, gender, dob, major, subjectIDs = input_data
        add_student(mgr, id, name, gender, dob, major, subjectIDs)
    elif choice.startswith("3"):
        remove_student(mgr)
    elif choice.startswith("4"):
        input_data = student_input()
        if input_data is None:
            console.print("[bold #f43f5e]Hủy cập nhật sinh viên![/bold #f43f5e]")
            return
        id, name, gender, dob, major, subjectIDs = input_data
        update_student(mgr, id, name, gender, dob, major, subjectIDs)
