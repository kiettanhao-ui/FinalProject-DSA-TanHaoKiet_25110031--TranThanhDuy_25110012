# REQUIREMENT 5 – ÁNH XẠ N-QUEENS SANG BÀI TOÁN VLSI MACRO PLACEMENT

## 1. Giới thiệu

VLSI (Very Large Scale Integration) là lĩnh vực thiết kế các mạch tích hợp với mật độ linh kiện rất cao. Trong quá trình thiết kế chip, việc bố trí các khối chức năng (Macro Placement) là một công đoạn quan trọng.

Mục tiêu của bài toán bố trí là xác định vị trí phù hợp cho các khối chức năng trên một mặt phẳng, đồng thời thỏa mãn các ràng buộc về vị trí và giảm thiểu chi phí kết nối giữa chúng.

Trong Requirement 5, nhóm áp dụng bài toán N-Queens để xây dựng một mô hình VLSI Macro Placement được đơn giản hóa.

Ý tưởng chính là sử dụng các ràng buộc của N-Queens để xác định những cách bố trí khối hợp lệ trên một lưới hai chiều, sau đó đánh giá chất lượng mỗi phương án bằng chỉ số Half-Perimeter Wirelength (HPWL).

Chương trình sử dụng thuật toán quay lui kết hợp Bitmask và Branch and Bound để tìm kiếm và tối ưu phương án bố trí.

## 2. Ánh xạ bài toán N-Queens sang VLSI

Bàn cờ N-Queens được xem như một lưới bố trí có kích thước N × N.

Mỗi quân hậu tương ứng với một khối chức năng (Macro hoặc Block) cần được bố trí trên chip.

Cách ánh xạ được thể hiện như sau:

| Thành phần N-Queens | Thành phần VLSI |
|---|---|
| Bàn cờ | Lưới bố trí (Placement Grid) |
| Quân hậu | Khối chức năng (Macro/Block) |
| Hàng | Hàng bố trí cố định |
| Cột | Vị trí cột có thể lựa chọn |
| Mỗi hàng có một quân hậu | Mỗi hàng có một block |
| Không có hai quân hậu cùng cột | Không có hai block cùng cột |
| Không có hai quân hậu cùng đường chéo | Ràng buộc xung đột vị trí được đơn giản hóa |
| Ô bị cấm | Vị trí không được phép bố trí (Obstacle) |
| Vị trí quân hậu | Tọa độ bố trí block |
| Dữ liệu bổ sung khi áp dụng N-Queens vào VLSI | Netlist cho biết những block nào cần kết nối với nhau |
| Đánh giá phương án | Tính toán HPWL |

Mỗi block B_i được đặt tại tọa độ:

(x_i, y_i) = (i, c_i)

Trong đó:
- i là hàng cố định của block.
- c_i là cột được lựa chọn.

Như vậy, việc tìm kiếm vị trí cho các block được chuyển thành bài toán tìm kiếm vị trí cột thỏa mãn các ràng buộc N-Queens.

## 3. Mô hình toán học

### 3.1. Biến quyết định

Gọi c_i là cột được lựa chọn cho block B_i.

Với N block, ta có:

0 ≤ c_i < N, với i = 0, 1, ..., N-1.

### 3.2. Các ràng buộc bố trí

**Ràng buộc 1: Mỗi hàng có đúng một block**

Mỗi block B_i được gán cố định vào hàng i.

**Ràng buộc 2: Không có hai block cùng cột**

Với mọi i khác j:

c_i ≠ c_j.

Điều này đảm bảo các block không chiếm cùng một vị trí cột.

**Ràng buộc 3: Không có xung đột đường chéo**

Với mọi i khác j:

|c_i - c_j| ≠ |i - j|.

Ràng buộc này được kế thừa từ bài toán N-Queens và được sử dụng để đơn giản hóa mô hình bố trí.

### 3.3. Vị trí bị cấm (Obstacle)

Trong thực tế, một số vị trí trên chip có thể không được sử dụng do tồn tại các vùng cấm hoặc các ràng buộc bố trí.

Trong chương trình, một vị trí bị cấm được biểu diễn bằng cặp (r, c).

Block tại hàng r không được phép đặt ở cột c:

c_r ≠ c.

Chương trình sử dụng mảng bitmask `allowed` để lưu trữ các vị trí hợp lệ trên từng hàng.

## 4. Netlist và hàm mục tiêu HPWL

### 4.1. Mô hình Netlist

Netlist mô tả các kết nối giữa những block trong hệ thống.

Ví dụ:

- Net 1: B0 – B1
- Net 2: B1 – B2
- Net 3: B2 – B3
- Net 4: B0 – B3

Một net có thể kết nối hai hoặc nhiều block.

