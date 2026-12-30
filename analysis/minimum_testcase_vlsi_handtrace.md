# Hand-trace – Minimum Test Case cho Requirement 5

## 1. Mục đích

Tài liệu này trình bày quá trình thực hiện thủ công (hand-trace) cho test case nhỏ nhất của bài toán **Simplified VLSI Macro Placement** được xây dựng dựa trên N-Queens.

Mục đích:
- Minh họa cách thuật toán Backtracking đặt từng block.
- Giải thích cách kiểm tra ràng buộc và quay lui.
- Tính tổng HPWL cho các nghiệm hợp lệ.
- Đối chiếu kết quả thủ công với kết quả chương trình.

## 2. Dữ liệu đầu vào

Sử dụng test case `MINIMUM-VLSI-4`:

| Thuộc tính | Giá trị |
|---|---|
| Kích thước bàn cờ | 4 × 4 |
| Số block | 4 |
| Số obstacle | 0 |
| Số net | 4 |
| Danh sách net | (B0, B1), (B1, B2), (B2, B3), (B0, B3) |

Các block được đặt lần lượt theo từng hàng. Mỗi hàng có đúng một block.

### Các ràng buộc

Một cách đặt chỉ hợp lệ khi thỏa mãn:

1. Mỗi hàng có đúng một block.
2. Không có hai block nằm cùng một cột.
3. Không có hai block nằm trên cùng một đường chéo.
4. Block không được đặt vào vị trí obstacle. Test case này không có obstacle.

Mục tiêu là tìm cách đặt hợp lệ có tổng HPWL nhỏ nhất.

## 3. Quy ước biểu diễn

- Hàng được đánh số từ 0 đến 3.
- Cột được đánh số từ 0 đến 3.
- `B0` là block nằm trên hàng 0, `B1` nằm trên hàng 1, tương tự với các block còn lại.
- Một nghiệm được biểu diễn bằng mảng cột. Phần tử thứ `r` là cột đặt block ở hàng `r`.

Ví dụ:

`[1, 3, 0, 2]`

Có nghĩa là:
- B0 đặt tại (0, 1).
- B1 đặt tại (1, 3).
- B2 đặt tại (2, 0).
- B3 đặt tại (3, 2).

Hai block tại `(r1, c1)` và `(r2, c2)` nằm cùng đường chéo khi:

\[
|r_1-r_2|=|c_1-c_2|
\]

## 4. Quá trình Backtracking

Thuật toán xét từng hàng từ trên xuống dưới và thử các cột theo thứ tự tăng dần từ 0 đến 3.

Nếu vị trí vi phạm một trong các ràng buộc, thuật toán bỏ qua vị trí đó. Nếu đã đặt một block nhưng không thể hoàn thành các hàng tiếp theo, thuật toán quay lui để thử lựa chọn khác.

### Bước 1: Xét hàng 0

Thử đặt B0 tại các cột từ 0 đến 3.

Cả bốn vị trí đều hợp lệ vì chưa có block nào được đặt. Thuật toán lần lượt xét các nhánh:

- B0 = (0, 0)
- B0 = (0, 1)
- B0 = (0, 2)
- B0 = (0, 3)

### Bước 2: Xét nhánh B0 = (0, 0)

Ở hàng 1:

| Vị trí thử | Kết quả | Lý do |
|---|---|---|
| (1, 0) | Loại | Trùng cột với B0 |
| (1, 1) | Loại | Cùng đường chéo với B0 |
| (1, 2) | Hợp lệ | Không vi phạm ràng buộc |
| (1, 3) | Hợp lệ | Không vi phạm ràng buộc |

**Trường hợp B1 = (1, 2):**

Ở hàng 2:
- Cột 0: trùng cột với B0.
- Cột 1: cùng đường chéo với B1.
- Cột 2: trùng cột với B1.
- Cột 3: cùng đường chéo với B1.

Không còn vị trí hợp lệ. Thuật toán quay lui.

**Trường hợp B1 = (1, 3):**

Ở hàng 2:
- Cột 0: trùng cột với B0.
- Cột 1: hợp lệ.
- Cột 2: cùng đường chéo với B1.
- Cột 3: trùng cột với B1.

