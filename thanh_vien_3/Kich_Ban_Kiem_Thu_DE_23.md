# KỊCH BẢN KIỂM THỬ HỆ THỐNG — ĐỀ 23 (QUẢN LÝ CĂN HỘ CHO THUÊ)

**Người phụ trách:** Thành viên 3 (`thanh-vien-3`)  
**Mục tiêu:** Kiểm tra đúng công thức nghiệp vụ, các toán tử nạp chồng, quản lý bộ nhớ động (sao chép sâu), khuôn hình hàm/lớp và toàn bộ luồng menu 8a, 8b.

---

## 1. Dữ liệu mẫu chuẩn (6 đối tượng, đủ 3 loại — Mục 9)

| Mã CH | Loại | Tòa | Tầng | Diện tích | Giá cơ bản | Tham số phụ | Tiền thuê kỳ vọng (VND) |
| :---: | :--- | :---: | :---: | :---: | :---: | :--- | :---: |
| `CC01` | `CanHoChungCu` | `A1` | 8 | 75.5 | 10,000,000 | `phiQL=15000`, `soChoDo=1`, `phiDo=1200000` | **12,332,500** |
| `CC02` | `CanHoChungCu` | `B2` | 8 | 82.0 | 11,000,000 | `phiQL=15000`, `soChoDo=2`, `phiDo=1200000` | **14,630,000** |
| `NT01` | `CanHoNoiThat` | `C1` | 22 | 68.0 | 9,500,000 | `mucNT=3`, `phiNT=1500000`, `"Hien dai"` | **14,700,000** *(+5% vì tầng ≥ 20)* |
| `NT02` | `CanHoNoiThat` | `A1` | 12 | 55.0 | 8,000,000 | `mucNT=2`, `phiNT=1200000`, `"Toi gian"` | **10,400,000** *(không +5%)* |
| `VIP01` | `CanHoCaoCap` | `S1` | 25 | 110.0 | 20,000,000 | `phiQL=20000`, `2*1500000`, `3*2500000`, `"Chau Au"`, `+1000000` | **33,700,000** |
| `VIP02` | `CanHoCaoCap` | `S2` | 18 | 95.0 | 17,500,000 | `phiQL=18000`, `1*1500000`, `2*2000000`, `"Tan co dien"`, `+1000000` | **25,710,000** |

---

## 2. Bộ Test Case Chi Tiết

### A. Kiểm thử Phần 1, 2, 3 (đã có trong `1.cpp` — chạy tự động qua `kiem_thu_tv3_hien_tai.cpp`)

| ID | Nội dung kiểm thử | Đầu vào / Điều kiện | Kết quả kỳ vọng | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| `TC01` | Tiền thuê `CanHoChungCu` | `CC01`, `CC02` | `CC01 = 12,332,500`, `CC02 = 14,630,000` | Tự động hóa |
| `TC02` | Tiền thuê `CanHoNoiThat` biên `tang = 19` | `tang = 19`, `giaThue = 10,000,000`, `muc = 2`, `phi = 1,000,000` | `12,000,000` (không cộng 5%) | Tự động hóa |
| `TC03` | Tiền thuê `CanHoNoiThat` biên `tang = 20` | `tang = 20`, `giaThue = 10,000,000`, `muc = 2`, `phi = 1,000,000` | `12,600,000` (cộng 5%) | Tự động hóa |
| `TC04` | Sao chép sâu `CanHoNoiThat` | `nt2(nt1)`, kiểm tra địa chỉ `getLoaiNT()` và `getMaCH()` khác nhau | Nội dung giống nhau, con trỏ độc lập | Tự động hóa |
| `TC05` | Toán tử `==` và `!=` trên `CanHoChungCu` | `CC01 == "CC01"`, `!(CC01 == "CC02")`, `CC01 != "B2"`, `!(CC01 != "A1")` | Đều trả về `true` | Tự động hóa |
| `TC06` | Toán tử `<` khi cùng tầng vs khác tầng | `CC01` (tầng 8, 75.5m²) vs `CC02` (tầng 8, 82.0m²) vs `CC03` (tầng 9, 50m²) | `CC01 < CC02`, `CC02 < CC03` | Tự động hóa |
| `TC07` | Toán tử `>` so sánh tiền thuê | `CC02 > 14,000,000` và `!(CC01 > 13,000,000)` | Trả về `true` | Tự động hóa |

### B. Kiểm thử Phần 4, 5, 6, 7, 8a, 8b (chạy sau khi TV1 & TV2 merge Phần 4–7)

| ID | Chức năng / Menu | Kịch bản thao tác | Kết quả kỳ vọng | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| `TC08` | Lớp `CanHoCaoCap` (Mục 4) | Tạo `VIP01`, `VIP02`, kiểm tra đa kế thừa không mơ hồ `getMaCH()`, copy constructor | `VIP01 = 33,700,000`, `VIP02 = 25,710,000` | Chờ TV1 (Mục 4) |
| `TC09` | Menu 8a: `SanGiaoDichBDS` | Nhập 3 chung cư (`CC01`, `CC02`, và 1 căn tầng 5), tìm `CC01`, đếm khác tòa `A1`, đếm `> 13,000,000`, tính tổng, sắp xếp | Tìm thấy `CC01`; đếm đúng; tổng khớp; sắp xếp tầng tăng dần (tầng 5 → `CC01` → `CC02`) | Chờ TV2 (Mục 5–6) |
| `TC10` | Menu 8b: Trung bình & Lớn nhất | Nạp 6 đối tượng mẫu → chọn mục 3 & mục 4 | Trung bình = `18,578,750 VND`; Lớn nhất = `VIP01 (33,700,000 VND)` | Chờ TV1 + TV2 |
| `TC11` | Menu 8b: Đếm & Tổng theo loại | Nhập lần lượt `CanHoChungCu`, `CanHoNoiThat`, `CanHoCaoCap` ở mục 5 & 6 | Mỗi loại số lượng `2`; Tổng lần lượt `26,962,500`, `25,100,000`, `59,410,000` | Chờ TV1 + TV2 |
| `TC12` | Menu 8b: Sắp xếp diện tích giảm dần | Chọn mục 7 trên 6 đối tượng mẫu | Thứ tự: `VIP01 (110)` → `VIP02 (95)` → `CC02 (82)` → `CC01 (75.5)` → `NT01 (68)` → `NT02 (55)` | Chờ TV1 + TV2 |
