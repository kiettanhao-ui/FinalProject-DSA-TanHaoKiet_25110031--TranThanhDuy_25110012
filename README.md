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

## Thành viên và phân công dự kiến tuần 3

| Thành viên | MSSV | Công việc |
|---|---|---|
| Tần Hào Kiệt | 25110031 | Chạy bàn có ô cấm ở N = 20. Tổng hợp dữ liệu N = 15–20, đối chiếu hai loại bàn, trình bày biểu đồ và viết báo cáo tuần. |
| Trần Thanh Duy | 25110012 | Chạy benchmark ô cấm ở N = 15–19 và xuất CSV. Cài đặt Algorithm X, chạy trên bàn thường và so sánh kết quả với bitmask ở cùng kích thước. |

## Bài toán và cách giải

- **Requirement 3 — Mở rộng biến thể ô cấm.** Nhóm tiếp tục dùng quy tắc của tuần 2: ở hàng `r`, ô thuộc cột `(2*r + 1) % N` bị cấm. Với mỗi N từ 15 đến 20, nhóm so sánh số nghiệm, số node và thời gian chạy giữa bàn thường và bàn có ô cấm.
- **Requirement 4 — So sánh bitmask với Algorithm X.** Trên bàn thường, mỗi ô là một lựa chọn đặt hậu. Mỗi hàng và cột phải có đúng một hậu, mỗi đường chéo có tối đa một hậu. Algorithm X chọn hàng hoặc cột còn ít ô hợp lệ nhất để thử trước. Chương trình của nhóm dùng vector và cờ để loại các ô xung đột rồi khôi phục khi quay lui. [Mã nguồn](src/algorithm_x_nqueen.cpp) · [Donald E. Knuth, *Dancing Links*](https://arxiv.org/abs/cs/0011047)

## Biên dịch và chạy

Từ thư mục gốc của repo, mở PowerShell và vào thư mục mã nguồn:

```powershell
cd src
```

**Bàn có ô cấm.** Trong [obstacle_benchmark.cpp](src/obstacle_benchmark.cpp), đổi `test_sizes` thành các kích thước muốn đo, ví dụ `{15, 16, 17, 18, 19}` hoặc `{20}`. Bản trên main chạy cả bàn thường và bàn có ô cấm cho mỗi N. Trước khi biên dịch, đổi tên CSV trong `ofstream` sang một tên mới, ví dụ `../results/obstacles_rerun_20.csv`, để giữ kết quả của nhóm.

```powershell
g++ -std=c++17 -O2 obstacle_benchmark.cpp -o obstacle_benchmark.exe
.\obstacle_benchmark.exe
```

**Algorithm X.** Trong [algorithm_x_nqueen.cpp](src/algorithm_x_nqueen.cpp), danh sách `testSizes` mặc định gồm 8, 10, 12, 14, 15, 16, 17. Để chạy riêng N = 18, đổi thành `{18}`. Chọn tên CSV đầu ra mới trước mỗi lượt chạy rồi biên dịch lại:

```powershell
g++ -std=c++17 -O2 algorithm_x_nqueen.cpp -o algorithm_x_nqueen.exe
.\algorithm_x_nqueen.exe
```

## Báo cáo và kết quả

| Tài liệu | Nội dung |
|---|---|
| [CSV ô cấm N = 15–19](results/requirement3_results_15-19.csv) · [CSV ô cấm N = 20](results/requirement3_results_20.csv) | 12 dòng dữ liệu, mỗi N có một dòng bàn thường và một dòng bàn có ô cấm. |
| [Excel so sánh N = 15–20](results/benchmark_obstacles_N_15-20_requirement_3.xlsx) · [Ảnh biểu đồ số node](analysis/requirement_3_node_growth_obstacles_N_15-20.png) | Đối chiếu số node giữa hai loại bàn. Trục tung của biểu đồ dùng thang log cơ số 10. |
| [CSV Algorithm X cho bảy kích thước](results/requirement4_algorithm_x_results.csv) · [CSV Algorithm X ở N = 18](results/requirement4_algorithm_x_results_18.csv) | Số nghiệm, số node và thời gian tìm kiếm trên bàn thường ở N = 8, 10, 12, 14, 15, 16, 17, 18. |

Ở **N = 20**, số nghiệm giảm từ **39.029.188.884** trên bàn thường xuống **14.910.291.680** trên bàn có ô cấm. Số node của bàn có ô cấm là **khoảng 1,69948 × 10¹²** theo độ chính xác trong CSV. Thời gian ghi nhận tương ứng là **51.604,21 giây** và **40.172,30 giây**. Ở N = 15 và N = 18, bàn có ô cấm cũng duyệt ít node hơn nhưng mất nhiều thời gian hơn trong các lượt đo của nhóm.

![So sánh số node của bàn thường và bàn có ô cấm ở N từ 15 đến 20](analysis/requirement_3_node_growth_obstacles_N_15-20.png)

Ở **N = 18**, cả hai thuật toán tìm được **666.090.624 nghiệm**. Algorithm X duyệt **13.855.738.543 node** trong **12.807,69 giây**. Bitmask duyệt **59.365.844.491 node** trong **522,33 giây**. Mỗi node của Algorithm X còn có bước đếm ứng viên và khôi phục các lựa chọn, nên số node và thời gian cần được xem cùng nhau. [CSV bitmask N = 18](results/benchmark_large_18.csv)

## Tiến độ vòng cuối

| Yêu cầu | Tiến độ đến hết tuần 3 |
|---|---|
| 1. Phân tích cây tìm kiếm và hồi quy số node | Có phân tích cho N = 1–14 từ tuần 1. [Báo cáo Requirement 1](analysis/report_requirement_1.md) |
| 2. Mở rộng đến N = 16–20+ | Có kết quả bàn thường N = 16–20 từ tuần 2, dùng để đối chiếu với các lượt đo mới. [Báo cáo Requirement 2](analysis/report_requirement_2%20.md) |
| 3. Tổng quát hóa một biến thể | Đã bổ sung sáu kích thước N = 15–20 cho bàn có ô cấm. CSV, Excel và ảnh số node đã có trên main. |
| 4. So sánh với một kỹ thuật tìm kiếm chính xác | Đã có mã Algorithm X và CSV cho tám kích thước; số nghiệm khớp với bitmask ở cả tám. Cần tổng hợp phần phân tích và tài liệu tham khảo trong báo cáo Requirement 4. |
| 5. Ánh xạ sang bài toán ứng dụng | Cần chọn ứng dụng và mô tả đầu vào, ràng buộc, ý nghĩa của nghiệm. |

## Thành viên và phân công dự kiến tuần 4

| Thành viên | MSSV | Công việc |
|---|---|---|
| Tần Hào Kiệt | 25110031 | Rà soát thông tin máy, cờ biên dịch và số lần lặp của benchmark ở N = 15 và N = 18. Đối chiếu hand-trace, tổng hợp kết quả và viết báo cáo tuần. |
| Trần Thanh Duy | 25110012 | Ánh xạ solver N-Queens sang bài toán bố trí khối trên chip. Cài đặt hàm HPWL và Branch and Bound, chạy kiểm thử, xuất CSV và trình bày hand-trace N = 4. |

## Bài toán và cách giải

- **Requirement 3 — Đối chiếu điều kiện đo.** Nhóm rà soát thời gian chạy của bàn thường và bàn có ô cấm ở N = 15 và N = 18. Khi so sánh, nhóm cần xác định máy chạy, trình biên dịch, cờ biên dịch và số lần lặp của từng lượt đo.
- **Requirement 5 — Ứng dụng bố trí khối trên chip.** Mỗi block được gán một hàng. Solver dùng bitmask để chọn cột, tránh ô cấm và xung đột cột, đường chéo. Với mỗi net, nhóm cộng chiều rộng và chiều cao của hình chữ nhật bao các block để tính HPWL. Branch and Bound bỏ qua nhánh có cận dưới lớn hơn hoặc bằng tổng HPWL tốt nhất đã tìm được. Ràng buộc đường chéo là giả định riêng của mô hình. [Mã nguồn](src/vlsi_placement.cpp)

## Biên dịch và chạy

Từ thư mục gốc của repo, mở PowerShell. Dùng g++ hỗ trợ C++17 để biên dịch chương trình và chạy trong thư mục riêng để giữ CSV gốc của nhóm.

```powershell
New-Item -ItemType Directory -Force vlsi-rerun/work, vlsi-rerun/results | Out-Null
g++ -std=c++17 -O2 src/vlsi_placement.cpp -o vlsi-rerun/work/vlsi.exe
if ($LASTEXITCODE -eq 0) {
    Push-Location vlsi-rerun/work
    try { .\vlsi.exe } finally { Pop-Location }
}
```

Chương trình chạy 15 ca kiểm thử, ghi số liệu vào `vlsi-rerun/results/requirement5_vlsi_results.csv` và ghi từng phương án bố trí vào `vlsi-rerun/results/requirement5_vlsi_report.txt`.

## Báo cáo và kết quả

| Tài liệu | Nội dung |
|---|---|
| [Báo cáo Requirement 5](analysis/requirement5_mapping.md) | Ánh xạ N-Queens sang VLSI Macro Placement, giải thích hàm mục tiêu HPWL, các giả định và giới hạn của mô hình. |
| [Hand-trace N = 4](analysis/minimum_testcase_vlsi_handtrace.md) · [Bảng 17 trạng thái](analysis/small_handtrace.csv) | Theo dõi thứ tự đặt block, các bước quay lui và cách tính HPWL cho hai nghiệm. |
| [CSV kết quả VLSI](results/requirement5_vlsi_results.csv) | So sánh số node và thời gian của duyệt đầy đủ với Branch and Bound trên 15 ca kiểm thử. |
| [CSV bàn thường và ô cấm N = 15–19](results/requirement3_results_15-19.csv) | Bổ sung các cột `Machine`, `Compiler`, `CompilerFlags` và `Repetitions` để đối chiếu điều kiện đo. |

Ở **N = 4**, solver duyệt 17 node và tìm được hai bố trí `[1, 3, 0, 2]` và `[2, 0, 3, 1]`. Cả hai cùng đạt tổng HPWL nhỏ nhất bằng 14.

Ở **N = 14**, Branch and Bound duyệt 5.888.022 node so với 13.187.332 node của duyệt đầy đủ. Thời gian trong CSV lần lượt là 222,421 ms và 74,1059 ms. Với ca này, việc tính cận dưới ở mỗi trạng thái làm tăng chi phí xử lý dù số node đã giảm.

## Tiến độ vòng cuối

| Yêu cầu | Tiến độ đến hết tuần 4 |
|---|---|
| 3. Đối chiếu thời gian của biến thể ô cấm | CSV đã có bốn cột mô tả lượt đo. Cấu hình gốc ở N = 15 và N = 18 còn cần được xác minh trước khi kết luận nguyên nhân chênh lệch. |
| 5. Ánh xạ sang bài toán ứng dụng | Đã có mã nguồn, báo cáo ánh xạ, hand-trace và CSV cho 15 ca kiểm thử. Cả 12 ca có N ≤ 10 đều khớp kiểm tra bằng duyệt hoán vị. |
