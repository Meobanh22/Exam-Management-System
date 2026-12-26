import questionary
from core import console, CUSTOM_STYLE, exam_core, SCRIPT_DIR
import json
import os
import random

def exam():
    with open(os.path.join(SCRIPT_DIR, "IT1.json"), "r", encoding="utf-8") as f:
        IT1 = json.load(f)
    with open(os.path.join(SCRIPT_DIR, "MI1.json"), "r", encoding="utf-8") as f:
        MI1 = json.load(f)
    subjects = {item["code"]: item["name"] for item in IT1 + MI1}
    for subject in subjects.keys():
        code = exam_core.generate_exam_code(subject)
        easy = random.randint(5, 10)
        mid = random.randint(3, 6)
        hard = random.randint(1, 3)
        exam_core.generate_exam(subject, code, easy, mid, hard)
    console.print("[bold #34d399]Tạo đề thi thành công![/bold #34d399]")

def do_exam():
    subject = questionary.text(
        "Nhập mã môn thi:",
        style=CUSTOM_STYLE,
    ).ask()
    if not subject:
        return
    exam = exam_core.list_exams(subject)
    if not exam:
        console.print("[bold #f87171]Không tìm thấy đề thi![/bold #f87171]")
        return
    
    code = questionary.select(
        "Nhập mã đề thi:",
        choices=[e["examCode"] for e in random.sample(exam, min(len(exam), 5))],
        style=CUSTOM_STYLE,
    ).ask()
    if not code:
        return
    total = next(e["totalQuestions"] for e in exam if e["examCode"] == code)
    
    exam_core.select_exam(code)
    q_now = exam_core.find_question(0)
    if not q_now:
        return
    answers = {}
    picked_map = {}
    while True:
        console.clear()
        choices = [
            questionary.Choice(title=[("fg:#34d399 bold", f"{opt}")], value=opt)
            if "ABCD"[i] == picked_map.get(q_now['questionID']) else opt
            for i, opt in enumerate(q_now["options"])] + ["Tiếp theo", "Quay lại"]
        idx = exam_core.current_question_index() + 1
        choice = questionary.select(
            message=f"Câu {idx}/{total}: {q_now['content']}",
            choices=choices,
            pointer=">",
            instruction="Dùng phím mũi tên để chọn, Enter để chọn"
        ).ask()
        if choice == "Tiếp theo":
            nxt = exam_core.next_question()
            q_now = nxt if nxt else q_now
        elif choice == "Quay lại":
            prev = exam_core.prev_question()
            q_now = prev if prev else q_now
        elif choice in q_now['options']:
            picked = "ABCD"[q_now['options'].index(choice)]
            answers[q_now['questionID']] = (picked == q_now['correctAns'])
            picked_map[q_now['questionID']] = picked
            if idx < total:
                q_now = exam_core.next_question() or q_now
            else:
                if questionary.confirm("Xác nhận nộp bài?", style=CUSTOM_STYLE).ask():
                    console.print("[bold #34d399]Nộp bài thành công![/bold #34d399]")
                    score = round(sum(answers.values()) / len(answers) * 10, 1) if answers else 0
                    console.print(f"[bold #38bdf8]Điểm của bạn là: {score}[/bold #38bdf8]")
                    break
