## Công việc tuần 2 (Tần Hào Kiệt – 25110031, Trần Thanh Duy – 25110012)

- Theo góp ý tuần 1, nhóm đã gộp ba nhánh `edit`, `result_of_requirement_1` và `edit_readme` về `main`. Các liên kết minh chứng dưới đây mở tệp trên `main`. [Báo cáo tuần 1](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/docs/weekly/week1.md)
- **Requirement 2.** Nhóm chạy Bitmask Solver từ N = 16 đến 20. Cả năm số nghiệm khớp với OEIS A000170. Số node khớp với OEIS A319283 ở N = 16–19, là các kích thước có dữ liệu tham chiếu trong dải này. [Mã nguồn](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/src/large_benchmark.cpp) · [Báo cáo và Self-Explanation](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/report_requirement_2%20.md) · [Biểu đồ Excel](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement_2_growth_n20.xlsx)
- **Requirement 3.** Nhóm so sánh bàn thường với bàn có một ô cấm mỗi hàng tại cột `(2*r + 1) % N`, đánh số từ 0. Cả hai dùng cùng solver và cùng đếm một node cho mỗi lần gọi đệ quy. [Mã nguồn](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/src/obstacle_benchmark.cpp) · [Báo cáo và Self-Explanation](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/analysis/report_requirement_3%20.md) · [CSV gốc](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/requirement3_results.csv) · [Bảng tính Excel](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_requirement_3.xlsx)
- Nhóm tổng hợp các phần AI hỗ trợ về code, phân tích và biểu đồ trong [AI_declaration.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/docs/AI_declaration.md).

**Bảng 1. Kết quả Bitmask Solver trên bàn thường**

| N | Số nghiệm | Số node | Thời gian (giây) | CSV |
|---:|---:|---:|---:|---|
| 16 | 14.772.512 | 1.141.190.303 | 12,3894953 | [CSV N = 16](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_16.csv) |
| 17 | 95.815.104 | 8.017.021.932 | 88,4119238 | [CSV N = 17](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_17.csv) |
| 18 | 666.090.624 | 59.365.844.491 | 522,3300337 | [CSV N = 18](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_18.csv) |
| 19 | 4.968.057.848 | 461.939.618.824 | 4.769,842107 | [CSV N = 19](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_19.csv) |
| 20 | 39.029.188.884 | 3.769.977.745.909 | 51.604,21491 | [CSV N = 20](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/main/results/benchmark_large_20.csv) |

Từ N = 19 lên 20, số node tăng 8,16 lần và thời gian đo tăng 10,82 lần. Lượt N = 20 mất khoảng 14 giờ 20 phút 04 giây. Số node ở dòng cuối là số đo của nhóm. [OEIS A319283 – số node](https://oeis.org/A319283) · [OEIS A000170 – số nghiệm](https://oeis.org/A000170)

**Bảng 2. So sánh bàn thường và bàn có ô cấm**

| N | Nghiệm thường | Nghiệm ô cấm | Node thường | Node ô cấm | Giây – thường | Giây – ô cấm |
|---:|---:|---:|---:|---:|---:|---:|
| 8 | 92 | 44 | 2.057 | 1.106 | 0,0000300 | 0,0000151 |
| 10 | 724 | 299 | 35.539 | 18.153 | 0,0005609 | 0,0002609 |
| 12 | 14.200 | 5.239 | 856.189 | 408.964 | 0,0144005 | 0,0050251 |
| 14 | 365.596 | 142.622 | 27.358.553 | 13.187.332 | 0,3595590 | 0,1719860 |

Ở N = 14, ô cấm làm số nghiệm giảm 60,99% và số node giảm 51,80%. Khi một vị trí bị cấm, solver bỏ cả nhánh bắt đầu tại vị trí đó. Thời gian trong bảng là số đo của từng lượt chạy.

## Phân công
Theo phân công tuần 2 trong [README.md](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/blob/edit_readme/README.md)
- **Tần Hào Kiệt (25110031)** chạy và theo dõi lượt N = 20, tổng hợp số liệu, phân tích, giải thích, trình bày kết quả bằng biểu đồ và báo cáo tuần.
- **Trần Thanh Duy (25110012)** chạy benchmark N = 16-19 và chạy benchmark bàn thường và bàn có ô cấm, xuất CSV và đưa mã nguồn, kết quả, báo cáo cùng biểu đồ lên GitHub.

## Repo

[Backtracking Search for the N-Queens Problem](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012)

## Commit tuần 2

- Nhóm đã sửa các liên kết trong `docs/weekly/week1.md` để mở mã nguồn, số liệu benchmark, báo cáo và phần phân công trên `main` theo nhận xét của giáo viên. [9720195](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/97201957b57076227635c89f60753b01dc07213a).
- Thêm chương trình benchmark và bốn CSV cho N = 16–19 [ef4c3bb](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/ef4c3bb6ef333ea1fc91e58cea6ed8d7b1abb4f7), [93589d3](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/93589d3ca6c2b5898a0f9c084ef472b48877d8a4).
- Thêm CSV của lượt N = 20 [46e9279](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/46e9279a5498c86419324960d5717b84a2350efd).
- Thêm báo cáo, ảnh và đưa bảng Excel của requirement 2 vào results [2f20601](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/2f20601660cac61265a2b0c3296fffeabdef56e2), [076df1d](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/076df1ddd432c2e91c8c2b2d0df0686097e0bf53).
- Sửa đường dẫn ảnh trong báo cáo [aa18fc6](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/aa18fc6bac8d9164c16f65f508c028ddeae283d1).
- Thêm solver ô cấm và CSV so sánh hai loại bàn [2693e97](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/2693e977b7aa7f0d2a7c630b65079e0a4ac27114), [636c4e4](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/636c4e4d907b9b3f695c038f7f909bf6e371ee38).
- Thêm ảnh so sánh và báo cáo biến thể [a3649ab](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/a3649ab29fc1058eeb8990fb11879b08184bae5f), [360105c](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/360105c4be4021edad2f331a6b64a8741349c3ed).
- Thêm bảng Excel minh chứng [a5cd71e](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/a5cd71ed906329da1dc6d9f096510bc9eb26c6eb).
- Cập nhật file README, thêm phân công dự kiến tuần 2 và hướng dẫn chạy benchmark [37ac249](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/37ac249ae0bc58def887c9ebacf55ddade222c4f).
- Cập nhật nhật ký sử dụng AI [597a6c](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/597a66c3ada409d6c5f47f83deecf7ef0269b213), [9ce853b](https://github.com/kiettanhao-ui/FinalProject-DSA-TanHaoKiet_25110031--TranThanhDuy_25110012/commit/9ce853b6555b6835139ee94efa38aa04c69c1876).