Trong chương trình, các netlist được tạo theo quy tắc xác định trước nhằm phục vụ việc thử nghiệm và đánh giá thuật toán.

### 4.2. Half-Perimeter Wirelength (HPWL)

HPWL là chỉ số ước lượng tổng chiều dài dây kết nối giữa các block trong một net.

Công thức:

HPWL(Net) = (r_max - r_min) + (c_max - c_min)

Trong đó:

- r_max: Hàng lớn nhất của các block trong net.
- r_min: Hàng nhỏ nhất của các block trong net.
- c_max: Cột lớn nhất của các block trong net.
- c_min: Cột nhỏ nhất của các block trong net.

Tổng HPWL của toàn bộ hệ thống:

Total HPWL = Tổng HPWL của tất cả các net.

Mục tiêu tối ưu:

Minimize Total HPWL.

Giá trị HPWL càng nhỏ thì vùng bao hình chữ nhật ước lượng cho các kết nối càng gọn.

## 5. Thiết kế thuật toán

### 5.1. Quay lui sử dụng Bitmask

Chương trình sử dụng ba biến bitmask để quản lý các vị trí bị tấn công:

- `cm`: Các cột đã được sử dụng.
- `ld`: Các vị trí bị ảnh hưởng bởi đường chéo theo một hướng.
- `rd`: Các vị trí bị ảnh hưởng bởi đường chéo theo hướng còn lại.

Các vị trí có thể đặt block tiếp theo được xác định bằng:

`avail = ~(cm | ld | rd) & all & allowed[row]`

Chương trình lần lượt lấy bit thấp nhất còn hợp lệ, xác định vị trí cột và tiếp tục đệ quy.

Cách biểu diễn bằng Bitmask giúp giảm chi phí kiểm tra xung đột so với việc duyệt và kiểm tra từng vị trí bằng mảng thông thường.

### 5.2. Exhaustive Search

Thuật toán Exhaustive Search duyệt toàn bộ các phương án bố trí hợp lệ.

Với mỗi phương án hoàn chỉnh, chương trình tính tổng HPWL và cập nhật phương án tốt nhất nếu tìm được giá trị nhỏ hơn.

Thuật toán này đóng vai trò là phương pháp tham chiếu để so sánh với Branch and Bound.

### 5.3. Branch and Bound

Branch and Bound cải thiện quá trình tìm kiếm bằng cách tính cận dưới (Lower Bound) cho HPWL của một phương án chưa hoàn chỉnh.

Cận dưới bao gồm:

- Khoảng cách theo hàng của mỗi net, vốn đã cố định.
- Khoảng cách theo cột của các block đã được đặt.

Khi đặt thêm block, khoảng cách theo cột của một net chỉ có thể giữ nguyên hoặc tăng lên.

Do đó, Lower Bound không lớn hơn HPWL của bất kỳ phương án hoàn chỉnh nào được mở rộng từ trạng thái hiện tại.

Nếu:

`lowerBound >= currentBest`

chương trình loại bỏ nhánh hiện tại vì nhánh đó không thể tạo ra nghiệm có HPWL tốt hơn nghiệm tốt nhất đã tìm thấy.

Phương pháp này có thể giảm số lượng node cần duyệt, tuy nhiên việc tính toán cận dưới cũng tạo thêm chi phí xử lý.

## 6. Kiểm thử và xác minh

Chương trình sử dụng ba nhóm test case.

### 6.1. Minimum Test Case và Hand-trace

Test N = 4 được sử dụng để kiểm tra thủ công quá trình tìm kiếm.

Kết quả kỳ vọng:

- Số phương án bố trí hợp lệ: 2.
- HPWL nhỏ nhất: 14.
- Kiểm tra bằng Brute Force độc lập: PASS.

Hai phương án hợp lệ:

Phương án 1: [1, 3, 0, 2]

Phương án 2: [2, 0, 3, 1]

Cả hai phương án đều có tổng HPWL bằng 14.

### 6.2. Các trường hợp biên (Edge Cases)

Các trường hợp biên bao gồm:

- N = 1.
- N = 2 và N = 3.
- Một hàng bị chặn hoàn toàn.
- Hàng cuối cùng bị chặn hoàn toàn.
- Không có netlist.
- Các net bị trùng lặp.

Những trường hợp này giúp kiểm tra khả năng xử lý của chương trình đối với các tình huống đặc biệt.

### 6.3. Các trường hợp có kích thước lớn hơn

Các test case lớn sử dụng:

N = 8, 10, 12, 13 và 14.

Vị trí bị cấm được tạo theo quy tắc:

c = (2r + 1) mod N.

Cùng một bộ dữ liệu được chạy bằng hai phương pháp:

