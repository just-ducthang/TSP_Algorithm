# Bài toán Người bán hàng (Traveling Salesman Problem - TSP)

Đồ án môn học cài đặt và đánh giá thực nghiệm 3 giải thuật giải bài toán Người bán hàng (TSP) bằng **C++11** thuần (chấp nhận cả ma trận đối xứng lẫn bất đối xứng), kèm bộ kiểm thử tự động, script đo đạc xuất CSV thô và script vẽ đồ thị độ phức tạp bằng Python.

## 1. Thành viên nhóm
| Thành viên | MSSV | Phân công |
| :--- | :---: | :--- |
| Trần Đức Thắng | 2551010210 | Khung chương trình `main.cpp`, xử lý file, bộ test kiểm chứng và giải thuật Vét cạn |
| Nguyễn Thế Hoàng Anh | 2551010007 | Giải thuật Nhánh cận, script sinh test `gen_tests.cpp` và vẽ đồ thị `plot_charts.py` |
| Võ Phạm Hoàng Huy | 2551010094 | Giải thuật Tham lam, script benchmark `bench.cpp` và tổng hợp thực nghiệm |

## 2. Cấu trúc thư mục
```text
TSP_Project/
├── main.cpp              # Chương trình chính (đọc input.txt -> xuất output.txt & tour.svg)
├── gen_tests.cpp         # Sinh 80 bộ test thực nghiệm cố định SEED = 42
├── bench.cpp             # Tái sử dụng main.cpp, chạy 5 lần/file, kiểm chứng đúng & xuất CSV
├── plot_charts.py        # Đọc data/results_raw.csv -> xuất 5 cặp đồ thị PNG/PDF
├── input.txt             # Dữ liệu đầu vào mặc định (mẫu n = 4)
├── output.txt            # Kết quả thực thi mặc định
├── tour.svg              # Minh họa chu trình TSP tốt nhất cho input.txt
├── tests/
│   ├── validation/       # 15 file kiểm thử hợp lệ/biên và bắt lỗi đầu vào
│   └── bench/            # 80 file thực nghiệm (16 mức kích thước × 5 bộ/mức)
├── data/
│   ├── results_raw.csv      # 1.200 dòng số liệu thô của mọi lần chạy
│   └── results_summary.csv  # 108 nhóm thống kê trung bình & độ lệch chuẩn
├── charts/               # Đồ thị PNG & PDF (bf, bnb, greedy, compare_all, greedy_gap)
├── .gitignore
└── README.md
```

## 3. Các giải thuật cài đặt (`main.cpp`)
| Giải thuật | Hàm | Độ phức tạp | Ngưỡng bảo vệ |
| :--- | :--- | :---: | :--- |
| Vét cạn (Brute Force) | `solveBruteForce` | $O(n!)$ | Bỏ qua khi $n > 11$ |
| Nhánh cận (Branch and Bound) | `solveBranchAndBound` | Xấu nhất $O(n!)$, tốt nhất $\Theta(n^2)$ | Bỏ qua khi $n > 18$ |
| Tham lam (Nearest Neighbor) | `solveGreedy` | $O(n^2)$ | Không giới hạn |

## 4. Định dạng tệp dữ liệu (`input.txt` và `tests/*.txt`)
* **Dòng 1:** Số nguyên $n \ge 2$ biểu diễn số lượng thành phố.
* **$n$ dòng tiếp theo:** Ma trận khoảng cách $n \times n$ gồm các số thực không âm phân tách bởi khoảng trắng, đường chéo chính bằng `0`.

Ví dụ (`input.txt` mẫu, `n = 4`):
```text
4
0 2 9 10
1 0 6 4
15 7 0 8
6 3 12 0
```

## 5. Môi trường thực nghiệm
* **Trình biên dịch:** `g++ (Rev13, Built by MSYS2 project) 15.2.0` (`-std=c++11 -O2 -Wall -Wextra` cho benchmark; `-std=c++11 -Wall -Wextra` cho kiểm thử).
* **Vẽ đồ thị:** `Python 3.12.9` (`matplotlib 3.11.2`, `numpy 2.5.5`).
* **Phần cứng / OS:** CPU Intel Core i7-11800H (2.30GHz), RAM 16 GB (3200 MT/s), Windows 11 (64-bit).

