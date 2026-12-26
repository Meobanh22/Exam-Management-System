# HỆ THỐNG TỔ CHỨC, QUẢN LÝ KỲ THI

Hệ thống quản lý kỳ thi quy mô ~8.000–9.000 sinh viên (`IT1` & `MI1`), 108 môn học và 30–40 phòng thi. Phần cấu trúc dữ liệu và thuật toán lõi được tự cài đặt bằng **C++** (đóng gói qua **`pybind11`** thành module `exam_core`), kết hợp giao diện **Python Rich + Questionary TUI**.

## 1. Phân chia công việc chi tiết

- **Mạnh:**
  - Data Structure: `Graph` (Đồ thị)
  - Algorithm & Integration: Lập lịch thi (mô hình hóa xung đột và thuật toán tô màu đồ thị Welsh-Powell kết hợp phân bổ phòng thi), tích hợp hệ thống (`bindings.cpp` / `pybind11`, `build.sh`), Python scripts (sinh dữ liệu, đo hiệu năng & toàn bộ giao diện Rich TUI)

- **Lộc:**
  - Data Structure: `Dynamic Array` (Mảng động), `Hash Table` (Bảng băm)
  - Algorithm: Quản lý thí sinh (thêm, sửa, xóa, tìm kiếm thí sinh theo MSSV), phân chia chỗ ngồi theo đúng phòng đã xếp lịch

- **Khoa:**
  - Data Structure: `Tree` (Cây), `Doubly Linked List` (DSLK đôi)
  - Algorithm: Ngân hàng câu hỏi (lưu trữ, phân loại theo môn & độ khó), tổ chức đề thi (sinh mã đề, trộn đề Fisher-Yates và điều hướng câu hỏi trước/sau)

- **Lâm:**
  - Data Structure: `Min/Max Heap`, `Queue` (Hàng đợi FIFO)
  - Algorithm: Xếp hạng (sắp xếp bảng điểm, trích xuất Top-K), tra cứu điểm, hàng đợi phúc khảo (tiếp nhận và xử lý đơn phúc khảo)

## 2. Cấu trúc thư mục dự án
```text
├── include/
│   ├── ds.h
│   └── module.h
├── ds/
│   ├── graph.h
│   ├── vector.h
│   ├── hashtable.h
│   ├── tree.h
│   ├── linked_list.h
│   ├── heap.h
│   └── queue.h
├── modules/
│   ├── scheduler.cpp
│   ├── student_mgr.cpp
│   ├── exam_bank.cpp
│   └── ranking.cpp
├── python/
│   ├── main.py
│   ├── core.py
│   ├── scheduler.py
│   ├── student_mgr.py
│   ├── ranking.py
│   ├── exam_bank.py
│   ├── generate_data.py
│   ├── time_measure.py
│   ├── IT1.json
│   ├── MI1.json
│   └── requirements.txt
├── bindings.cpp
├── build.sh
├── bench_schedule.png
├── bench_find_student.png
├── bench_topk.png
├── bench_exam.png
├── .gitignore
└── README.md
```

## 3. Hướng dẫn cài đặt & chạy

Yêu cầu: Linux (hoặc WSL), `g++` hỗ trợ C++17, Python 3 và `python3-dev`.

```bash
# 1. Tạo môi trường ảo và cài thư viện Python
python3 -m venv .venv
.venv/bin/pip install -r python/requirements.txt

# 2. Biên dịch module C++ (exam_core) và chạy giao diện TUI
./build.sh run
```

Nếu chỉ muốn biên dịch lại C++ sau khi sửa mã nguồn:
```bash
./build.sh
```

Để chạy lại bộ đo hiệu năng và xuất lại các đồ thị:
```bash
.venv/bin/pip install matplotlib
.venv/bin/python python/time_measure.py
```

## 4. Đồ thị đánh giá hiệu năng

| Lập lịch thi — `O(V²)` | Tra cứu sinh viên — `O(1)` |
| :---: | :---: |
| ![Đồ thị thời gian lập lịch thi](bench_schedule.png) | ![Đồ thị thời gian tra cứu SV trung bình](bench_find_student.png) |

| Top-10 sinh viên — `O(N log K)` | Sinh & trộn đề thi — `O(Q)` |
| :---: | :---: |
| ![Đồ thị thời gian tìm Top-10 SV](bench_topk.png) | ![Đồ thị thời gian sinh & trộn đề thi](bench_exam.png) |
