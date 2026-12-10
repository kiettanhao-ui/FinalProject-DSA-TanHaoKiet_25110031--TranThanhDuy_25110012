## Công việc tuần 1 (Tần Hào Kiệt – 25110031, Trần Thanh Duy – 25110012)

- Từ hai file mã nguồn của vòng trước, nhóm tiếp tục phát triển chương trình giải N-Queens bằng plain backtracking và bitmask trong [nqueen_new_version.cpp](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit/src/nqueen_new_version.cpp), cùng chương trình đo hiệu năng [benchmark_runner_new_version.cpp](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit/src/benchmark_runner_new_version.cpp).
- Nhóm so sánh hai solver với N từ 1 đến 14. Với N = 14, cả hai tìm được 365.596 nghiệm và duyệt 27.358.553 node. Số liệu từng kích thước nằm trong [benchmark_final.csv](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/result_of_requirement_1/results/benchmark_final.csv).
- Nhóm dùng biểu đồ trong [benchmark_final.xlsx](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/result_of_requirement_1/results/benchmark_final.xlsx) để khảo sát tốc độ tăng số node theo N. Phần giải thích cây tìm kiếm, cách cắt tỉa và kết quả hồi quy nằm trong [report_requirement_1.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit/analysis/report_requirement_1.md).
- Phần khai báo sử dụng AI được lưu tại [AI_declaration.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit/docs/AI_declaration.md).

## Phân công

Theo phân công tuần 1 trong [README.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit_readme/README.md):

- **Tần Hào Kiệt (25110031):** Phân tích cây tìm kiếm, giải thích cách cắt tỉa, trình bày kết quả hồi quy và viết báo cáo Requirement 1.
- **Trần Thanh Duy (25110012):** Kiểm tra hai solver, chạy benchmark, đối chiếu số nghiệm và số node, vẽ biểu đồ Excel từ dữ liệu CSV.

## Repo

[Backtracking Search for the N-Queens Problem](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012)

## Commit tuần 1

- Thêm hai file C++ phiên bản mới cho solver và benchmark [32f3356](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/32f33563833f20399e9152a3692d847c258103ff).
- Thêm hình biểu đồ node_growth.png [2782c8a](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/2782c8a54ef37f8b198784e1815e46dc2cf70f0a).
- Thêm báo cáo Requirement 1 [c7d205a](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/c7d205a7a94be454f9e77bc4afee7127a46b5cb6).
- Thêm khai báo sử dụng AI [b42634e](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/b42634e0375b43f735fc23e20bff92551dcf2d01).
- Sửa file README cho xem chi tiết về phân công và cách chạy chương trình [f789eef](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/f789eef8c32cbc696fbc307a41b8560fdafa502b)
- Thêm phần số liệu và đồ thị [19eefd8](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/19eefd8193b871edfbec5b1105c1e3f43f85ac20)                                          
