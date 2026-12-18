# Đề 2: Bài toán Người bán hàng (TSP)

## 1. Thông tin nhóm và môi trường thực nghiệm
- **Trần Đức Thắng - 2551010210**: Khung chương trình, xử lý file, bộ test và giải thuật Vét cạn.
- **Nguyễn Thế Hoàng Anh - 2551010007**: Giải thuật Nhánh cận, script sinh test & vẽ đồ thị.
- **Võ Phạm Hoàng Huy - 2551010094**: Giải thuật Tham lam láng giềng gần nhất & tổng hợp thực nghiệm.
- **Ngôn ngữ và trình biên dịch:** C++11, trình biên dịch `g++`.
- **Cấu hình máy đo đạc:** CPU Intel Core i7-11800H (2.30GHz), RAM 16 GB (3200 MT/s), GPU NVIDIA T1200 (4 GB), Hệ điều hành Windows 11 (64-bit).

## 2. Cấu trúc thư mục dự án
- `main.cpp`: Tệp mã nguồn duy nhất chứa cấu trúc dữ liệu, hàm đọc/kiểm tra lỗi `input.txt`, 3 giải thuật TSP và các hàm xuất kết quả (`output.txt`, `tour.svg`).
- `input.txt`: Tệp dữ liệu đầu vào chính (chương trình đọc tự động, không nhập thủ công).
- `output.txt`: Tệp kết quả đầu ra do chương trình tự động xuất.
- `tour.svg`: Hình ảnh đồ thị minh họa hành trình tốt nhất (nằm ở thư mục gốc, cạnh `output.txt`).
- `tests/`: Thư mục chứa 15 bộ dữ liệu kiểm thử đúng và sai.
- `README.md`: Tài liệu mô tả định dạng tệp, giải thuật và hướng dẫn chạy chương trình.
- `.gitignore`: Tệp loại bỏ file thực thi (`.exe`, `.o`) khi đẩy lên GitHub.

## 3. Các giải thuật đã cài đặt
Chương trình cài đặt đầy đủ 3 giải thuật trong `main.cpp` (cố định đỉnh xuất phát là `0`):

| Giải thuật | Hàm trong `main.cpp` | Độ phức tạp | Ngưỡng bảo vệ | Ghi chú |
| :--- | :--- | :--- | :--- | :--- |
| Vét cạn (Brute Force) | `solveBruteForce` | `O(n!)` | Bỏ qua khi `n > 11` | Duyệt toàn bộ `(n - 1)!` hoán vị, cho lời giải tối ưu chính xác. |
| Nhánh cận (Branch and Bound) | `solveBranchAndBound` | Cắt tỉa không gian tìm kiếm | Bỏ qua khi `n > 18` | Ước lượng cận dưới theo cạnh đi ra nhỏ nhất `minOut[i]`, cho lời giải tối ưu chính xác. |
| Tham lam (Nearest Neighbor) | `solveGreedy` | `O(n^2)` | Không giới hạn | Chọn đỉnh chưa thăm gần nhất tại mỗi bước, cho lời giải gần đúng. |

## 4. Định dạng tệp đầu vào (`input.txt`) và kiểm tra lỗi
Chương trình đọc tự động 100% dữ liệu từ tệp `input.txt` theo định dạng ma trận khoảng cách:
- **Dòng 1:** Số nguyên `n` là số lượng thành phố (`n >= 2`).
- **`n` dòng tiếp theo:** Ma trận khoảng cách kích thước `n x n`, mỗi dòng gồm `n` số thực không âm cách nhau bởi dấu cách, trong đó phần tử hàng `i` cột `j` là khoảng cách từ thành phố `i` đến thành phố `j` (đường chéo chính bằng `0`).

Ví dụ tệp `input.txt` hợp lệ (`n = 4`):
```text
4
0 2 9 10
1 0 6 4
15 7 0 8
6 3 12 0
```

Các điều kiện kiểm tra dữ liệu trong `readInputFromFile()`:
- Không tìm thấy hoặc không mở được tệp `input.txt`.
- Tệp rỗng hoặc không đọc được giá trị `n`.
- `n` không phải số nguyên (bao gồm số thực như `3.5`, `4.0` hoặc chuỗi dính chữ như `4abc`), vượt giới hạn kiểu `int`, hoặc `n < 2`.
- Thiếu phần tử hoặc sai định dạng số trong ma trận khoảng cách.
- Chứa giá trị không hợp lệ (`NaN` / `Inf`).
- Có khoảng cách âm (`< 0`).
- Phần tử trên đường chéo chính khác `0`.
- Dư thừa dữ liệu ngoài kích thước ma trận `n x n` đã khai báo.

