## Công việc tuần 4 (Tần Hào Kiệt – 25110031, Trần Thanh Duy – 25110012)

- Nhóm đã bổ sung các cột về máy chạy, trình biên dịch, cờ biên dịch và số lần lặp vào CSV so sánh bàn thường với bàn có ô cấm ở N = 15–19. Các cột này giúp nhóm đối chiếu điều kiện đo khi xem xét chênh lệch thời gian ở N = 15 và N = 18. [requirement3_results_15-19.csv](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement3_results_15-19.csv)

**Requirement 5 – Bố trí khối trên chip**

- Block Bᵢ nằm ở hàng i, còn cột do solver chọn. Mặt nạ bit loại các cột, đường chéo xung đột và các ô bị cấm. Netlist quy định những block cần kết nối. Với mỗi net, HPWL bằng độ rộng cộng độ cao của hình chữ nhật bao các block. Nhóm tìm phương án có tổng HPWL nhỏ nhất. Cấm hai block cùng đường chéo là giả định của mô hình học tập. [Báo cáo ánh xạ](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/requirement5_mapping.md) · [Mã nguồn](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/src/vlsi_placement.cpp)

**Bảng 1. Kết quả kiểm thử mô hình VLSI**

| Ca kiểm thử | Số bố trí hợp lệ | Node duyệt đầy đủ | Node Branch and Bound | HPWL nhỏ nhất |
|---|---:|---:|---:|---:|
| MINIMUM-VLSI-4 | 2 | 17 | 17 | 14 |
| HAND-5 (hai ô cấm) | 6 | 37 | 35 | 14 |
| EDGE-n1-blocked | 0 | 1 | 1 | — |
| LARGE-14 | 142.622 | 13.187.332 | 5.888.022 | 87 |

**Kiểm tra bằng tay.** Với nghiệm `[1, 3, 0, 2]`, bốn net đóng góp lần lượt 3, 4, 3 và 4. Tổng HPWL bằng 14. Nghiệm đối xứng `[2, 0, 3, 1]` cũng đạt 14. Trong nhánh bắt đầu ở cột 3, trạng thái `[3, 0]` còn đặt được ở cột 2. Đến `[3, 0, 2]` mới phải quay lui. Bảng CSV ghi đủ 17 lần gọi đệ quy, kể cả nút gốc. [Hand-trace](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/minimum_testcase_vlsi_handtrace.md) · [17 trạng thái](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/small_handtrace.csv)

**Self-Explanation.** Khi thêm một block vào net, khoảng trải theo cột của các block đã đặt chỉ có thể giữ nguyên hoặc tăng lên. Khoảng trải theo hàng đã biết vì mỗi block có hàng cố định. Tổng hai phần cho ta cận dưới. Nếu cận dưới đã bằng hoặc vượt chi phí tốt nhất, nhóm có thể bỏ nhánh đó. Vì cách cắt này có thể bỏ cả nghiệm đồng hạng, số bố trí trong bảng lấy từ lượt duyệt đầy đủ. Với LARGE-14, số node giảm nhưng thời gian trong CSV tăng từ 74,1059 ms lên 222,421 ms. Việc tính lại cận dưới ở nhiều node tạo thêm chi phí. [CSV của nhóm](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement5_vlsi_results.csv)

**Kiểm chứng chương trình.** Lần chạy kiểm tra từ mã trên main khớp cả 15 ca ở các cột ngoài thời gian. Cả 12 ca N ≤ 10 đều `PASS` khi duyệt hoán vị độc lập. Ba ca N = 12, 13, 14 ghi `not_run` ở cột brute force. Hai chế độ bitmask vẫn cho cùng HPWL tốt nhất.

**Phản hồi góp ý về benchmark N = 15 và N = 18**

CSV đã có `Machine`, `Compiler`, `CompilerFlags` và `Repetitions` trên 10 dòng. Các giá trị thời gian trùng bản tuần 3. Bảng dưới dùng số giây gốc và tính mức chênh theo (ô cấm / bàn thường − 1) × 100%.

**Bảng 2. Thời gian của các lượt đo đã lưu**

| N | Bàn thường (giây) | Ô cấm (giây) | Ô cấm chậm hơn |
|---:|---:|---:|---:|
| 15 | 1,06477 | 1,09859 | 3,18% |
| 18 | 522,33003 | 645,815 | 23,64% |

## Phân công