Đặt B2 tại (2, 1).

Ở hàng 3:
- Cột 0: trùng cột với B0.
- Cột 1: trùng cột với B2.
- Cột 2: cùng đường chéo với B2.
- Cột 3: trùng cột với B1.

Không còn vị trí hợp lệ. Thuật toán quay lui.

Như vậy, nhánh bắt đầu bằng B0 = (0, 0) không tạo ra nghiệm.

### Bước 3: Xét nhánh B0 = (0, 1)

Ở hàng 1:

| Vị trí thử | Kết quả | Lý do |
|---|---|---|
| (1, 0) | Loại | Cùng đường chéo với B0 |
| (1, 1) | Loại | Trùng cột với B0 |
| (1, 2) | Loại | Cùng đường chéo với B0 |
| (1, 3) | Hợp lệ | Không vi phạm ràng buộc |

Đặt B1 tại (1, 3).

Ở hàng 2:

| Vị trí thử | Kết quả | Lý do |
|---|---|---|
| (2, 0) | Hợp lệ | Không vi phạm ràng buộc |
| (2, 1) | Loại | Trùng cột với B0 |
| (2, 2) | Loại | Cùng đường chéo với B1 |
| (2, 3) | Loại | Trùng cột với B1 |

Đặt B2 tại (2, 0).

Ở hàng 3:

| Vị trí thử | Kết quả | Lý do |
|---|---|---|
| (3, 0) | Loại | Trùng cột với B2 |
| (3, 1) | Loại | Trùng cột với B0 |
| (3, 2) | Hợp lệ | Không vi phạm ràng buộc |
| (3, 3) | Loại | Trùng cột với B1 |

Đặt B3 tại (3, 2).

Tìm được nghiệm hợp lệ thứ nhất:

`[1, 3, 0, 2]`

### Bước 4: Xét nhánh B0 = (0, 2)

Ở hàng 1:

| Vị trí thử | Kết quả | Lý do |
|---|---|---|
| (1, 0) | Hợp lệ | Không vi phạm ràng buộc |
| (1, 1) | Loại | Cùng đường chéo với B0 |
| (1, 2) | Loại | Trùng cột với B0 |
| (1, 3) | Loại | Cùng đường chéo với B0 |

Đặt B1 tại (1, 0).

Ở hàng 2:
- Cột 0: trùng cột với B1.
- Cột 1: cùng đường chéo với B1.
- Cột 2: trùng cột với B0.
- Cột 3: hợp lệ.

Đặt B2 tại (2, 3).

Ở hàng 3:
- Cột 0: trùng cột với B1.
- Cột 1: hợp lệ.
- Cột 2: trùng cột với B0.
- Cột 3: trùng cột với B2.

Đặt B3 tại (3, 1).

Tìm được nghiệm hợp lệ thứ hai:

`[2, 0, 3, 1]`

### Bước 5: Xét nhánh B0 = (0, 3)

Ở hàng 1:
- Cột 0: hợp lệ.
- Cột 1: hợp lệ.
- Cột 2: cùng đường chéo với B0.
- Cột 3: trùng cột với B0.

**Trường hợp B1 = (1, 0):**

Ở hàng 2:
- Cột 0: trùng cột với B1.
- Cột 1: cùng đường chéo với B1.
- Cột 2: hợp lệ.
- Cột 3: trùng cột với B0.

Đặt B2 tại (2, 2). Các cột đã chọn là `[3, 0, 2]`.

Ở hàng 3, các cột 0, 2 và 3 đã lần lượt được B1, B2 và B0 sử dụng. Cột 1 còn trống nhưng ô (3, 1) nằm cùng đường chéo với B2 ở (2, 2). Đến hàng này mới hết vị trí hợp lệ, nên thuật toán quay lui.

**Trường hợp B1 = (1, 1):**

Ở hàng 2:
- Cột 0: cùng đường chéo với B1.
- Cột 1: trùng cột với B1.
- Cột 2: cùng đường chéo với B1.
- Cột 3: trùng cột với B0.

Không có vị trí hợp lệ.

