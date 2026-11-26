# ĐỀ 23: Hệ thống quản lý căn hộ cho thuê (OOP)

Kho lưu trữ bài tập lớn môn **Lập trình hướng đối tượng (OOP - C++)** cho nhóm **3 thành viên**.

- File đề bài gốc: [DE_23_Quan_ly_can_ho_cho_thue.docx](./DE_23_Quan_ly_can_ho_cho_thue.docx)

---

## 1. Tóm tắt yêu cầu đề bài

Xây dựng phần mềm quản lý căn hộ cho thuê (căn hộ chung cư, căn hộ nội thất, căn hộ cao cấp):

1. **Lớp cơ sở `CanHo`**:
   - Thuộc tính: `maCH`, `tenChu`, `toaNha`, `tang`, `dienTich`, `giaThue`.
   - Phương thức: hàm tạo mặc định, hàm tạo có tham số, hàm tạo sao chép, hàm hủy ảo, hàm thuần ảo tính tiền thuê hàng tháng, hàm nhập, hàm xuất.
2. **Lớp `CanHoChungCu`** (kế thừa `CanHo`):
   - Thuộc tính bổ sung: `phiQL`, `soChoDo`, `phiDo`.
   - Tiền thuê/tháng: `giaThue + dienTich * phiQL + soChoDo * phiDo`.
   - Toán tử: `==` (so sánh mã căn hộ với chuỗi), `!=` (so sánh tòa nhà với chuỗi), `<` (so sánh theo tầng, bằng nhau thì theo diện tích), `>` (so sánh tiền thuê/tháng với số thực).
3. **Lớp `CanHoNoiThat`** (kế thừa `CanHo`):
   - Thuộc tính bổ sung: `mucNoiThat` (1–3), `phiNT`, `loaiNT`.
   - Tiền thuê/tháng: `giaThue + mucNoiThat * phiNT` (nếu `tang >= 20` cộng thêm 5% tiền thuê).
   - Lưu ý: hàm tạo sao chép cần sao chép sâu chuỗi nếu dùng con trỏ `char*`.
4. **Lớp `CanHoCaoCap`** (đa kế thừa `CanHoChungCu` và `CanHoNoiThat`):
   - Khuyến nghị dùng kế thừa ảo (`virtual public CanHo`) để tránh trùng lặp thuộc tính lớp cơ sở.
   - Tiền thuê/tháng: `giaThue + dienTich * phiQL + soChoDo * phiDo + mucNoiThat * phiNT + 1.000.000` (dịch vụ quản gia).
5. **Các khuôn hình hàm (Function Templates)**:
   - Nhập danh sách, hiển thị danh sách, hoán vị 2 phần tử, tìm kiếm theo mã (`==`), đếm căn hộ không thuộc tòa nhà (`!=`), đếm căn hộ có tiền thuê lớn hơn mức cho trước (`>`), tính tổng tiền thuê hàng tháng, sắp xếp theo tầng tăng dần / diện tích (`<`).
6. **Lớp `SanGiaoDichBDS`**:
   - Quản lý mảng động `CanHoChungCu` và sử dụng các khuôn hình hàm ở mục 5 để cài đặt các chức năng thống kê, tìm kiếm, sắp xếp.
7. **Khuôn hình lớp `DanhSach` (`template <typename T> class DanhSach`)**:
   - Dùng mảng động: hàm tạo, hàm tạo sao chép, hàm hủy, thêm cuối danh sách, hiển thị, tính trung bình tiền thuê, tìm phần tử tiền thuê lớn nhất, đếm số lượng theo loại (nhập từ bàn phím), tính tổng tiền thuê theo loại (nhập từ bàn phím), sắp xếp theo diện tích giảm dần.
8. **Chương trình chính (`main`)**:
   - **Phần a**: Menu đầy đủ chức năng cho `SanGiaoDichBDS` với `n` phần tử.
   - **Phần b**: Menu quản lý các loại căn hộ (`CanHoChungCu` / `CanHoNoiThat` / `CanHoCaoCap`) sử dụng khuôn hình lớp `DanhSach`.
9. **Dữ liệu mẫu & Báo cáo**:
   - Tối thiểu **6 đối tượng**, đủ cả 3 loại căn hộ.
   - Lập kế hoạch thực hiện và hoàn thiện báo cáo tổng kết quá trình thực hiện của nhóm.

---

## 2. Cấu trúc nhánh (Branch) & Phân công gợi ý (3 người)