## 6. Hướng dẫn biên dịch & tái tạo toàn bộ kết quả

### Chạy chương trình chính (đọc `input.txt`, xuất `output.txt` & `tour.svg`)
```powershell
g++ -std=c++11 -Wall -Wextra main.cpp -o tsp_app.exe
.\tsp_app.exe
```

### Tái tạo bộ test (80 file, `SEED = 42`), chạy benchmark và xuất đồ thị
```powershell
# 1. Sinh 80 file test (16 muc: n = 4..11, 12..18, 25..200; moi muc 3 random + 1 best + 1 worst)
g++ -std=c++11 -O2 -Wall -Wextra gen_tests.cpp -o gen_tests.exe
.\gen_tests.exe

# 2. Kiem chung dung voi main.cpp & chay thuc nghiem (80 file x 5 lan, timeout BnB 5s -> 1.200 dong CSV tho)
g++ -std=c++11 -O2 -Wall -Wextra bench.cpp -o bench.exe
.\bench.exe

# 3. Ve tron bo do thi PNG/PDF tu file so lieu tho
pip install matplotlib numpy
python plot_charts.py
```

### Quy ước tên tệp trong `tests/bench/`
`n{NNN}_{type}_{KK}.txt` — ví dụ `n008_random_01.txt`, `n012_best_01.txt`, `n018_worst_01.txt`.

## Bài tập thực hành mở rộng (Bitmask DP & BFS)

Thư mục `leetcode/` lưu 3 bài tập thực hành có liên hệ trực tiếp đến kỹ thuật nén trạng thái `(u, mask)` và bài toán đường đi Hamilton (mở rộng từ Held–Karp / TSP):

| Bài toán | Nền tảng | Tệp mã nguồn | Phương pháp | Độ phức tạp | Cách chạy |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 847. Shortest Path Visiting All Nodes | LeetCode (Hard) | `leetcode/leetcode847.cpp` | BFS đa nguồn + Bitmask | Thời gian: $O(\lvert E \rvert \cdot 2^n)$, xấu nhất $O(n^2 \cdot 2^n)$; Bộ nhớ: $O(n \cdot 2^n)$ | Nộp trực tiếp (hoặc biên dịch với `-DLOCAL` để chạy test mẫu) |
| 943. Find the Shortest Superstring | LeetCode (Hard) | `leetcode/leetcode943.cpp` | Tiền xử lý độ chồng lấp + Bitmask DP + truy vết | DP: $O(n^2 \cdot 2^n)$; Bộ nhớ: $O(n \cdot 2^n)$ | Nộp trực tiếp (hoặc biên dịch với `-DLOCAL` để chạy test mẫu) |
| Hamiltonian Flights | CSES | `leetcode/cses_hamiltonian.cpp` | Bitmask DP đếm đường đi có cắt tỉa (mod $10^9 + 7$) | Thời gian: $O(n^2 \cdot 2^{n-2})$; Bộ nhớ: khoảng 38 MB | Biên dịch & chạy độc lập bằng `g++` |

### Lệnh biên dịch & kiểm thử nhanh

```powershell
# Kiểm thử 2 bài LeetCode (bật cờ -DLOCAL)
g++ -std=c++11 -O2 -Wall -Wextra -DLOCAL leetcode/leetcode847.cpp -o leetcode847.exe
.\leetcode847.exe

g++ -std=c++11 -O2 -Wall -Wextra -DLOCAL leetcode/leetcode943.cpp -o leetcode943.exe
.\leetcode943.exe

# Biên dịch & chạy bài CSES độc lập
g++ -std=c++11 -O2 -Wall -Wextra leetcode/cses_hamiltonian.cpp -o cses_hamiltonian.exe
.\cses_hamiltonian.exe
```