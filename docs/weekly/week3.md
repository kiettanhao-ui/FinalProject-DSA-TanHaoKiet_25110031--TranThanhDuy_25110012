## Công việc tuần 3 (Tần Hào Kiệt – 25110031, Trần Thanh Duy – 25110012)

- Nhóm mở rộng benchmark biến thể ô cấm đến N = 15–20, bao phủ đủ dải N = 16–20 thầy yêu cầu. Nhóm đối chiếu số nghiệm, số node và thời gian của hai loại bàn ở từng N. [CSV N = 15–19](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement3_results_15-19.csv) · [CSV N = 20](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement3_results_20.csv).
- Với Requirement 4, nhóm dùng Algorithm X để đếm nghiệm trên bàn thường, rồi so sánh với bitmask trên cùng tám kích thước. [Mã nguồn Algorithm X](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/src/algorithm_x_nqueen.cpp) · [CSV N = 8–17 (bảy kích thước)](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement4_algorithm_x_results.csv) · [CSV N = 18](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement4_algorithm_x_results_18.csv).
- Nhóm đã sửa đường dẫn phân công trong báo cáo tuần 2 để mở README trên nhánh main. [Báo cáo tuần 2](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/docs/weekly/week2.md).
- Nhóm đã cập nhật phân công, hướng dẫn chạy benchmark và nhật ký dùng AI cho phần hồi quy và Algorithm X. [README của nhóm](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/README.md) · [Khai báo sử dụng AI](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/docs/AI_declaration.md).

**Bảng 1. So sánh bàn thường và bàn có ô cấm ở N = 15–20**

Ở hàng r, đánh số từ 0, chương trình cấm ô có cột (2r + 1) mod N. Mỗi lần gọi hàm tìm kiếm được tính là một node, kể cả gốc và các trạng thái kết thúc. [Mã nguồn bitmask](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/src/obstacle_benchmark.cpp).

| N | Nghiệm thường | Nghiệm ô cấm | Node thường | Node ô cấm | Giây thường | Giây ô cấm |
|---:|---:|---:|---:|---:|---:|---:|
| 15 | 2.279.184 | 883.778 | 171.129.072 | 80.967.334 | 1,06477 | 1,09859 |
| 16 | 14.772.512 | 5.655.494 | 1.141.190.303 | 534.260.108 | 12,38949 | 6,98999 |
| 17 | 95.815.104 | 37.609.728 | 8.017.021.932 | 3.775.770.293 | 88,41192 | 57,4007 |
| 18 | 666.090.624 | 249.868.444 | 59.365.844.491 | 26.819.056.204 | 522,33003 | 645,815 |
| 19 | 4.968.057.848 | 1.944.855.649 | 461.939.618.824 | 213.319.063.293 | 4769,84210 | 2570,5 |
| 20 | 39.029.188.884 | 14.910.291.680 | 3.769.977.745.909 | ≈ 1,69948 × 10¹² | 51604,21491 | 40172,3 |

Ở N = 20, số nghiệm giảm 61,80% và số node giảm khoảng 54,92%. Lượt ô cấm mất 40.172,3 giây (11 giờ 09 phút 32 giây), so với khoảng 14 giờ 20 phút của bàn thường. Số node nguyên của bàn thường lấy từ [CSV bàn thường N = 20](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_20.csv).

**Self-Explanation.** Ô cấm loại một số cách đặt hậu ngay từ hàng hiện tại, nên cả sáu kích thước đều duyệt ít node hơn. Tuy vậy, ở N = 15 và N = 18 thời gian ô cấm lại cao hơn. Các CSV chưa ghi đủ máy, cờ biên dịch và số lần lặp để quy chênh lệch đó cho một nguyên nhân cụ thể.

**Thời gian máy chạy cho dải ô cấm N = 15–20.** Cộng sáu dòng `Obstacles` trong hai CSV được **43.454,10428 giây**, tương đương **12 giờ 04 phút 14 giây**. Riêng N = 20 mất **11 giờ 09 phút 32 giây**.

[Bảng Excel so sánh hai loại bàn](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_obstacles_N_15-20_requirement_3.xlsx) · [Biểu đồ số node theo N (trục log cơ số 10)](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/requirement_3_node_growth_obstacles_N_15-20.png).