Do đó, nhánh bắt đầu bằng B0 = (0, 3) không tạo ra nghiệm.

### Bước 6: Tổng hợp kết quả Backtracking

Sau khi xét hết các nhánh bắt đầu từ hàng 0, thuật toán tìm được đúng hai nghiệm:

| Nghiệm | Mảng cột |
|---|---|
| Nghiệm 1 | `[1, 3, 0, 2]` |
| Nghiệm 2 | `[2, 0, 3, 1]` |

Không còn cách đặt hợp lệ nào khác.

## 5. Tính toán HPWL

Công thức tính HPWL cho một net:

\[
HPWL(Net)=(r_{\max}-r_{\min})+(c_{\max}-c_{\min})
\]

Trong đó:
- \(r_{\max}, r_{\min}\): hàng lớn nhất và nhỏ nhất của các block thuộc net.
- \(c_{\max}, c_{\min}\): cột lớn nhất và nhỏ nhất của các block thuộc net.

Tổng HPWL là tổng HPWL của tất cả các net.

### Nghiệm 1: [1, 3, 0, 2]

Các vị trí:
- B0 = (0, 1)
- B1 = (1, 3)
- B2 = (2, 0)
- B3 = (3, 2)

| Net | HPWL |
|---|---:|
| (B0, B1) | (1 - 0) + (3 - 1) = 3 |
| (B1, B2) | (2 - 1) + (3 - 0) = 4 |
| (B2, B3) | (3 - 2) + (2 - 0) = 3 |
| (B0, B3) | (3 - 0) + (2 - 1) = 4 |
| **Tổng** | **14** |

### Nghiệm 2: [2, 0, 3, 1]

Các vị trí:
- B0 = (0, 2)
- B1 = (1, 0)
- B2 = (2, 3)
- B3 = (3, 1)

| Net | HPWL |
|---|---:|
| (B0, B1) | (1 - 0) + (2 - 0) = 3 |
| (B1, B2) | (2 - 1) + (3 - 0) = 4 |
| (B2, B3) | (3 - 2) + (3 - 1) = 3 |
| (B0, B3) | (3 - 0) + (2 - 1) = 4 |
| **Tổng** | **14** |

Cả hai nghiệm đều có tổng HPWL bằng 14. Vì vậy, HPWL nhỏ nhất của test case này là:

\[
\boxed{Best\ HPWL=14}
\]

## 6. Đối chiếu với kết quả chương trình

Kết quả chạy chương trình trong file CSV:

| Chỉ số | Kết quả |
|---|---:|
| Case | MINIMUM-VLSI-4 |
| N | 4 |
| Số nghiệm | 2 |
| Nodes Exhaustive | 17 |
| Nodes Branch and Bound | 17 |
| Best HPWL | 14 |
| Best columns | 1 3 0 2 |
| Brute check | PASS |

Kết quả chương trình khớp với kết quả hand-trace:
- Tìm được 2 nghiệm hợp lệ.
- Nghiệm có HPWL tốt nhất là 14.
- Nghiệm tốt nhất được chương trình ghi nhận là `[1, 3, 0, 2]`.
- Brute-force validation trả về `PASS`.

Lưu ý: Branch and Bound có thể cắt những nhánh không thể cải thiện nghiệm tốt nhất hiện tại. Vì vậy, không nên yêu cầu số nghiệm mà BnB đếm được phải bằng số nghiệm của Exhaustive Search. Trong test case này, việc đối chiếu giá trị Best HPWL là phù hợp.

## 7. Kết luận

Test case `MINIMUM-VLSI-4` xác nhận rằng chương trình có thể tìm kiếm các cách đặt block thỏa mãn ràng buộc N-Queens, đồng thời tính toán tổng HPWL cho từng cách đặt.

Kết quả hand-trace và kết quả thực nghiệm thống nhất:
- Có 2 nghiệm hợp lệ.
- Cả hai nghiệm đều có tổng HPWL bằng 14.
- Giá trị HPWL tốt nhất là 14.
- Kiểm chứng bằng brute force thành công.

Do đó, test case nhỏ này được sử dụng làm ví dụ minh họa và kiểm tra tính đúng đắn cơ bản cho Requirement 5.