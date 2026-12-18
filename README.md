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

## Thành viên và phân công dự kiến tuần 2

| Thành viên | MSSV | Công việc |
|---|---|---|
| Tần Hào Kiệt | 25110031 | Chạy benchmark N = 20, phân tích mức tăng số node và thời gian, trình bày kết quả bằng biểu đồ và tổng hợp báo cáo tuần 2. |
| Trần Thanh Duy | 25110012 | Chạy benchmark N = 16–19, thử nghiệm bàn thường và bàn có ô cấm, xuất CSV và so sánh số nghiệm, số node, thời gian chạy. |

## Bài toán và cách giải

Tuần 2, nhóm tiếp tục dùng Bitmask Backtracking để đếm tất cả cách đặt N quân hậu sao cho mỗi hàng có một hậu và các hậu không trùng cột hay đường chéo. Nhóm khảo sát hai trường hợp:

- **Bàn thường, N = 16–20.** Solver đặt hậu lần lượt theo hàng, dùng ba mặt nạ bit để xác định các cột hợp lệ. Mỗi lần gọi đệ quy tính là một node, kể cả lần gọi đầu tiên trên bàn trống. Nhóm dùng cùng quy tắc đếm để so sánh với số node đã công bố.
- **Bàn có ô cấm, N = 8, 10, 12, 14.** Ở hàng `r`, nhóm cấm đặt hậu ở cột `(2*r + 1) % N`, với hàng và cột đánh số từ 0. Solver dùng thêm mặt nạ `allowed[row]` để bỏ ô cấm trước khi đệ quy. Với mỗi N, nhóm chạy cả bàn thường và bàn có ô cấm để so sánh.

## Biên dịch và chạy

Từ thư mục gốc của repo, mở PowerShell trong VS Code. Để chạy benchmark bàn thường, dùng các lệnh sau:

```powershell
cd src
g++ -std=c++17 -O2 large_benchmark.cpp -o large_benchmark.exe
.\large_benchmark.exe
```

Trong `large_benchmark.cpp`, cấu hình `vector<int> test_sizes = {19};` chạy riêng N = 19. Để chạy N = 20, đổi thành `{20}`, chọn tên tệp đầu ra tương ứng trong lệnh `ofstream` rồi biên dịch lại. Khi muốn giữ kết quả đo cũ, hãy chọn tên CSV mới.

Để so sánh bàn thường với bàn có ô cấm, chạy tiếp trong cùng thư mục `src`:

```powershell
g++ -std=c++17 -O2 obstacle_benchmark.cpp -o obstacle_benchmark.exe
.\obstacle_benchmark.exe
```

Chương trình chạy hai loại bàn ở bốn kích thước và ghi tám dòng vào `../results/requirement3_results.csv`.

## Báo cáo và kết quả

| Tài liệu | Nội dung |
|---|---|
| [Báo cáo Requirement 2](analysis/report_requirement_2%20.md) | Kết quả N = 16–20 và đối chiếu số node với OEIS. [CSV N = 20](results/benchmark_large_20.csv) · [Bảng tính và biểu đồ](results/requirement_2_growth_n20.xlsx) |
| [Báo cáo Requirement 3](analysis/report_requirement_3%20.md) | So sánh số nghiệm, số node và thời gian giữa hai loại bàn ở cùng N. [CSV của tám lượt chạy](results/requirement3_results.csv) · [Bảng tính và biểu đồ](results/benchmark_requirement_3.xlsx) |
| Báo cáo tiến độ | [Tuần 1](docs/weekly/week1.md) · [Tuần 2](docs/weekly/week2.md) · [Khai báo sử dụng AI](docs/AI_declaration.md). |

Ở N = 20, solver tìm được **39.029.188.884 nghiệm**, duyệt **3.769.977.745.909 node** trong khoảng **14 giờ 20 phút 04 giây**. Từ N = 19 lên N = 20, số node tăng 8,16 lần và thời gian đo tăng 10,82 lần.

Ở N = 14, khi thêm ô cấm, số nghiệm giảm từ **365.596 xuống 142.622**, số node giảm từ **27.358.553 xuống 13.187.332** và thời gian giảm từ **0,359559 xuống 0,171986 giây** trong lượt đo của nhóm.

## Tiến độ vòng cuối

| Yêu cầu | Tiến độ hiện tại |
|---|---|
| 1. Phân tích cây tìm kiếm và hồi quy số node | Hoàn thành ở tuần 1. [Báo cáo Requirement 1](analysis/report_requirement_1.md) |
| 2. Mở rộng đến N = 16–20+ | Đã chạy N = 16–20 và lưu CSV cho cả năm kích thước. Số nghiệm khớp với OEIS A000170. Số node khớp với OEIS A319283 ở N = 16–19. Dãy tham chiếu này dừng ở N = 19. |
| 3. Tổng quát hóa một biến thể | Đã hoàn thành biến thể bàn cờ có ô cấm và so sánh với bàn thường ở N = 8, 10, 12, 14. |
| 4. So sánh với một kỹ thuật tìm kiếm chính xác | Cần chạy hai phương pháp trên cùng bộ đầu vào và trích dẫn tài liệu nghiên cứu. |
| 5. Ánh xạ sang bài toán ứng dụng | Cần mô tả đầu vào, ràng buộc và ý nghĩa của nghiệm trong ứng dụng đã chọn. |

