# REQUIREMENT 3 – BÀN CỜ CÓ Ô CẤM (N-QUEENS WITH OBSTACLES)

## 1. Giới thiệu

Trong bài toán N-Queens ở Requirement 1, mọi ô trên bàn cờ đều có thể dùng để đặt hậu nếu thỏa điều kiện cột và đường chéo. Ở Requirement 3, nhóm xét thêm các ô cấm. Một cách đặt hậu vốn hợp lệ trên bàn thường có thể bị loại chỉ vì một quân hậu nằm vào một trong các ô này. [Báo cáo Requirement 1](../analysis/report_requirement_1.md)

Mục tiêu là điều chỉnh Bitmask Solver để xử lý ô cấm, sau đó so sánh số nghiệm, số node và thời gian giữa hai bàn cờ cùng kích thước. Nhóm thử nghiệm với N = 8, 10, 12 và 14.

## 2. Mô tả biến thể (Problem Definition)

### 2.1. Điều kiện đặt quân hậu

Trên bàn N × N, mỗi hàng có đúng một hậu, mỗi cột có tối đa một hậu và các hậu không được nằm trên cùng đường chéo. Biến thể bổ sung một điều kiện là quân hậu chỉ được đặt trên ô được phép. Ô cấm vẫn cho đường tấn công đi xuyên qua, nên hai hậu cùng đường chéo vẫn tấn công nhau dù có ô cấm nằm giữa.

### 2.2. Quy tắc tạo ô cấm

Đánh số hàng và cột từ 0 đến N − 1. Ở mỗi hàng `r`, nhóm cấm đúng một ô, có cột bằng `(2*r + 1) % N`. Quy tắc cố định này giúp người chạy lại tạo đúng cùng bàn cờ. Với N = 4, các cột cấm theo thứ tự bốn hàng là `[1, 3, 1, 3]`.

## 3. Cơ chế cắt tỉa của solver có ô cấm (Pruning Mechanism)

### 3.1. Biểu diễn ô được phép theo hàng

Nhóm thêm mảng `allowed`, mỗi phần tử là một mặt nạ N bit cho một hàng. Trên bàn thường, tất cả N bit đều bằng 1. Trên bàn có ô cấm, chương trình xóa bit ở cột bị cấm của hàng đó.

```cpp
int blockedCol = (2 * row + 1) % n;
allowed[row] &= ~(1ULL << blockedCol);
```

### 3.2. Xác định các vị trí hợp lệ

Ba mặt nạ `colmask`, `ld` và `rd` vẫn ghi nhận các cột đã dùng và các vị trí bị tấn công theo hai đường chéo. Trước khi đệ quy, chương trình lọc các ô còn lại bằng mặt nạ của hàng hiện tại.

```cpp
uint64_t available = ~(colmask | ld | rd) & all_ones;
available &= allowed[row];
```

Nếu một ô bị cấm thì mọi cách đặt tiếp theo từ ô đó đều vi phạm điều kiện. Bỏ bit tương ứng sẽ loại được cả nhánh. Ngược lại, với một nghiệm hợp lệ của biến thể, cột được chọn ở mỗi hàng vượt qua cả hai phép kiểm tra. Vòng lặp duyệt hết các bit còn lại nên nghiệm đó vẫn được tìm thấy.

Gọi S₀(N) và S₁(N) là số node của bàn thường và bàn có ô cấm. Giữ cùng thứ tự đặt theo hàng và cách đếm node thì cây thứ hai là một cây con của cây thứ nhất, nên S₁(N) ≤ S₀(N). Với mặt nạ nằm trong một từ máy, phần tìm kiếm có chi phí Θ(S₁(N)). Tạo các mặt nạ hàng tốn O(N), nên tổng thời gian có giới hạn trên O(N!) như ở Requirement 1. Mảng mặt nạ và ngăn xếp đệ quy dùng O(N) bộ nhớ phụ.

### 3.3. Kiểm tra bằng tay trên bàn 4 × 4

Hai nghiệm của bàn thường, viết theo cột của quân hậu ở từng hàng, là `[1, 3, 0, 2]` và `[2, 0, 3, 1]`. Nghiệm đầu dùng ô cấm (0, 1) ngay ở hàng đầu tiên. Nghiệm thứ hai tránh được cả bốn ô cấm và là nghiệm duy nhất còn lại.

**Bàn cờ của nghiệm còn lại.** Q là quân hậu, × là ô cấm và · là ô trống.

| Hàng / Cột | 0 | 1 | 2 | 3 |
|---:|:---:|:---:|:---:|:---:|
| 0 | · | × | Q | · |
| 1 | Q | · | · | × |
| 2 | · | × | · | Q |
| 3 | · | Q | · | × |

Đếm lần lượt từ gốc đến độ sâu 4, bàn thường có 1, 4, 6, 4, 2 node, tổng cộng 17. Bàn có ô cấm có 1, 3, 4, 2, 1 node, tổng cộng 11. Trường hợp biên N = 1 cũng có thể kiểm tra trực tiếp. Bàn thường có một nghiệm và hai node. Khi ô duy nhất bị cấm, solver dừng ngay ở gốc, thu được 0 nghiệm và 1 node.

