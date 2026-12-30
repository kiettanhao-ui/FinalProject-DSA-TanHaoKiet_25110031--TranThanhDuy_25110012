# Khai báo sử dụng AI (AI Usage Log) - tuần 1

**Đề tài:** Backtracking Search for the N-Queens Problem  
**Học phần:** Cấu trúc dữ liệu và Giải thuật – DASA240179E_01FIE  
**Nhóm:** Tần Hào Kiệt (25110031) và Trần Thanh Duy (25110012)  
**Công cụ tuần 1:** ChatGPT (6.2 Astra Medium)  
**Phạm vi:** Các trao đổi của Tần Hào Kiệt và Trần Thanh Duy với ChatGPT trong ngày 08–09/12/2026.

## Nhật ký sử dụng

| Ngày | Yêu cầu đặt ra | AI đã hỗ trợ |
|---|---|---|
| 08/12/2026 | Đọc đề, xem repository và chuẩn bị báo cáo tuần 1. | AI đọc mã nguồn ở trên github, biên dịch và chạy lại chương trình có sẵn để kiểm tra các trường hợp nhỏ. AI soạn bản nháp báo cáo, tìm tài liệu tham khảo và đề xuất biến thể ô cấm, phương pháp Dancing Links và ứng dụng tạo câu đố. Các đề xuất này được ghi trong bản nháp để nhóm cân nhắc. |
| 08/12/2026 | Nhận xét và chỉnh trực tiếp báo cáo Requirement 1. | AI tính lại các hệ số hồi quy từ bảng số node, thống nhất ký hiệu số node và thời gian, bổ sung ví dụ cắt tỉa trên bàn 4 × 4 và giải thích giới hạn của mô hình tại N = 14. |
| 09/12/2026 | Dùng bảng tính Excel để trình bày biểu đồ benchmark. | AI đối chiếu 14 dòng dữ liệu và 7 cột trong file Excel Duy cung cấp với CSV, kiểm tra trục log và đường hồi quy, rồi sửa báo cáo để liên kết tới bảng tính và bổ sung công thức Excel để kiểm tra kết quả. |

# Khai báo sử dụng AI (AI Usage Log) - tuần 2

**Công cụ tuần 2:** ChatGPT (6.2 Astra Medium) 

**Phạm vi:** Requirement 2 (chạy solver bitmask với N = 16–20), Requirement 3 (bàn cờ có ô cấm) và tài liệu tuần 2.

## Nhật ký sử dụng

| Ngày | Yêu cầu đặt ra | AI đã hỗ trợ |
|---|---|---|
| 17/12/2026 | Sửa solver để thử bàn cờ có ô cấm và so sánh với bàn thường. | AI gợi ý cấm ô ở cột `(2*r + 1) % N` trên hàng `r` (đếm từ 0), viết mã mẫu để bỏ ô đó khỏi các vị trí được chọn và hướng dẫn xuất CSV cho hai loại bàn. |
| 18/12/2026 | Phân tích kết quả biến thể ô cấm cho Requirement 3. | Từ CSV do nhóm chạy, AI kiểm tra lại số nghiệm và số node, tính mức giảm so với bàn thường, tạo biểu đồ Excel. |
| 18/12/2026 | Bổ sung kết quả N = 20 vào báo cáo Requirement 2. | AI dùng CSV của nhóm để phân tích mức tăng số node và thời gian từ N = 19 lên N = 20, đối chiếu số node ở N = 16–19 với số liệu công bố và cập nhật bản nháp báo cáo cùng biểu đồ Excel. |

# Khai báo sử dụng AI (AI Usage Log) - tuần 3

**Công cụ tuần 3:** ChatGPT (6.2 Astra Medium)

**Phạm vi:** Biến thể ô cấm ở N = 15–20, mô hình tăng trưởng, so sánh bitmask với Algorithm X (requirement 4) và tài liệu tuần 3.

## Nhật ký sử dụng

| Ngày | Yêu cầu đặt ra | AI đã hỗ trợ |
|---|---|---|
| 25/12/2026 | Khớp mô hình tăng trưởng cho bàn thường ở dải N lớn. | AI dùng CSV của nhóm để khớp mô hình trên thang log cho số nghiệm ở N = 16–20 và số node ở N = 16–19. AI đối chiếu với OEIS và so sánh số node dự đoán ở N = 20 với kết quả nhóm đo được. |
| 25/12/2026 | Kiểm tra kết quả Requirement 4 và giải thích sự khác nhau giữa Algorithm X và bitmask. | AI đọc mã Algorithm X của nhóm, biên dịch ở N = 8, 10, 12 để kiểm tra số nghiệm và số node. Từ CSV của hai solver, AI đối chiếu tám kích thước và giúp giải thích vì sao ở N = 18 Algorithm X duyệt ít node hơn nhưng chạy lâu hơn. |

# Khai báo sử dụng AI (AI Usage Log) - tuần 4

**Công cụ tuần 4:** ChatGPT (6.2 Astra Medium)

**Phạm vi:** Ứng dụng VLSI Macro Placement (Requirement 5).

## Nhật ký sử dụng

| Ngày | Yêu cầu đặt ra | AI đã hỗ trợ |
|---|---|---|
| 30/12/2026 | Kiểm tra kết quả VLSI và phần giải thích trong báo cáo Requirement 5. | AI chạy lại 15 ca kiểm thử, đối chiếu kết quả với CSV, kiểm tra 17 trạng thái ở N = 4 và kiểm tra các báo cáo của requirement 5. |
| 30/12/2026 | Rà soát repository và chuẩn bị tài liệu tuần 4. | AI kiểm tra các tệp trên main, đối chiếu các commit sửa trực tiếp để chuẩn bị cho bài báo cáo. |
