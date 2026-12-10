# KẾ HOẠCH THỰC HIỆN BÀI TẬP LỚN OOP (C++) — ĐỀ 23

**Đề tài:** Hệ thống quản lý căn hộ cho thuê  
**Kho lưu trữ:** `5051cuong-hash/DE_23_Quan_ly_can_ho_cho_thue`  
**Nhóm thực hiện:** 3 thành viên  

---

## 1. Mục tiêu & Phạm vi yêu cầu (theo đề bài Đề 23)

Xây dựng chương trình C++ hướng đối tượng quản lý 3 loại căn hộ cho thuê (`CanHoChungCu`, `CanHoNoiThat`, `CanHoCaoCap`) với đầy đủ 9 nội dung:
1. Lớp cơ sở trừu tượng `CanHo` (chuỗi động `char*`, hàm tạo, sao chép sâu, hủy ảo, hàm thuần ảo `tinhTienThue()`, `nhap()`, `xuat()`).
2. Lớp `CanHoChungCu` kế thừa `CanHo` và nạp chồng các toán tử `==`, `!=`, `<`, `>`.
3. Lớp `CanHoNoiThat` kế thừa `CanHo` (sao chép sâu `loaiNT`, phụ thu 5% khi `tang >= 20`).
4. Lớp `CanHoCaoCap` đa kế thừa `CanHoChungCu` và `CanHoNoiThat` (dùng kế thừa ảo `virtual public CanHo`).
5. Các khuôn hình hàm (nhập, xuất, hoán vị, tìm theo mã `==`, đếm khác tòa nhà `!=`, đếm tiền thuê `>`, tính tổng, sắp xếp `<`).
6. Lớp `SanGiaoDichBDS` quản lý mảng động `CanHoChungCu` dùng các khuôn hình hàm ở mục 5.
7. Khuôn hình lớp `DanhSach<T>` dùng mảng động với các phương thức quản lý đa hình.
8. Chương trình chính (`main`) gồm menu **Phần a** (`SanGiaoDichBDS`) và menu **Phần b** (`DanhSach<CanHo*>`).
9. Dữ liệu mẫu tối thiểu **6 đối tượng** đủ cả **3 loại** căn hộ và báo cáo tổng kết nhóm.

---

## 2. Phân công nhiệm vụ & Nhánh Git

| Thành viên | Nhánh Git | Phạm vi phụ trách | Trạng thái hiện tại |
| :--- | :--- | :--- | :--- |
| **Thành viên 1** | `thanh-vien-1` | Mục 1, 2, 3, 4 (`CanHo`, `CanHoChungCu`, `CanHoNoiThat`, `CanHoCaoCap`, các toán tử) | Đã hoàn thành Mục 1, 2, 3 trong `1.cpp` (đã merge `main`, commit `93ec1a6`). Còn Mục 4 (`CanHoCaoCap`). |
| **Thành viên 2** | `thanh-vien-2` | Mục 5, 6, 7 (khuôn hình hàm, lớp `SanGiaoDichBDS`, khuôn hình lớp `DanhSach<T>`) | Chờ cập nhật lên nhánh `thanh-vien-2` và PR vào `main`. |
| **Thành viên 3** | `thanh-vien-3` | Mục 8a, 8b (`main`, menu), Mục 9 (dữ liệu mẫu ≥ 6 đối tượng đủ 3 loại), kiểm thử & báo cáo nhóm | Đã chuẩn bị khung menu 8a/8b, dữ liệu mẫu 6 đối tượng, bộ test case, kế hoạch & báo cáo nhóm tại `thanh_vien_3/`. |

---

## 3. Quy ước giao diện (Interface Contract) để ghép code không xung đột

Để Thành viên 3 ghép thẳng menu (8a, 8b) và dữ liệu mẫu (9) sau khi Thành viên 1 & 2 hoàn thiện phần 4–7, nhóm thống nhất các chữ ký lớp/hàm sau:

### 3.1. Lớp `CanHoCaoCap` (Thành viên 1 — Phần 4)
- Kế thừa: `class CanHoCaoCap : public CanHoChungCu, public CanHoNoiThat`
- Hàm tạo tham số:
  ```cpp
  CanHoCaoCap(const char* maCH, const char* tenChu, const char* toaNha,
              int tang, double dienTich, double giaThue,
              double phiQL, int soChoDo, double phiDo,
              int mucNoiThat, double phiNT, const char* loaiNT);
  ```
- Hàm tính tiền thuê (`override`):
  `giaThue + dienTich * phiQL + soChoDo * phiDo + mucNoiThat * phiNT + 1000000.0`
- Cài đặt `nhap()` (gọi `CanHo::nhap()`, `nhapRiengChungCu()`, `nhapRiengNoiThat()`) và `xuat()`.

### 3.2. Lớp `SanGiaoDichBDS` (Thành viên 2 — Phần 6)
- Quản lý mảng động `CanHoChungCu* ds; int n;`
- Các phương thức công khai dùng cho Menu 8a:
  - `void nhapDanhSach();`
  - `void xuatDanhSach() const;`
  - `void timTheoMa(const char* ma) const;`
  - `int demKhongThuocToa(const char* toa) const;`
  - `int demTienThueLonHon(double nguong) const;`
  - `double tinhTongTienThue() const;`
  - `void sapXepTangDan();`

### 3.3. Khuôn hình lớp `DanhSach<T>` (Thành viên 2 — Phần 7)
- Dùng mảng động quản lý các phần tử kiểu `T` (trong phần 8b dùng `DanhSach<CanHo*>` hoặc con trỏ đa hình):
  - `void themCuoi(const T& pt);`
  - `void hienThi() const;`
  - `double tinhTrungBinhTienThue() const;`
  - `T timTienThueLonNhat() const;`
  - `int demTheoLoai(const string& loai) const;`
  - `double tongTienThueTheoLoai(const string& loai) const;`
  - `void sapXepDienTichGiamDan();`

---

## 4. Lộ trình thực hiện & Quy trình GitHub

1. **Giai đoạn 1 — Khởi tạo & Lớp cơ sở:** Khởi tạo repo, cài đặt Mục 1–3 (`CanHo`, `CanHoChungCu`, `CanHoNoiThat`) → Merge vào `main` (**Đã xong**).
2. **Giai đoạn 2 — Đa kế thừa & Khuôn hình:**
   - TV1 hoàn thiện `CanHoCaoCap` (Mục 4) và tạo PR vào `main`.
   - TV2 cập nhật từ `main`, hoàn thiện Mục 5, 6, 7 và tạo PR vào `main`.
   - TV3 chuẩn bị sẵn menu 8a/8b, 6 dữ liệu mẫu, kịch bản test, kế hoạch & báo cáo nhóm trên `thanh-vien-3`.
3. **Giai đoạn 3 — Tích hợp, Kiểm thử & Hoàn thiện báo cáo:**
   - TV3 kéo `main` về `thanh-vien-3` (**Branch → Update from main**), ghép `main_menu_tv3.cpp` với Phần 1–7.
   - Chạy toàn bộ test case trong `Kich_Ban_Kiem_Thu_DE_23.md`, điền kết quả thực tế và ảnh chụp màn hình vào `Bao_Cao_Tong_Ket_Nhom_DE_23.md`.
   - Tạo PR cuối cùng từ `thanh-vien-3` vào `main` để cả nhóm kiểm tra và chốt nộp bài.