## 4. Thực nghiệm và so sánh (Experimental Comparison)

### 4.1. Phương pháp Benchmark

Với mỗi N, chương trình chạy cùng một solver lần lượt trên bàn thường (`Normal`) và bàn có ô cấm (`Obstacles`). Mỗi lời gọi đệ quy tính là một node, kể cả gốc, trạng thái bị kẹt và nghiệm hoàn chỉnh.

[Mã benchmark ô cấm](../src/obstacle_benchmark.cpp)

### 4.2. Kết quả Benchmark

**Bảng 1. Kết quả chạy bàn thường và bàn có ô cấm**

| N | BoardType | Solutions | Nodes | Time (giây) |
|---:|---|---:|---:|---:|
| 8 | Normal | 92 | 2.057 | 0,0000300 |
| 8 | Obstacles | 44 | 1.106 | 0,0000151 |
| 10 | Normal | 724 | 35.539 | 0,0005609 |
| 10 | Obstacles | 299 | 18.153 | 0,0002609 |
| 12 | Normal | 14.200 | 856.189 | 0,0144005 |
| 12 | Obstacles | 5.239 | 408.964 | 0,0050251 |
| 14 | Normal | 365.596 | 27.358.553 | 0,359559 |
| 14 | Obstacles | 142.622 | 13.187.332 | 0,171986 |

Số nghiệm và số node của cả tám dòng đã được đối chiếu bằng một chương trình kiểm tra độc lập dùng mảng đánh dấu cột và đường chéo. Các cặp số nghiệm và node của bàn thường cũng khớp với kết quả tuần 1 ở cùng N. [CSV tuần 1](../results/benchmark_final.csv)

[Download requirement3_results.csv](../results/requirement3_results.csv)

### 4.3. Mức giảm so với bàn thường

Với mỗi đại lượng X, nhóm tính mức giảm bằng (X thường − X có ô cấm) / X thường × 100%. Mẫu số luôn lấy từ bàn thường ở cùng kích thước N.

**Bảng 2. Phần trăm giảm khi thêm một ô cấm trên mỗi hàng**

| N | Giảm số nghiệm | Giảm số node | Giảm thời gian trong lượt đo |
|---:|---:|---:|---:|
| 8 | 52,17% | 46,23% | 49,67% |
| 10 | 58,70% | 48,92% | 53,49% |
| 12 | 63,11% | 52,23% | 65,10% |
| 14 | 60,99% | 51,80% | 52,17% |

![Số node trên bàn thường và bàn có ô cấm](requirement_3_nodes.png)

## 5. Thảo luận kết quả

Ở N = 14, quy tắc ô cấm loại 222.974 trong tổng số 365.596 nghiệm của bàn thường. Số nghiệm giảm 60,99%, còn số node giảm 51,80%. Hai tỷ lệ khác nhau vì số node tính cả các cách đặt dở dang. Một nhánh bị loại sớm có thể chứa nhiều nghiệm, ít nghiệm hoặc không dẫn đến nghiệm nào.

Thời gian giảm ở cả bốn cặp đã đo. Chẳng hạn ở N = 12, số node giảm 52,23% còn thời gian giảm 65,10%. Mỗi cấu hình chỉ có một số đo thời gian, và hai lượt N = 8 chỉ kéo dài khoảng 30 và 15 microgiây. Vì vậy, khi giải thích tác dụng cắt tỉa, nhóm dựa chủ yếu vào số node. Các tỷ lệ trên áp dụng cho quy tắc ô cấm và bốn kích thước đã thử.

## 6. Kết luận

Một mặt nạ theo hàng cho phép Bitmask Solver xử lý bàn cờ có ô cấm trong khi tiếp tục dùng cơ chế kiểm tra cột và đường chéo. Trên bốn kích thước đã thử, số node giảm từ 46,23% đến 52,23%. Bàn 4 × 4 cho phép kiểm tra bằng tay cả nghiệm còn lại lẫn lý do một nhánh bị loại.

## 7. Self-Explanation – Requirement 3

Ở bàn 4 × 4, nhóm em thử đặt hậu vào hàng 0, cột 1. Với bàn thường, từ đây có thể đi tiếp đến nghiệm `[1, 3, 0, 2]`. Khi bật ô cấm, bit của cột 1 đã bằng 0 trong `allowed[0]` nên chương trình bỏ luôn lựa chọn này ở hàng đầu. Nếu chọn cột 2 thì vẫn đi tiếp được đến nghiệm `[2, 0, 3, 1]`. Nhìn hai đường đi này giúp nhóm em hiểu vì sao chỉ thêm một phép AND lại có thể bỏ được cả một nhánh.

Khi đọc kết quả ở N = 14, nhóm em thấy số nghiệm giảm gần 61%, nhưng số node chỉ giảm khoảng 52%. Nếu chỉ nhìn số nghiệm thì rất dễ đoán sai lượng công việc mà solver tiết kiệm được. Vì vậy, nhóm em ghi riêng cả ba cột số nghiệm, số node và thời gian cho mỗi loại bàn.
