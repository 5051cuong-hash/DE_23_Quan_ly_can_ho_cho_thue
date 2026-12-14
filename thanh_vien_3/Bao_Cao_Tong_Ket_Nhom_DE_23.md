# BÁO CÁO TỔNG KẾT BÀI TẬP LỚN
## Môn: Lập trình hướng đối tượng (OOP - C++) — Đề 23: Hệ thống quản lý căn hộ cho thuê

---

## 1. Thông tin chung
- **Tên đề tài:** Đề 23 — Hệ thống quản lý căn hộ cho thuê
- **Kho lưu trữ GitHub:** `https://github.com/5051cuong-hash/DE_23_Quan_ly_can_ho_cho_thue`
- **Danh sách thành viên nhóm:**

| STT | Vai trò | Nhánh Git | Tài khoản GitHub | Họ và tên / MSSV *(điền bổ sung)* | Phần phụ trách |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Thành viên 1 (Nhóm trưởng) | `thanh-vien-1` | `5051cuong-hash` | *(Cập nhật họ tên, MSSV)* | Lớp `CanHo`, `CanHoChungCu`, `CanHoNoiThat`, `CanHoCaoCap` & toán tử |
| 2 | Thành viên 2 | `thanh-vien-2` | *(Cập nhật)* | *(Cập nhật họ tên, MSSV)* | Khuôn hình hàm, `SanGiaoDichBDS`, `DanhSach<T>` |
| 3 | Thành viên 3 | `thanh-vien-3` | `huy006abc` | *(Cập nhật họ tên, MSSV)* | Chương trình chính (`main`, menu 8a & 8b), 6 dữ liệu mẫu, kiểm thử & báo cáo |

---

## 2. Phân tích & Thiết kế hệ thống (OOP)

### 2.1. Sơ đồ phân cấp lớp (Giải quyết bài toán kim cương bằng kế thừa ảo)
```text
                   CanHo (abstract)
                  /                \
   (virtual public)                (virtual public)
                /                    \
         CanHoChungCu            CanHoNoiThat
                \                    /
                 \                  /
                  v                v
                     CanHoCaoCap
```
- `CanHo` dùng con trỏ `char*` cấp phát động cho `maCH`, `tenChu`, `toaNha` nên cài đặt đầy đủ Rule of Three/Four (constructor, copy constructor sao chép sâu, `operator=`, `virtual ~CanHo()`).
- `CanHoChungCu` và `CanHoNoiThat` đều kế thừa ảo (`virtual public CanHo`) để `CanHoCaoCap` chỉ giữ **1 bản sao duy nhất** các thuộc tính cơ sở của `CanHo`.

### 2.2. Công thức tính tiền thuê hàng tháng
| Loại căn hộ | Công thức | Ghi chú |
| :--- | :--- | :--- |
| `CanHoChungCu` | `giaThue + dienTich * phiQL + soChoDo * phiDo` | Cài đặt toán tử `==`, `!=`, `<`, `>` |
| `CanHoNoiThat` | `(giaThue + mucNoiThat * phiNT) * (tang >= 20 ? 1.05 : 1.0)` | Cộng thêm 5% nếu `tang >= 20`; sao chép sâu `loaiNT` |
| `CanHoCaoCap` | `giaThue + dienTich * phiQL + soChoDo * phiDo + mucNoiThat * phiNT + 1.000.000` | Phí dịch vụ quản gia cố định 1.000.000 VND |

### 2.3. Khuôn hình & Quản lý danh sách
- **Mục 5 & 6 (`SanGiaoDichBDS`):** Quản lý mảng động `CanHoChungCu`, gọi các khuôn hình hàm để nhập/xuất, hoán vị, tìm theo mã (`==`), đếm khác tòa nhà (`!=`), đếm tiền thuê lớn hơn ngưỡng (`>`), tính tổng tiền thuê, sắp xếp tăng dần theo tầng (cùng tầng thì theo diện tích, dùng `<`).
- **Mục 7 (`DanhSach<T>`):** Khuôn hình lớp mảng động hỗ trợ thêm cuối, hiển thị, tính trung bình tiền thuê, tìm phần tử tiền thuê lớn nhất, đếm số lượng theo loại, tính tổng tiền thuê theo loại, sắp xếp theo diện tích giảm dần.

---

## 3. Dữ liệu mẫu tối thiểu 6 đối tượng (đủ 3 loại — Mục 9)

