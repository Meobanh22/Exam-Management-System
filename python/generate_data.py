import json
import random
import os
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))


LAST_NAMES = [
    ("Nguyễn", 0.38), ("Trần", 0.11), ("Lê", 0.095), ("Phạm", 0.07),
    ("Hoàng", 0.05), ("Huỳnh", 0.03), ("Phan", 0.045), ("Vũ", 0.039),
    ("Võ", 0.03), ("Đặng", 0.021), ("Bùi", 0.02), ("Đỗ", 0.014),
    ("Hồ", 0.013), ("Ngô", 0.013), ("Dương", 0.01), ("Lý", 0.005),
    ("Đinh", 0.008), ("Đoàn", 0.007), ("Lâm", 0.006), ("Trịnh", 0.006),
    ("Mai", 0.005), ("Đào", 0.005), ("Cao", 0.004), ("Tạ", 0.003)
]

MID_NAMES_MALE = [
    "Văn", "Hữu", "Đức", "Minh", "Quốc", "Gia", "Hoàng", "Tuấn", "Anh",
    "Công", "Thành", "Xuân", "Quang", "Thanh", "Đình", "Thế", "Duy",
    "Mạnh", "Trung", "Bảo", "Ngọc", "Tiến", "Trọng", "Đăng", "Nhật",
    "Phúc", "Khánh", "Hải", "Thái", "Việt", "Chí", "Tấn", "Bá"
]

MID_NAMES_FEMALE = [
    "Thị", "Ngọc", "Thu", "Thanh", "Minh", "Phương", "Thùy", "Anh",
    "Bảo", "Khánh", "Hoàng", "Mỹ", "Kim", "Hồng", "Lan", "Mai", "Hải",
    "Yến", "Tuyết", "Ánh", "Thảo", "Diệu", "Cẩm", "Kiều", "Tường",
    "Bích", "Quỳnh", "Gia", "Nhật", "Như", "Hà", "Vân", "Xuân"
]

FIRST_NAMES_MALE = [
    "Anh", "Minh", "Huy", "Dũng", "Hoàng", "Tuấn", "Đức", "Mạnh", "Nam", "Long",
    "Hùng", "Kiên", "Cường", "Hiếu", "Đạt", "Quân", "Duy", "Thành", "Phong",
    "Trung", "Khánh", "Sơn", "Tùng", "Việt", "Bảo", "Phúc", "Khang", "Khoa",
    "Hải", "Thắng", "Lâm", "Bình", "Tài", "Toàn", "Thịnh", "Hưng", "Vinh",
    "Nghĩa", "Trí", "Lộc", "Nhân", "An", "Bách", "Khôi", "Tân", "Triết", "Lâm"
]

FIRST_NAMES_FEMALE = [
    "Anh", "Linh", "Trang", "Thảo", "Phương", "Nhi", "Ngọc", "Ngân", "Hương",
    "Huyền", "Hà", "My", "Mai", "Lan", "Vy", "Trinh", "Yến", "Nhung", "Quỳnh",
    "Thư", "Trâm", "Tiên", "Duyên", "Giang", "Hạnh", "Hoa", "Vân", "Châu",
    "Ánh", "Chi", "Dung", "Đào", "Hiền", "Ly", "Oanh", "Phượng", "Tâm",
    "Thanh", "Thúy", "Thủy", "Trà", "Tú", "Uyên", "Nga", "Diệp"
]


def generate_name():
    surnames, weight = zip(*LAST_NAMES)
    last_name = random.choices(surnames, weights=weight, k=1)[0]

    gender = random.choices(["M","F"], [0.7, 0.3])[0]
    mid = MID_NAMES_MALE if gender == "M" else MID_NAMES_FEMALE
    first = FIRST_NAMES_MALE if gender == "M" else FIRST_NAMES_FEMALE

    first_name = random.choice(first)
    if random.random() < 0.75:
        mid_name = random.choice(mid)
    else:
        m1 = random.choice(mid)
        m2 = random.choice(mid)
        mid_name = f"{m1} {m2}"
    return (f"{last_name} {mid_name} {first_name}", gender)

def generate_studentId(year):
    return year+f"{random.randint(10000,20000)}" if year == "2026" or year == "2025" else year+f"{random.randint(1000,9999)}"

with open(os.path.join(SCRIPT_DIR, "MI1.json"), "r", encoding="utf-8") as f:
    data_fami = json.load(f)
with open(os.path.join(SCRIPT_DIR, "IT1.json"), "r", encoding="utf-8") as f:
    data_soict = json.load(f)