| Nhánh | Người phụ trách | Vai trò / Nội dung đề xuất |
| :--- | :--- | :--- |
| `main` | Cả nhóm (Trưởng nhóm duyệt merge) | **Nhánh chính**: chỉ lưu code đã hoàn thiện, biên dịch chạy ổn định. Không code trực tiếp trên `main`. |
| `thanh-vien-1` | Thành viên 1 | Cài đặt các lớp `CanHo`, `CanHoChungCu`, `CanHoNoiThat`, `CanHoCaoCap` và các toán tử (`==`, `!=`, `<`, `>`). |
| `thanh-vien-2` | Thành viên 2 | Cài đặt các khuôn hình hàm (mục 5), lớp `SanGiaoDichBDS` (mục 6), khuôn hình lớp `DanhSach<T>` (mục 7). |
| `thanh-vien-3` | Thành viên 3 | Xây dựng menu chương trình chính (mục 8a, 8b), dữ liệu mẫu tối thiểu 6 đối tượng đủ 3 loại (mục 9), kiểm thử & báo cáo nhóm. |

---

## 3. Hướng dẫn thao tác với GitHub Desktop

### Bước A: Đưa kho lưu trữ lên GitHub (làm 1 lần bởi người tạo repo)
1. Mở **GitHub Desktop** và chọn kho lưu trữ `DE_23_Quan_ly_can_ho_cho_thue` (nếu chưa thấy: vào **File → Add local repository...** rồi trỏ đến thư mục này).
2. Ở góc trên bên phải (hoặc nút màu xanh giữa màn hình), nhấn **Publish repository**.
   - Đặt tên repo (mặc định `DE_23_Quan_ly_can_ho_cho_thue`).
   - Chọn **Private** (tick *Keep this code private*) nếu chỉ nhóm xem, hoặc bỏ tick nếu muốn công khai.
   - Nhấn **Publish repository**.
3. Đẩy nốt 3 nhánh thành viên lên GitHub:
   - Nhấn vào mục **Current branch** (đang ở `main`) → chọn `thanh-vien-1` → nhấn **Publish branch**.
   - Làm tương tự với `thanh-vien-2` và `thanh-vien-3`.
   - Cuối cùng chuyển **Current branch** về nhánh bạn phụ trách (hoặc `main`).
4. Vào trang repo trên GitHub.com → **Settings → Collaborators → Add people** để mời tài khoản GitHub của 2 thành viên còn lại vào repo.

### Bước B: Hai thành viên còn lại tải code về máy
1. Mở **GitHub Desktop** → **File → Clone repository...**
2. Chọn tab **GitHub.com** (hoặc dán URL repo) → chọn `DE_23_Quan_ly_can_ho_cho_thue` → nhấn **Clone**.
3. Nhấn **Current branch** → chọn đúng nhánh của mình (`thanh-vien-2` hoặc `thanh-vien-3`).

### Bước C: Quy trình code, Commit và Push hằng ngày
1. **Kiểm tra đúng nhánh**: Luôn nhìn **Current branch** ở thanh trên cùng của GitHub Desktop xem đã đúng nhánh của mình chưa.
2. **Cập nhật code mới (nếu có)**: Nhấn **Fetch origin** (nếu hiện *Pull origin* thì nhấn để kéo về).
3. **Làm bài tập lớn**: Viết/chỉnh sửa file code trong thư mục repo (bằng VS Code, Visual Studio, Dev-C++, v.v.).
4. **Commit lên nhánh riêng**:
   - Quay lại GitHub Desktop, kiểm tra các file thay đổi ở cột **Changes** bên trái.
   - Nhập tiêu đề commit vào ô **Summary** (ví dụ: `Hoan thien lop CanHo va CanHoChungCu`).
   - Nhấn **Commit to `<tên-nhánh>`**.
5. **Đẩy code lên GitHub**: Nhấn **Push origin** ở thanh trên cùng.

### Bước D: Hợp nhất (Merge) code hoàn thiện vào `main`
Khi một thành viên làm xong phần việc của mình và kiểm tra chạy ổn:
1. Ở GitHub Desktop, đảm bảo đang ở nhánh của mình và đã **Push origin**.
2. Chọn menu **Branch → Create Pull Request** (hoặc mở repo trên GitHub.com → **Compare & pull request**).
3. Chọn hướng merge: `base: main` ← `compare: thanh-vien-x`.
4. Cả nhóm kiểm tra code → nhấn **Merge pull request** trên GitHub.
5. Sau khi merge xong vào `main`, các thành viên khác về GitHub Desktop:
   - Chuyển sang `main` → **Pull origin** để lấy code mới nhất.
   - Chuyển lại về nhánh của mình (`thanh-vien-x`) → chọn menu **Branch → Update from main** để đồng bộ code từ `main` về nhánh cá nhân, tránh xung đột về sau.