- Bitmask Exhaustive Search.
- Bitmask Branch and Bound.

Với N ≤ 10, chương trình sử dụng thêm một phương pháp Brute Force dựa trên hoán vị cột để kiểm chứng độc lập kết quả.

## 7. Kết quả thực nghiệm

Chương trình xuất ra hai file kết quả:

- `requirement5_vlsi_results.csv`: Chứa các số liệu thực nghiệm.
- `requirement5_vlsi_report.txt`: Chứa báo cáo chi tiết cho từng phương án kiểm thử.

Các thông tin được ghi nhận bao gồm:

- Số phương án bố trí hợp lệ.
- Số node đã duyệt.
- Thời gian thực thi.
- HPWL tốt nhất.
- Vị trí cột tốt nhất của các block.
- Trạng thái kiểm chứng độc lập.

Kết quả thực nghiệm cho thấy Branch and Bound có thể giảm số lượng node được duyệt so với Exhaustive Search.

Tuy nhiên, số node giảm không đồng nghĩa với thời gian thực thi luôn thấp hơn, bởi việc tính toán Lower Bound tạo thêm chi phí xử lý.

Ví dụ với N = 14:

- Exhaustive Search: 13.187.332 nodes.
- Branch and Bound: 5.888.022 nodes.

Mặc dù số node giảm đáng kể, Branch and Bound vẫn có thời gian thực thi cao hơn trong phiên bản cài đặt hiện tại.

Điều này cho thấy cần xem xét đồng thời số lượng node và chi phí xử lý trên mỗi node khi đánh giá hiệu quả thuật toán.

## 8. Giới hạn của mô hình

Chương trình hiện tại là một mô hình VLSI Macro Placement được đơn giản hóa nhằm phục vụ mục đích học tập và nghiên cứu thuật toán, không phải một hệ thống bố trí chip công nghiệp hoàn chỉnh.

Các giới hạn bao gồm:

1. Mỗi macro chỉ chiếm đúng một ô trên lưới.
2. Mỗi block được gán cố định vào một hàng.
3. Ràng buộc đường chéo được kế thừa từ N-Queens và không phải quy tắc bắt buộc chung trong VLSI.
4. Netlist được tạo theo quy tắc tổng hợp, không lấy từ thiết kế chip thực tế.
5. HPWL chỉ là chỉ số ước lượng hình học, chưa mô phỏng quá trình routing chi tiết, tắc nghẽn kết nối, timing hoặc các yếu tố điện học.
6. Obstacle chỉ được biểu diễn bằng các vị trí bị cấm trên lưới.

Những đơn giản hóa này giúp chuyển một bài toán tổ hợp quen thuộc thành mô hình tối ưu hóa có ý nghĩa ứng dụng trong lĩnh vực thiết kế chip.

## 9. Kết luận

Requirement 5 trình bày việc ứng dụng thuật toán N-Queens Bitmask Backtracking vào bài toán VLSI Macro Placement được đơn giản hóa.

Thông qua việc ánh xạ quân hậu thành macro, bàn cờ thành lưới bố trí và các kết nối thành netlist, chương trình chuyển đổi bài toán N-Queens thành một mô hình tìm kiếm và tối ưu phương án bố trí.

Hàm mục tiêu HPWL cung cấp tiêu chí định lượng để đánh giá chất lượng của mỗi phương án.

Việc so sánh Exhaustive Search và Branch and Bound cho thấy sự đánh đổi giữa việc giảm số node tìm kiếm và chi phí tính toán bổ sung.

Cuối cùng, Minimum Test Case và phương pháp Brute Force độc lập giúp kiểm chứng tính đúng đắn của chương trình.

## 10. Self-Explanation

Khi đặt block B2 ở ô (2, 0), nhóm em dùng bitmask để kiểm tra cột 0, hai đường chéo và ô cấm, giống như khi đặt một quân hậu. Để biết cách đặt này ảnh hưởng thế nào đến dây nối, nhóm em cần thêm netlist. Chẳng hạn, trong nghiệm `[1, 3, 0, 2]`, B1 ở (1, 3) và B2 ở (2, 0). Vì netlist yêu cầu nối B1 với B2, net này đóng góp 1 + 3 = 4 vào tổng HPWL.

Ở ví dụ 4 × 4, hai cách đặt khác nhau đều có tổng HPWL bằng 14. Vì vậy, khi chương trình in `[1, 3, 0, 2]`, nhóm em hiểu đây là một trong hai cách đặt tốt nhất theo tiêu chí đã chọn. Quy tắc cấm chung đường chéo là giả định nhóm em giữ lại để dùng solver N-Queens. HPWL giúp nhóm em so sánh các cách bố trí trước khi biết đường dây thực tế sẽ đi như thế nào.
