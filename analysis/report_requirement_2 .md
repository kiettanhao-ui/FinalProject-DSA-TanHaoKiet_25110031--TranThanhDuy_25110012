# REQUIREMENT 2 – MỞ RỘNG KÍCH THƯỚC BÀN CỜ (SCALE)

## 1. Giới thiệu

Trong Requirement 1, nhóm đã đo số node của Bitmask Solver trên các bàn cờ từ N = 1 đến N = 14. Ở N = 14, chương trình tìm được 365.596 nghiệm sau khi duyệt 27.358.553 node. Khi tăng kích thước bàn cờ, câu hỏi đặt ra là cây tìm kiếm lớn thêm bao nhiêu và làm sao kiểm tra được số node mà chương trình báo về. [Báo cáo Requirement 1](report_requirement_1.md)

Nhóm mở rộng benchmark từ N = 16 đến N = 20 và đối chiếu số node với dữ liệu đã công bố.

## 2. Phân tích kích thước cây tìm kiếm (Search-tree Size)

### 2.1. Quy tắc đếm node

Nhóm đặt mỗi hàng một quân hậu, theo thứ tự từ trên xuống. Mỗi lần gọi hàm `solveBitmask()` tương ứng với một cách đặt hợp lệ ở những hàng đã xét. Bộ đếm `nodes` tăng ngay khi vào hàm, trước khi kiểm tra điều kiện dừng. Vì vậy, bàn cờ rỗng, trạng thái bị kẹt, trạng thái còn đi tiếp được và nghiệm hoàn chỉnh đều được tính.

Số nghiệm chỉ đếm các trạng thái đã đặt đủ N quân hậu. Chẳng hạn, khi N = 4, các độ sâu từ 0 đến 4 có lần lượt 1, 4, 6, 4 và 2 node. Vậy kết quả cần kiểm tra là **17 node và 2 nghiệm**. Cách đếm này cũng được dùng cho các bàn cờ lớn. [CSV kiểm tra trường hợp nhỏ](../results/benchmark_final.csv)

### 2.2. Giới hạn của cây tìm kiếm

Ở độ sâu k, mỗi cách đặt hậu sử dụng k cột khác nhau nên có tối đa N!/(N−k)! trạng thái. Cộng theo độ sâu từ 0 đến N cho giới hạn S(N) < e × N!, trong đó S(N) là số node thực tế. Kiểm tra đường chéo tiếp tục loại các cách đặt vi phạm. Để đối chiếu với cây tìm kiếm chuẩn, nhóm duyệt tất cả các cột hợp lệ ở hàng đầu tiên, kể cả hai nhánh đối xứng qua trục dọc.

## 3. Cơ chế cắt tỉa và triển khai Bitmask Solver (Pruning Mechanism)

Ba mặt nạ `colmask`, `ld` và `rd` ghi lại các cột đã có hậu và các vị trí bị tấn công theo hai hướng đường chéo ở hàng hiện tại. Trong mã benchmark, kiểu `ull` là `uint64_t`. Biểu thức sau tạo tập các cột còn đặt được hậu.

```cpp
ull all_ones = (1ULL << n) - 1;
ull available = ~(colmask | ld | rd) & all_ones;
```

Mỗi bit 1 trong `available` sinh đúng một lời gọi đệ quy. Khi `colmask == all_ones`, cả N cột đều đã được dùng nên chương trình tăng `solutions`. Khi `available` bằng 0 trước khi đặt đủ hậu, nhánh đó kết thúc. Tại N = 19, riêng số nghiệm đã vượt 4.294.967.295, mức tối đa của số nguyên không dấu 32 bit. Chương trình dùng `long long` cho số nghiệm và `unsigned long long` cho số node. [Mã nguồn large_benchmark.cpp](../src/large_benchmark.cpp)

Với N nằm trong một từ máy, việc tạo mặt nạ có chi phí O(1). Trên toàn bộ cây, số lượt lấy bit bằng số cạnh, tức S(N) − 1. Do đó thời gian tìm kiếm là Θ(S(N)), có giới hạn trên O(N!). Độ sâu đệ quy tối đa là N, nên bộ nhớ phụ cho ngăn xếp là O(N).

## 4. Thực nghiệm và đối chiếu số liệu (Benchmark and Published Counts)

### 4.1. Phương pháp Benchmark

Biến `test_sizes` chứa danh sách các kích thước bàn cờ cần thử nghiệm. Trong `large_benchmark.cpp`, nhóm đặt `vector<int> test_sizes = {19};` để chương trình chạy với N = 19. Để chạy lần lượt cả năm kích thước, có thể thay bằng {16, 17, 18, 19, 20}. Sau khi thay đổi, cần biên dịch lại chương trình trước khi chạy.