**Bảng 2. Khớp mô hình tăng trưởng của bàn thường**

Nhóm dùng hồi quy tuyến tính của ln(y) theo N. Mỗi N đóng góp một điểm. Nghiệm được đối chiếu với [OEIS A000170](https://oeis.org/A000170), còn node của cây backtracking theo hàng được đối chiếu với [OEIS A319283](https://oeis.org/A319283).

| Đại lượng | Dải N có đối chiếu | Mô hình trên thang log | R² trên thang log |
|---|---|---|---:|
| Số nghiệm | 16–20 | ln(y) = 1,97070N − 15,08912 | 0,99962 |
| Số node | 16–19 | ln(y) = 2,00122N − 11,18995 | 0,99987 |

Từ bốn điểm node ở N = 16–19, mô hình dự đoán khoảng 3,332 × 10¹² node ở N = 20, thấp hơn khoảng 11,6% so với số nhóm đo. N = 20 nằm ngoài dải khớp của mô hình node. Hệ số tăng trong dải đo chỉ mô tả dữ liệu thực nghiệm.

**Bảng 3. So sánh bitmask và Algorithm X trên cùng bàn thường**

Trong cách mã hóa exact cover, mỗi ô là một lựa chọn đặt hậu. Mỗi hàng và cột phải được phủ đúng một lần, mỗi đường chéo được phủ tối đa một lần. Algorithm X chọn ràng buộc hàng hoặc cột còn ít ứng viên nhất, thử từng ô rồi khôi phục trạng thái khi quay lui. Mã của nhóm lưu ứng viên bằng vector và đánh dấu hoạt động bằng cờ. Trong bài báo của Knuth, Dancing Links (DLX) dùng danh sách liên kết đôi để thực hiện bước xóa và khôi phục. [Donald E. Knuth, *Dancing Links*, 2000](https://arxiv.org/abs/cs/0011047).

| N | Số nghiệm của cả hai | Node bitmask | Node Algorithm X | Giây bitmask | Giây Algorithm X |
|---:|---:|---:|---:|---:|---:|
| 8 | 92 | 2.057 | 1.199 | 0,0000137000 | 0,0010556 |
| 10 | 724 | 35.539 | 16.448 | 0,0002818000 | 0,0108354 |
| 12 | 14.200 | 856.189 | 327.813 | 0,0057315000 | 0,1600175 |
| 14 | 365.596 | 27.358.553 | 8.770.997 | 0,2304225000 | 6,4080685 |
| 15 | 2.279.184 | 171.129.072 | 50.612.130 | 1,06477 | 45,9447221 |
| 16 | 14.772.512 | 1.141.190.303 | 312.512.659 | 12,3894953 | 311,8947692 |
| 17 | 95.815.104 | 8.017.021.932 | 2.021.696.237 | 88,4119238 | 1854,387256 |
| 18 | 666.090.624 | 59.365.844.491 | 13.855.738.543 | 522,3300337 | 12807,68763 |

Số liệu bitmask ở N = 8, 10, 12, 14 lấy từ [CSV benchmark tuần 1](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_final.csv), N = 15 từ dòng Normal trong CSV N = 15–19; N = 16–18 từ các CSV bàn thường [16](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_16.csv), [17](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_17.csv), [18](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_18.csv). Thời gian Algorithm X chỉ tính phần tìm kiếm sau khi dựng ma trận. Các cột thời gian được lấy từ những lượt đo đã lưu.

**Self-Explanation.** Hai solver tìm cùng số nghiệm ở cả tám kích thước. Ở N = 18, Algorithm X duyệt ít hơn 76,66% node, nhưng thời gian được ghi nhận dài gấp 24,52 lần. Mỗi lần đệ quy của Algorithm X còn phải đếm ứng viên, đánh dấu và khôi phục các lựa chọn. Bitmask chỉ cần một số phép toán bit để tìm cột hợp lệ. Vì vậy, số lần gọi đệ quy và thời gian đo cho biết hai khía cạnh khác nhau của mỗi cách cài đặt.

**Kiểm tra.** Bản kiểm tra giữ nguyên hàm tìm kiếm Algorithm X và thay danh sách N cùng đường dẫn xuất tệp. N = 4 cho 2 nghiệm, 17 node. Với N = 8, 10, 12, số nghiệm và số node đều khớp CSV trên main. Các kết quả lớn trong bảng được đối chiếu từ CSV của nhóm.

## Phân công

Phân công tuần 3 của nhóm được ghi trong [README.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/README.md).

**Phân bổ thời gian theo đầu việc**

| Thành viên | Đầu việc | Số giờ thực hiện trong tuần |
|---|---|---:|
| Tần Hào Kiệt (25110031) | Chuẩn bị lượt chạy ô cấm N = 20, kiểm tra đầu ra và lưu CSV | 14:00 đến 01:09 từ ngày 22/12 đến 23/12 |
| Tần Hào Kiệt | Đối chiếu số nghiệm, số node và thời gian giữa hai loại bàn | 12:00 đến 15:00 ngày 24/12 |
| Tần Hào Kiệt | Lập bảng Excel, rà số liệu và trình bày biểu đồ | 9:00 đến 12:00 ngày 25/12 |
| Tần Hào Kiệt | Tổng hợp kết quả, soạn tài liệu tuần và kiểm tra liên kết trên GitHub | 14:00 đến 18:00 ngày 25/12 |
| Trần Thanh Duy (25110012) | Chuẩn bị các lượt ô cấm N = 15–19 và kiểm tra CSV | 14:00 đến 19:05 ngày 22/12  |
| Trần Thanh Duy | Cài đặt Algorithm X, kiểm tra bước loại và khôi phục vị trí đặt hậu | 12:00 đến 16:30 ngày 23/12 |
| Trần Thanh Duy | Kiểm thử Algorithm X và đối chiếu kết quả với bitmask | 8:00 đến 15:30 ngày 24/12 |
| Trần Thanh Duy | Tổng hợp CSV, rà định dạng và đưa mã nguồn, kết quả lên GitHub | 16:00 đến 21:00 ngày 24/12 |

## Repo

[Backtracking Search for the N-Queens Problem](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012)

## Commit tuần 3

- `edit` · Sửa link phân công trong báo cáo tuần 2 sang main. [52df82f](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/52df82f6d2d39629bda1688b0140d611c0115ac4)
- `requirement_4` · Thêm chương trình Algorithm X. [864b4ef](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/864b4ef2578ccd59b1bf1391a9c98000a5fe4e25)
- `requirement_4` · Đăng hai CSV Algorithm X, bao gồm lượt N = 18. [d577d92](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/d577d92c05d713a167a142eeef8faf4b4a6f6246)
- `requirement_3` · Tạo file CSV N = 15–19. [5835590](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/5835590b29d10547f1ed9164e4a3b0c4501d9de6)
- `main` · Điền 10 dòng dữ liệu bàn thường và ô cấm cho N = 15–19. [3b8dbd7](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/3b8dbd756b692dcc4259a172a37d53b3c3c9ea9f)
- `requirement_3` · Đăng hai dòng kết quả N = 20. [e952b89](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/e952b8914c34ea97a233eb060fd57a0a30c9971a)
- `requirement_3` · Bổ sung bảng Excel so sánh bàn thường với bàn có ô cấm ở N = 15–20. [b03f59f](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/b03f59fd9fb7fbec1bdc6a8b4d9ee247114427f1)
- `requirement_3` · Bổ sung ảnh biểu đồ số node ở N = 15–20. [05309d8](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/05309d8c1565a4ccca1cf8a30bdd66423c590315)
- `edit_readme` · Thêm phân công tuần 3, hướng dẫn chạy và kết quả của biến thể ô cấm và Algorithm X. [0fcd5fb](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/0fcd5fb0f262d147cdb03090e8d2b26b5a42fe47)
- `edit_AI_declaration` · Thêm nhật ký AI tuần 3 về mô hình tăng trưởng và so sánh hai solver và sửa lại một vài chi tiết trong nhật kí. [6e0fd31](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/6e0fd31a8538d11ce98b819a405eb9b77fea8c82), [c1b8d96](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/c1b8d9685cbd40e511db3b9abb7308acf924453f)