def generate_subjects(num_subjects, major, year):
    data = data_fami if major == "MI1" else data_soict
    years = [1, 2, 3, 4]
    rates = {1: [1, 0, 0, 0], 
             2: [0.1, 0.8, 0.1, 0], 
             3: [0.05, 0.2, 0.7, 0.05], 
             4: [0, 0.05, 0.25, 0.7],
             5: [0, 0.05, 0.15, 0.8]}
    studied = set()
    subjects = []
    for _ in range(num_subjects):
        while True:
            sub_year = random.choices(years, rates[year])[0]
            data_year = [s for s in data if s["year"] == sub_year]
            subject = random.choice(data_year)
            if subject["code"] not in studied:
                studied.add(subject["code"])
                subjects.append(subject)
                break
    return subjects

SUBJECT_COUNT_RATES = {
    1: [0, 0, 0, 0.15, 0.50, 0.25, 0.10],
    2: [0, 0, 0, 0.15, 0.50, 0.25, 0.10],
    3: [0, 0, 0, 0.05, 0.25, 0.60, 0.10],
    4: [0.05, 0.15, 0.25, 0.25, 0.15, 0.10, 0.05],
    5: [0.25, 0.25, 0.25, 0.15, 0.05, 0.05, 0],
}

def generate_score():
    score = random.gauss(6.5, 2)
    score = max(0, min(10, score))
    return round(score, 1)

used_id = set()
def generate_student():
    year = random.choices(range(2003, 2009), [0.05, 0.05, 0.25, 0.25, 0.20, 0.20])[0]
    month = random.randint(1, 12)
    day = random.randint(1, 28) if month == 2 else random.randint(1, 30) if month in [4, 6, 9, 11] else random.randint(1, 31)
    dob = f"{day:02d}/{month:02d}/{year}"

    while True:
        studentId = generate_studentId(str(year+18))
        if studentId not in used_id:
            break
    used_id.add(studentId)
    name, gender = generate_name()
    gender = "Female" if gender == "F" else "Male"
    major = random.choices(["MI1", "IT1"], [0.20, 0.80])[0]
    study_year = min(5, 2009 - year)
    num_subjects = random.choices(range(1, 8), SUBJECT_COUNT_RATES[study_year])[0]
    subjectIDs = generate_subjects(num_subjects, major, study_year)
    subjectIDs = [s["code"] for s in subjectIDs]
    subject = [{s: generate_score()} for s in subjectIDs]
    return {
        "studentId": studentId,
        "name": name,
        "gender": gender,
        "dob": dob,
        "major": major,
        "subjectIDs": subject
    }

def generate_room():
    n = random.randint(30,40)
    rooms = []
    for i in range(n):
        room_name = f"P{i+1:02d}"
        rows = random.randint(5,10)
        cols = random.randint(6,8)
        rooms.append({"roomId": room_name, "rows": rows, "cols": cols})
    return rooms

def generate_problems(subject_id, easy=25, mid=20, hard=10, start_id=1):
    exam_bank = []
    qid = start_id
    for diff, count in [(1, easy), (2, mid), (3, hard)]:
        for i in range(count):
            exam_bank.append({
                "questionID": qid,
                "subjectID": subject_id,
                "difficulty": diff,
                "content": f"[{subject_id}]{diff} #{i + 1}?",
                "options": [f"{c}.{random.randint(100, 999)}" for c in "ABCD"],
                "correctAns": random.choice("ABCD"),
            })
            qid += 1
    return exam_bank

def generate_exam_bank(easy=25, mid=20, hard=10):
    bank, qid = [], 1
    for sub in data_fami + data_soict:
        qs = generate_problems(sub["code"], easy, mid, hard, start_id=qid)
        bank.extend(qs)
        qid += len(qs)
    return bank


if __name__ == "__main__":
    with open(os.path.join(SCRIPT_DIR, "room.json"), "w", encoding="utf-8") as f:
        json.dump(generate_room(), f, ensure_ascii=False, indent=4)
    with open(os.path.join(SCRIPT_DIR, "student.json"), "w", encoding="utf-8") as f:
        json.dump([generate_student() for _ in range(random.randint(8000, 9000))], f, ensure_ascii=False, indent=4)
    used_id.clear()
    with open(os.path.join(SCRIPT_DIR, "exam_bank.json"), "w", encoding="utf-8") as f:
        json.dump(generate_exam_bank(100,100,100), f, ensure_ascii=False, indent=4)