Tên tệp CSV được đặt riêng trong lệnh `ofstream`. Khi chạy riêng N = 20, nhóm cần đổi tên tệp đầu ra thành benchmark_large_20.csv để tránh ghi đè kết quả N = 19 và tương tự với các giá trị N khác.

### 4.2. Kết quả và số node đã công bố

**Bảng 1. Số nghiệm, số node và thời gian chạy của Bitmask Solver**

| N | Solutions | Nodes Bitmask | Nodes OEIS A319283 | Thời gian (giây) | CSV gốc |
|---:|---:|---:|---:|---:|---|
| 16 | 14.772.512 | 1.141.190.303 | 1.141.190.303 | 12,3894953 | [N = 16](../results/benchmark_large_16.csv) |
| 17 | 95.815.104 | 8.017.021.932 | 8.017.021.932 | 88,4119238 | [N = 17](../results/benchmark_large_17.csv) |
| 18 | 666.090.624 | 59.365.844.491 | 59.365.844.491 | 522,3300337 | [N = 18](../results/benchmark_large_18.csv) |
| 19 | 4.968.057.848 | 461.939.618.824 | 461.939.618.824 | 4.769,842107 | [N = 19](../results/benchmark_large_19.csv) |
| 20 | 39.029.188.884 | 3.769.977.745.909 | 3.769.977.745.909 | 51.604,21491 | [N = 20](../results/benchmark_large_20.csv) |

Nhóm dùng dãy A319283 để đối chiếu số node của cây quay lui và dãy A000170 để kiểm tra tổng số nghiệm. Tổng số nghiệm của cả năm bàn cờ khớp với OEIS A000170. Với N = 16–19, số node nhóm đo cũng khớp từng giá trị trong OEIS A319283. Số node ở cột Nodes Bitmask là kết quả đo của nhóm. [OEIS A319283 – số node](https://oeis.org/A319283) · [OEIS A000170 – số nghiệm](https://oeis.org/A000170)


### 4.3. Tốc độ tăng giữa hai kích thước liên tiếp

**Bảng 2. Tỷ số giữa hai lượt đo liên tiếp, tính từ Bảng 1**

| Bước tăng N | Tỷ số số node | Tỷ số thời gian |
|---|---:|---:|
| 16 → 17 | 7,03 lần | 7,14 lần |
| 17 → 18 | 7,40 lần | 5,91 lần |
| 18 → 19 | 7,78 lần | 9,13 lần |
| 19 → 20 | 8,16 lần | 10,82 lần |

![Tỷ số số node và thời gian khi tăng N từ 16 đến 20](requirement_2_node_growth.png)

**Hình 1.** Mỗi cặp cột so sánh một bàn cờ với bàn có kích thước nhỏ hơn một đơn vị.

## 5. Thảo luận kết quả

Hệ số tăng 3,64 ở Requirement 1 được khớp trên dữ liệu N = 1–14. Trong dải N = 16–20, tỷ số node giữa hai kích thước liên tiếp tăng từ 7,03 lên 8,16. Nếu dùng 3,64 để ngoại suy từ N = 19, nhóm sẽ đánh giá thấp số node của bàn 20 × 20.

Từ N = 19 lên N = 20, thời gian tăng từ khoảng 1 giờ 19 phút 30 giây lên 14 giờ 20 phút 04 giây. Hai lượt đo cho tỷ số thời gian là 10,82, lớn hơn tỷ số node là 8,16. Mỗi N chỉ có một thời gian được ghi lại và chưa đủ thông tin để xác nhận hai lượt chạy có cùng điều kiện. Vì vậy, nhóm dùng số node để so sánh kích thước cây và báo thời gian theo từng lượt đo.

## 6. Kết luận

Bitmask Solver đã chạy hết dải N = 16–20. Tại N = 20, chương trình ghi nhận **39.029.188.884 nghiệm**, **3.769.977.745.909 node** và **51.604,21491 giây**. Số nghiệm khớp với OEIS A000170. Phép đối chiếu số node với OEIS A319283 bao phủ bốn kích thước từ N = 16 đến N = 19.

## 7. Self-Explanation – Requirement 2

Ban đầu, nhóm em dễ nhầm giữa hai số rất lớn mà chương trình in ra. Với N = 19, có 4.968.057.848 cách đặt đủ 19 quân hậu, nhưng chương trình phải đi qua 461.939.618.824 trạng thái để tìm hết các cách đó. Một lần đặt được 10 quân rồi bị kẹt vẫn làm bộ đếm node tăng dù nhánh đó không cho nghiệm. Đây là lý do nhóm em đối chiếu cột node với A319283.

Khi lấy 3.769.977.745.909 chia cho 461.939.618.824, nhóm em thấy chỉ thêm một hàng và một cột mà solver phải duyệt nhiều node gấp 8,16 lần. Sau hơn 14 giờ, nhóm em kiểm tra được 39.029.188.884 nghiệm bằng dãy A000170.