Khi phát hiện lỗi, chương trình in thông báo cụ thể ra Console, ghi `TRANG THAI: THAT BAI` vào `output.txt`, tự động xóa `tour.svg` cũ (nếu có) để tránh nhầm lẫn và trả về mã thoát `1`.

## 5. Hướng dẫn biên dịch và chạy chương trình
1. Copy nội dung một bộ dữ liệu từ thư mục `tests/` dán vào tệp `input.txt` và lưu lại.
2. Mở Terminal tại thư mục dự án và biên dịch bằng lệnh:
```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o tsp_app
```
3. Chạy chương trình:
- **Windows:** `tsp_app.exe` (hoặc `./tsp_app`)
- **Linux / macOS:** `./tsp_app`
4. Kết quả (hành trình, tổng độ dài, tỉ lệ sai lệch `%` xử lý an toàn cả khi chi phí tối ưu bằng `0`, thời gian thực thi `ms` và số phép toán cơ bản) sẽ hiển thị trên **màn hình Console**, ghi tự động vào **`output.txt`**, đồng thời xuất đồ thị hành trình tốt nhất ra **`tour.svg`** (đỉnh `0` màu xanh lá, các đỉnh khác màu xanh dương, hành trình tốt nhất màu đỏ; chỉ vẽ các cạnh nền mờ khi `n <= 25`).

## 6. Danh sách các bộ kiểm thử trong thư mục `tests/` (15 bộ test phủ kín biên và kiểm tra lỗi)

### A. Nhóm bộ test đúng (Hợp lệ)
1. `test_dung_bien_n2.txt`: Bộ test biên nhỏ nhất (`n = 2`), kiểm tra tính đúng đắn khi đồ thị chỉ có 2 thành phố.
2. `test_dung_4d.txt`: Bộ test đúng chuẩn (`n = 4`) với đáp án tối ưu biết trước (`21.00`, hành trình `0 -> 2 -> 3 -> 1 -> 0`).
3. `test_dung_so_thuc_doi_xung.txt`: Bộ test đúng (`n = 4`) với các giá trị khoảng cách là số thập phân đối xứng chính xác.
4. `test_dung_canh_bang_0.txt`: Bộ test đúng (`n = 4`) có chứa các cạnh ngoài đường chéo chính bằng `0` (kiểm tra cả việc tính sai lệch `%` khi chi phí bằng `0`).
5. `test_dung_6d.txt`: Bộ test đúng tiêu chuẩn gồm 6 thành phố để đo đạc thời gian chạy và số phép toán cơ bản.
6. `test_dung_nguong_n12.txt`: Bộ test đúng (`n = 12`) vượt ngưỡng Vét cạn (`n > 11`), kiểm tra cơ chế tự động bỏ qua thuật toán Vét cạn và chạy Nhánh cận + Tham lam.
7. `test_dung_nguong_n19.txt`: Bộ test đúng (`n = 19`) vượt ngưỡng Nhánh cận (`n > 18`), kiểm tra cơ chế tự động bỏ qua Vét cạn và Nhánh cận, chỉ chạy giải thuật Tham lam.

### B. Nhóm bộ test sai (Kiểm tra bắt lỗi dữ liệu đầu vào)
8. `test_sai_file_rong.txt`: Kiểm tra lỗi file hoàn toàn trống (không có dữ liệu).
9. `test_sai_n_nho_hon_2.txt`: Kiểm tra lỗi khi số lượng thành phố `n = 1` (`< 2`).
10. `test_sai_n_khong_phai_so.txt`: Kiểm tra lỗi khi giá trị `n` ở dòng đầu không phải là số nguyên (ví dụ: `abc`).
11. `test_sai_thieu_du_lieu.txt`: Kiểm tra lỗi khai báo `n = 4` nhưng ma trận thiếu phần tử ở cuối file.
12. `test_sai_du_du_lieu.txt`: Kiểm tra lỗi khai báo `n = 3` nhưng có dữ liệu thừa vượt quá kích thước ma trận `3x3`.
13. `test_sai_ky_tu.txt`: Kiểm tra lỗi chứa ký tự chữ cái (`abc`) thay vì giá trị số thực trong ma trận khoảng cách.
14. `test_sai_trong_so_am.txt`: Kiểm tra lỗi chứa trọng số / khoảng cách âm (`< 0`).
15. `test_sai_duong_cheo_khac_0.txt`: Kiểm tra lỗi phần tử đường chéo chính khác `0` (khoảng cách từ thành phố đến chính nó phải bằng `0`).

*(Trường hợp kiểm thử bổ sung thứ 16: tạm đổi tên hoặc xóa `input.txt` rồi chạy `./tsp_app` để kiểm tra thông báo `LOI FILE: Khong tim thay hoac khong mo duoc file 'input.txt'.`)*