| STT | Loại | Mã CH | Chủ hộ | Tòa | Tầng | Diện tích (m²) | Giá cơ bản (VND) | Thông số riêng | Tiền thuê tính tay (VND) |
| :---: | :--- | :---: | :--- | :---: | :---: | :---: | :---: | :--- | :---: |
| 1 | `CanHoChungCu` | `CC01` | Nguyen Van An | `A1` | 8 | 75.5 | 10,000,000 | `phiQL=15,000`, `soChoDo=1`, `phiDo=1,200,000` | **12,332,500** |
| 2 | `CanHoChungCu` | `CC02` | Tran Thi Binh | `B2` | 8 | 82.0 | 11,000,000 | `phiQL=15,000`, `soChoDo=2`, `phiDo=1,200,000` | **14,630,000** |
| 3 | `CanHoNoiThat` | `NT01` | Le Hoang Nam | `C1` | 22 | 68.0 | 9,500,000 | `mucNT=3`, `phiNT=1,500,000`, `"Hien dai"` *(≥ tầng 20: +5%)* | **14,700,000** |
| 4 | `CanHoNoiThat` | `NT02` | Pham Minh Chau | `A1` | 12 | 55.0 | 8,000,000 | `mucNT=2`, `phiNT=1,200,000`, `"Toi gian"` *(< tầng 20)* | **10,400,000** |
| 5 | `CanHoCaoCap` | `VIP01` | Vu Quoc Khanh | `S1` | 25 | 110.0 | 20,000,000 | `phiQL=20,000`, `2*1,500,000`, `mucNT=3`, `2,500,000`, `"Chau Au"`, `+1,000,000` | **33,700,000** |
| 6 | `CanHoCaoCap` | `VIP02` | Doan Thu Ha | `S2` | 18 | 95.0 | 17,500,000 | `phiQL=18,000`, `1*1,500,000`, `mucNT=2`, `2,000,000`, `"Tan co dien"`, `+1,000,000` | **25,710,000** |

- **Tổng tiền thuê theo loại:**
  - Chung cư: `26,962,500 VND` (2 căn)
  - Nội thất: `25,100,000 VND` (2 căn)
  - Cao cấp: `59,410,000 VND` (2 căn)
- **Tổng cả 6 căn:** `111,472,500 VND` — **Trung bình:** `18,578,750 VND` — **Lớn nhất:** `VIP01` (`33,700,000 VND`).

---

## 4. Nhật ký làm việc nhóm trên GitHub & Kết quả kiểm thử

### 4.1. Tiến độ GitHub
- `49e4806`: Khởi tạo repository bài tập lớn OOP Đề 23 (`DE_23_Quan_ly_can_ho_cho_thue.docx`, `README.md`, `.gitignore`).
- `93ec1a6`: Thành viên 1 hoàn thành Phần 1, 2, 3 (`CanHo`, `CanHoChungCu`, `CanHoNoiThat`) trong `1.cpp` và merge vào `main`.
- Nhánh `thanh-vien-3`: Đồng bộ từ `main`, xây dựng bộ tài liệu kế hoạch/báo cáo, kịch bản kiểm thử, khung menu 8a/8b + 6 dữ liệu mẫu (`thanh_vien_3/main_menu_tv3.cpp`), và chương trình kiểm thử tự động phần 1–3 (`thanh_vien_3/kiem_thu_tv3_hien_tai.cpp`).

### 4.2. Tổng hợp kiểm thử
- **Đã kiểm thử (Phần 1, 2, 3 trong `1.cpp`):**
  - Biên dịch bằng `g++ (tdm64-1) 9.2.0` (`-std=c++11 -Wall -Wextra`) không lỗi, không cảnh báo.
  - Chạy kiểm thử đơn vị (`thanh_vien_3/kiem_thu_tv3_hien_tai.cpp`) xác nhận đúng công thức tiền thuê `CanHoChungCu`, `CanHoNoiThat` (biên `tang = 19` và `tang = 20`), sao chép sâu `CanHoNoiThat`, và toàn bộ 4 toán tử `==`, `!=`, `<`, `>`.
- **Chờ kiểm thử sau khi ghép code Phần 4–7:**
  - Lớp `CanHoCaoCap` (TV1 — Phần 4).
  - Khuôn hình hàm, `SanGiaoDichBDS`, `DanhSach<T>` (TV2 — Phần 5, 6, 7).
  - Tích hợp chạy đầy đủ Menu 8a, Menu 8b và dữ liệu mẫu 6 đối tượng trong `main_menu_tv3.cpp` *(bổ sung ảnh chụp màn hình tại đây khi hoàn thành tích hợp)*.

---

## 5. Khó khăn, Bài học kinh nghiệm & Hướng phát triển
- **Làm việc nhóm với Git/GitHub:** Tách nhánh riêng (`thanh-vien-1`, `thanh-vien-2`, `thanh-vien-3`), thống nhất chữ ký lớp trước khi code để hạn chế xung đột khi merge về `main`.
- **Kỹ thuật OOP C++:** Nắm vững đa kế thừa ảo (`virtual public`) tránh mơ hồ thuộc tính lớp gốc, quản lý bộ nhớ động với `char*` (deep copy, destructor ảo) và kết hợp template với đa hình con trỏ cơ sở.
