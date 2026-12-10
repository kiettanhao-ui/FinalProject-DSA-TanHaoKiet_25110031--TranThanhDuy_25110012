# FinalProject-DSA-TanHaoKiet_25110031-TranThanhDuy_25110012
Backtracking Search for the N-Queens Problem project
**Giảng viên hướng dẫn:** Huỳnh Xuân Phụng.

## Thành viên và phân công dự kiến tuần 1

| Thành viên | MSSV | Công việc |
|---|---|---|
| Tần Hào Kiệt | 25110031 | Phân tích cây tìm kiếm, giải thích cách cắt tỉa và trình bày kết quả hồi quy, viết báo cáo. |
| Trần Thanh Duy | 25110012 | Kiểm tra hai solver, chạy benchmark và đối chiếu số nghiệm, số node, vẽ biểu đồ trong excel dựa trên file [benchmark_final.csv]. |

## Bài toán và cách giải

Mục tiêu của nhóm là đếm tất cả các cách đặt N quân hậu trên bàn cờ N × N sao cho không có hai quân hậu nào cùng hàng, cùng cột hoặc cùng đường chéo.

Nhóm đặt mỗi hàng một quân hậu và so sánh hai cách tìm vị trí hợp lệ:

- **Plain Backtracking** duyệt lần lượt các cột và dùng ba mảng đánh dấu để kiểm tra cột và hai đường chéo.
- **Bitmask Backtracking** biểu diễn các cột bị chiếm hoặc bị tấn công bằng các bit. Ở mỗi hàng, chương trình tính tập cột còn hợp lệ và lần lượt lấy từng bit để đi tiếp.

Cả hai solver duyệt cùng một cây tìm kiếm. Một node tương ứng với một lần gọi đệ quy, kể cả bàn cờ trống ban đầu. Vì vậy, nhóm dùng **số node** để phân tích kích thước cây và dùng **thời gian chạy** để so sánh chi phí xử lý của hai cách cài đặt.

## Biên dịch và chạy

Từ thư mục gốc của repo, mở PowerShell trong VS Code và chạy các lệnh sau. Máy cần có trình biên dịch `g++`.

```powershell
cd Final_Project_DSA-main/Project_DSA/src
g++ -std=c++17 -O2 nqueen_new_version.cpp -o nqueens_demo.exe
.\nqueens_demo.exe
```

Chương trình tự chạy các trường hợp kiểm thử. Với `N = 4`, kết quả để đối chiếu là **2 nghiệm và 17 node** ở cả hai solver. Chương trình cũng in hai bàn cờ để có thể kiểm tra bằng tay.

Để chạy lại benchmark cho `N = 1–14`, chạy tiếp trong cùng thư mục `src`:

```powershell
g++ -std=c++17 -O2 benchmark_runner_new_version.cpp -o benchmark.exe
.\benchmark.exe
```

Chương trình ghi kết quả vào `../results/benchmark_final.csv`. Với `N = 1–4`, thời gian là trung bình của 100.000 lượt chạy. Với `N = 5–14`, mỗi solver chạy một lượt cho từng kích thước.

## Báo cáo và kết quả

| Tài liệu | Nội dung |
|---|---|
| [Báo cáo Requirement 1](Final_Project_DSA-main/Project_DSA/analysis/report_requirement_1.md) | Phân tích kích thước cây tìm kiếm, cơ chế cắt tỉa và tốc độ tăng số node theo N. |
| [Dữ liệu benchmark (.csv)](Final_Project_DSA-main/Project_DSA/results/benchmark_final.csv) | Số nghiệm, số node, thời gian chạy và tỷ lệ tăng tốc của hai solver. |
| [Bảng tính và biểu đồ (.xlsx)](Final_Project_DSA-main/Project_DSA/results/benchmark_final.xlsx) | Biểu đồ số node trên thang log và đường hồi quy cho N từ 1 đến 14. |

Ở `N = 14`, cả hai solver tìm được **365.596 nghiệm** sau khi duyệt **27.358.553 node**. Trong lần đo được lưu trong CSV, bản plain mất khoảng **2,019 giây**, còn bản bitmask mất **0,230 giây**, tương ứng mức tăng tốc khoảng **8,76 lần**.

## Tiến độ vòng cuối

| Yêu cầu | Tiến độ hiện tại |
|---|---|
| 1. Phân tích cây tìm kiếm và hồi quy số node | Đã có báo cáo, dữ liệu và biểu đồ cho N từ 1 đến 14. |
| 2. Mở rộng đến N = 16–20+ | Cần bổ sung kết quả chạy và đối chiếu với số node đã công bố. |
| 3. Tổng quát hóa một biến thể | Cần bổ sung cài đặt và so sánh với bàn cờ chuẩn. |
| 4. So sánh với một kỹ thuật tìm kiếm chính xác | Cần chạy hai phương pháp trên cùng bộ đầu vào và trích dẫn tài liệu nghiên cứu. |
| 5. Ánh xạ sang bài toán ứng dụng | Cần mô tả đầu vào, ràng buộc và ý nghĩa của nghiệm trong ứng dụng đã chọn. |

