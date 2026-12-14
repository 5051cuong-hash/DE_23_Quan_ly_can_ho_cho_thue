// ============================================================================
// THANH VIEN 3 - CHUONG TRINH KIEM THU TU DONG PHAN 1, 2, 3 (KHONG SUA 1.cpp)
// ============================================================================
#include <cmath>
#include <cstring>
#include <iostream>

#define main tv1_main
#include "../1.cpp"
#undef main

using namespace std;

namespace {

int soTestPass = 0;
int soTestFail = 0;

void kiemTra(bool dieuKien, const char* tenTest) {
    if (dieuKien) {
        ++soTestPass;
        cout << "[PASS] " << tenTest << "\n";
    } else {
        ++soTestFail;
        cout << "[FAIL] " << tenTest << "\n";
    }
}

bool xapXi(double a, double b, double eps = 1e-6) {
    return fabs(a - b) <= eps;
}

} // namespace

int main() {
    cout << "=== BAT DAU KIEM THU PHAN 1, 2, 3 (TV3) ===\n";

    // TC01: Cong thuc tinh tien thue CanHoChungCu
    CanHoChungCu cc1("CC01", "Nguyen Van An", "A1", 8, 75.5, 10000000, 15000, 1, 1200000);
    CanHoChungCu cc2("CC02", "Tran Thi Binh", "B2", 8, 82.0, 11000000, 15000, 2, 1200000);
    CanHoChungCu cc3("CC03", "Hoang Van Cuong", "A1", 9, 50.0, 9000000, 15000, 1, 1000000);
    kiemTra(xapXi(cc1.tinhTienThue(), 12332500.0), "TC01a: CanHoChungCu CC01 = 12,332,500");
    kiemTra(xapXi(cc2.tinhTienThue(), 14630000.0), "TC01b: CanHoChungCu CC02 = 14,630,000");

    // TC02 & TC03: Bien tang 19 vs tang 20 cua CanHoNoiThat
    CanHoNoiThat nt19("NT19", "Le Thi D", "C1", 19, 60.0, 10000000, 2, 1000000, "Toi gian");
    CanHoNoiThat nt20("NT20", "Le Thi E", "C1", 20, 60.0, 10000000, 2, 1000000, "Toi gian");
    CanHoNoiThat nt01("NT01", "Le Hoang Nam", "C1", 22, 68.0, 9500000, 3, 1500000, "Hien dai");
    CanHoNoiThat nt02("NT02", "Pham Minh Chau", "A1", 12, 55.0, 8000000, 2, 1200000, "Toi gian");
    kiemTra(xapXi(nt19.tinhTienThue(), 12000000.0), "TC02: CanHoNoiThat tang 19 khong +5% (12,000,000)");
    kiemTra(xapXi(nt20.tinhTienThue(), 12600000.0), "TC03a: CanHoNoiThat tang 20 cong 5% (12,600,000)");
    kiemTra(xapXi(nt01.tinhTienThue(), 14700000.0), "TC03b: CanHoNoiThat NT01 tang 22 (14,700,000)");
    kiemTra(xapXi(nt02.tinhTienThue(), 10400000.0), "TC03c: CanHoNoiThat NT02 tang 12 (10,400,000)");

    // TC04: Ham tao sao chep sau (deep copy) CanHoNoiThat
    CanHoNoiThat ntCopy(nt01);
    kiemTra(strcmp(ntCopy.getLoaiNT(), nt01.getLoaiNT()) == 0 &&
                ntCopy.getLoaiNT() != nt01.getLoaiNT(),
            "TC04a: Sao chep sau con tro loaiNT doc lap");
    kiemTra(strcmp(ntCopy.getMaCH(), nt01.getMaCH()) == 0 &&
                ntCopy.getMaCH() != nt01.getMaCH(),
            "TC04b: Sao chep sau con tro maCH doc lap");

    // TC05: Toan tu == va !=
    kiemTra((cc1 == "CC01") && !(cc1 == "CC02"), "TC05a: Toan tu == so sanh maCH");
    kiemTra((cc1 != "B2") && !(cc1 != "A1"), "TC05b: Toan tu != so sanh toaNha");

    // TC06: Toan tu < (cung tang so dien tich, khac tang so tang)
    kiemTra((cc1 < cc2) && !(cc2 < cc1), "TC06a: Toan tu < cung tang 8 (75.5 < 82.0)");
    kiemTra((cc2 < cc3) && !(cc3 < cc2), "TC06b: Toan tu < khac tang (8 < 9 du dien tich 82 > 50)");

    // TC07: Toan tu > so sanh tien thue voi so thuc
    kiemTra((cc2 > 14000000.0) && !(cc1 > 13000000.0), "TC07: Toan tu > so sanh tien thue");

    cout << "\nKET QUA: " << soTestPass << " PASS, " << soTestFail << " FAIL\n";
    return (soTestFail == 0) ? 0 : 1;
}