Phân công tuần 3 của nhóm được ghi trong [README.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/README.md).

| Thành viên | Ngày | Đầu việc | Bắt đầu | Kết thúc | Thời lượng |
|---|---|---|---:|---:|---:|
| Tần Hào Kiệt (25110031) | 29/12 | Đối chiếu CSV bàn thường và bàn ô cấm ở N = 15, 18, tính mức chênh lệch thời gian. | 08:30 | 10:00 | 1 giờ 30 phút |
| Kiệt | 29/12 | Chuẩn bị lượt đo trong VS Code, kiểm tra cách ghi máy, trình biên dịch, cờ và số lần lặp. | 10:15 | 11:45 | 1 giờ 30 phút |
| Kiệt | 29/12 | Kiểm tra định dạng CSV xuất ra và phân biệt kết quả đo lại với dữ liệu cũ. | 13:30 | 14:30 | 1 giờ |
| Kiệt | 30/12 | Rà soát 17 trạng thái trong hand-trace N = 4 và đối chiếu cách tính HPWL. | 09:45 | 11:00 | 1 giờ 15 phút |
| Kiệt | 30/12 | Rà lại các cột điều kiện đo và cập nhật CSV ô cấm N = 15–19. | 11:00 | 12:00 | 1 giờ |
| Kiệt | 30/12 | Tổng hợp số liệu VLSI và liên kết minh chứng cho báo cáo tuần. | 13:00 | 14:00 | 1 giờ |
| Kiệt | 30/12 | Cập nhật phân công trong README, khai báo sử dụng AI, kiểm tra commit và viết báo cáo tuần. | 14:20 | 15:05 | 45 phút |
| **Tổng** | | | | | **8 giờ** |
| Trần Thanh Duy (25110012) | 29/12 | Xây dựng mô hình đặt block theo hàng, khai báo ô cấm và danh sách các net. | 08:30 | 10:00 | 1 giờ 30 phút |
| Duy | 29/12 | Tích hợp tìm kiếm bitmask và tính tổng HPWL cho mỗi bố trí hợp lệ. | 10:15 | 11:45 | 1 giờ 30 phút |
| Duy | 29/12 | Cài đặt cận dưới cho HPWL và điều kiện cắt nhánh của Branch and Bound. | 13:30 | 14:30 | 1 giờ |
| Duy | 30/12 | Chạy và rà soát 15 ca kiểm thử, đối chiếu các ca N ≤ 10 bằng duyệt hoán vị. | 09:15 | 10:45 | 1 giờ 30 phút |
| Duy | 30/12 | Lập bảng hand-trace N = 4, tính HPWL bằng tay cho hai nghiệm. | 11:00 | 12:00 | 1 giờ |
| Duy | 30/12 | Hoàn thiện tài liệu ánh xạ, đối chiếu CSV và đưa mã nguồn, kết quả lên repo. | 12:50 | 14:20 | 1 giờ 30 phút |
| **Tổng** | | | | | **8 giờ** |
| **Tổng cả nhóm** | | | | | **16 giờ công** |

## Repo

[Backtracking Search for the N-Queens Problem](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012)

## Commit tuần 4

- `edit_file_csv` · Bổ sung các cột thông tin lượt đo trong CSV ô cấm N = 15–19. [c077ca3](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/c077ca345082be566bacb89825a01034b7726734)
- `requirement_5` · Đăng bảng ánh xạ VLSI, hand-trace và 17 trạng thái bitmask. [ff29906](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/ff29906d7376dd281c12cbca4528fe308ceb41bc)
- `requirement_5` · Đăng CSV 15 ca kiểm thử VLSI. [21ed3b4](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/21ed3b423d8f4db3c5552f55d31f1c049b3a03d0)
- `requirement_5` · Đăng mã VLSI placement. [9682d0f](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/9682d0f66a47ac1d828df6a5157353b70ec3b330)
- `requirement_5` · Chỉnh phần chú thích đầu file mã VLSI. [6ec3f17](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/6ec3f17f1ad57128f31d857f290d4eb1de33a8fb)
- `edit_readme` · Cập nhật file README.md. [9d183d9](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/9d183d9237d01bf0c75f0f8cbcb66fb1329153fb)
- `edit_AI_declaration` · Kiệt · Cập nhật file AI_declaration.md. [5a29e22](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/5a29e22e197d5c063d65f1c986fd1c26f2aea29d)
