import json
import os
from rich import box
from rich.table import Table
from core import SCRIPT_DIR, exam_core, console, CUSTOM_STYLE
import questionary

def show_stat():
    with open(os.path.join(SCRIPT_DIR, "student.json"), "r", encoding="utf-8") as f:
        scores = json.load(f)
    for s in scores:
        for item in s["subjectIDs"]:
            for sub, score in item.items():
                exam_core.upsert_score(s["studentId"], sub, score)
    choice = questionary.text(
        "Nhập mã môn thi:",
        style=CUSTOM_STYLE,
    ).ask()
    k = questionary.text(
        "Nhập số lượng sinh viên muốn xem (k):",
        style=CUSTOM_STYLE,
        default="full",
    ).ask()
    if not choice:
        return
    if k == "full":
        exam_scores = exam_core.get_leaderboard(choice)
    else:
        exam_scores = exam_core.get_top_k(choice, int(k))
    if not exam_scores:
        console.print("[bold #f87171]Chưa có dữ liệu điểm thi![/bold #f87171]")
        return
    
    with open(os.path.join(SCRIPT_DIR, "MI1.json"), "r", encoding="utf-8") as f:
        data_fami = json.load(f)
    with open(os.path.join(SCRIPT_DIR, "IT1.json"), "r", encoding="utf-8") as f:
        data_soict = json.load(f)

    subject_data = {item["code"]: item["name"] for item in data_fami + data_soict}

    table = Table(title=f"Danh sách điểm thi môn {subject_data[choice]}-{choice}", box=box.ROUNDED, border_style="#38bdf8")
    table.add_column("Xếp hạng", style="yellow")
    table.add_column("Mã sinh viên", style="cyan", no_wrap=True)
    table.add_column("Điểm thi", style="green")

    for score in exam_scores:
        table.add_row(str(score["rank"]), score["studentID"], str(score["score"]))

    console.print(table)