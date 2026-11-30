# Đề 2: Bài toán Người bán hàng (TSP)

## 1. Thông tin nhóm và môi trường thực nghiệm
* **Trần Đức Thắng - 2551010210**- Khung chương trình, xử lý file, bộ test và giải thuật vét cạn.
* **Nguyễn Thế Hoàng Anh - 2551010007** - Giải thuật Nhánh cận, script sinh test & vẽ đồ thị
* **Võ Phạm Hoàng Huy - 2551010094** - Giải thuật Tham lam láng giềng gần nhất & tổng hợp thực nghiệm
* **Ngôn ngữ và trình biên dịch:** C++, trình biên dịch `g++`
* **Cấu hình máy đo đạc:** CPU Intel Core i7-11800H (2.30GHz), RAM 16 GB (3200 MT/s), GPU NVIDIA T1200 (4 GB), Hệ điều hành Windows 11 (64-bit)

## 2. Định dạng tệp đầu vào (`input.txt`) và cách đọc
Chương trình đọc tự động 100% dữ liệu từ tệp `input.txt` theo định dạng ma trận khoảng cách:
* **Dòng 1:** Số nguyên `n` là số lượng thành phố (`n >= 2`).
* **`n` dòng tiếp theo:** Ma trận khoảng cách kích thước `n x n`, mỗi dòng gồm `n` số thực không âm cách nhau bởi dấu cách, trong đó phần tử hàng `i` cột `j` là khoảng cách từ thành phố `i` đến thành phố `j` (đường chéo chính bằng `0`).

Ví dụ tệp `input.txt` hợp  lệ (`n=4`):
```test
4
0 2 9 10
1 0 6 4
15 7 0 8
6 3 12 0