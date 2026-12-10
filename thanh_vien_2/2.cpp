// ============================================================================
// THANH VIEN 2 - CHAY DEMO & KIEM THU TU DONG PHAN 5, 6, 7
// ============================================================================
#include <cmath>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#define main tv1_main
#include "../1.cpp"
#undef main

#include "phan_5_6_7.hpp"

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
    cout << "=== KIEM THU THANH VIEN 2: PHAN 5, 6, 7 ===\n\n";

    // Du lieu chuan cho kiem thu
    CanHoChungCu cc1("CC01", "Nguyen Van An", "A1", 8, 75.5, 10000000, 15000, 1, 1200000);   // 12,332,500
    CanHoChungCu cc2("CC02", "Tran Thi Binh", "B2", 8, 82.0, 11000000, 15000, 2, 1200000);   // 14,630,000
    CanHoChungCu cc3("CC03", "Hoang Van Cuong", "A1", 5, 60.0, 9000000, 15000, 1, 1000000);  // 10,900,000
    CanHoNoiThat nt1("NT01", "Le Hoang Nam", "C1", 22, 68.0, 9500000, 3, 1500000, "Hien dai"); // 14,700,000
    CanHoNoiThat nt2("NT02", "Pham Minh Chau", "A1", 12, 55.0, 8000000, 2, 1200000, "Toi gian"); // 10,400,000

    // ------------------------------------------------------------------------
    // 1. KIEM THU PHAN 5: CAC KHUON HINH HAM
    // ------------------------------------------------------------------------
    cout << "--- [Phan 5] Khuon hinh ham ---\n";
    CanHoChungCu mang[3] = {cc1, cc2, cc3};

    // 5.3. hoanVi
    hoanVi(mang[0], mang[1]);
    kiemTra((mang[0] == "CC02") && (mang[1] == "CC01"),
            "5.3 hoanVi: doi cho CC01 va CC02");
    hoanVi(mang[0], mang[1]);

    // 5.4. timTheoMa (su dung ==)
    kiemTra(timTheoMa(mang, 3, "CC02") == 1 && timTheoMa(mang, 3, "KO_CO") == -1,
            "5.4 timTheoMa: tim thay CC02 tai vi tri 1 va tra ve -1 neu khong co");

    // 5.5. demKhongThuocToa (su dung !=)
    kiemTra(demKhongThuocToa(mang, 3, "A1") == 1 && demKhongThuocToa(mang, 3, "C9") == 3,
            "5.5 demKhongThuocToa: dem dung can ho khong thuoc toa A1 (1) va C9 (3)");

    // 5.6. demTienThueLonHon (su dung >)
    kiemTra(demTienThueLonHon(mang, 3, 12000000.0) == 2 &&
                demTienThueLonHon(mang, 3, 14000000.0) == 1,
            "5.6 demTienThueLonHon: dem dung nguong 12tr (2) va 14tr (1)");

    // 5.7. tinhTongTienThue
    kiemTra(xapXi(tinhTongTienThue(mang, 3), 12332500.0 + 14630000.0 + 10900000.0),
            "5.7 tinhTongTienThue: tong 3 chung cu = 37,862,500");

    // 5.8. sapXepTangDan (su dung <)
    sapXepTangDan(mang, 3);
    kiemTra((mang[0] == "CC03") && (mang[1] == "CC01") && (mang[2] == "CC02"),
            "5.8 sapXepTangDan: thu tu CC03 (tang 5) -> CC01 (tang 8, 75.5) -> CC02 (tang 8, 82.0)");

    // 5.1 & 5.2. nhapDanhSach / hienThiDanhSach voi streambuf gia lap
    {
        istringstream fakeIn(
            "CC99\n"
            "Nguyen Test\n"
            "T1\n"
            "10\n"
            "70\n"
            "9000000\n"
            "10000\n"
            "1\n"
            "500000\n");
        streambuf* oldCin = cin.rdbuf(fakeIn.rdbuf());
        CanHoChungCu nhapThu[1];
        nhapDanhSach(nhapThu, 1);
        cin.rdbuf(oldCin);

        kiemTra((nhapThu[0] == "CC99") && xapXi(nhapThu[0].tinhTienThue(), 10200000.0),
                "5.1 nhapDanhSach: nhap dung CanHoChungCu qua operator>>");

        ostringstream fakeOut;
        streambuf* oldCout = cout.rdbuf(fakeOut.rdbuf());
        hienThiDanhSach(nhapThu, 1);
        cout.rdbuf(oldCout);
        kiemTra(fakeOut.str().find("CC99") != string::npos,
                "5.2 hienThiDanhSach: xuat dung thong tin phan tu");
    }

    // ------------------------------------------------------------------------
    // 2. KIEM THU PHAN 6: LOP SanGiaoDichBDS
    // ------------------------------------------------------------------------
    cout << "\n--- [Phan 6] Lop SanGiaoDichBDS ---\n";
    CanHoChungCu arrInit[3] = {cc1, cc2, cc3};
    SanGiaoDichBDS san(arrInit, 3);

    kiemTra(san.getSoLuong() == 3, "6.1 SanGiaoDichBDS: khoi tao du 3 phan tu");
    kiemTra(san.timViTriTheoMa("CC01") == 0 && san.timViTriTheoMa("XX") == -1,
            "6.2 SanGiaoDichBDS::timTheoMa: tim dung theo ma");
    kiemTra(san.demKhongThuocToa("A1") == 1,
            "6.3 SanGiaoDichBDS::demKhongThuocToa: khong thuoc A1 = 1");
    kiemTra(san.demTienThueLonHon(12000000.0) == 2,
            "6.4 SanGiaoDichBDS::demTienThueLonHon: > 12,000,000 = 2");
    kiemTra(xapXi(san.tinhTongTienThue(), 37862500.0),
            "6.5 SanGiaoDichBDS::tinhTongTienThue: tong = 37,862,500");

    // Kiem tra copy constructor & operator= doc lap bo nho
    SanGiaoDichBDS sanCopy(san);
    san.sapXepTangDan();
    kiemTra((san.getDanhSach()[0] == "CC03") && (sanCopy.getDanhSach()[0] == "CC01"),
            "6.6 SanGiaoDichBDS: sapXepTangDan & sao chep sau doc lap");

    SanGiaoDichBDS sanGan;
    sanGan = san;
    kiemTra(sanGan.getSoLuong() == 3 && (sanGan.getDanhSach()[2] == "CC02"),
            "6.7 SanGiaoDichBDS::operator=: gan sao chep sau dung");

    // ------------------------------------------------------------------------
    // 3. KIEM THU PHAN 7: KHUON HINH LOP DanhSach<T>
    // ------------------------------------------------------------------------
    cout << "\n--- [Phan 7] Khuon hinh lop DanhSach<T> ---\n";
    DanhSach<CanHo*> ds;
    kiemTra(ds.rong() && xapXi(ds.tinhTrungBinhTienThue(), 0.0) &&
                ds.timTienThueLonNhat() == nullptr,
            "7.1 DanhSach<CanHo*>: trang thai rong an toan");

    ds.themCuoi(&cc1); // 12,332,500 | 75.5 m2
    ds.themCuoi(&cc2); // 14,630,000 | 82.0 m2
    ds.themCuoi(&nt1); // 14,700,000 | 68.0 m2
    ds.themCuoi(&nt2); // 10,400,000 | 55.0 m2

    kiemTra(ds.getSoLuong() == 4, "7.2 DanhSach<CanHo*>::themCuoi: du 4 phan tu");

    double tbKyVong = (12332500.0 + 14630000.0 + 14700000.0 + 10400000.0) / 4.0;
    kiemTra(xapXi(ds.tinhTrungBinhTienThue(), tbKyVong),
            "7.3 DanhSach<CanHo*>::tinhTrungBinhTienThue: dung gia tri trung binh");

    CanHo* maxCH = ds.timTienThueLonNhat();
    kiemTra(maxCH != nullptr && strcmp(maxCH->getMaCH(), "NT01") == 0,
            "7.4 DanhSach<CanHo*>::timTienThueLonNhat: tim thay NT01 (14,700,000)");

    kiemTra(ds.demTheoLoai("CanHoChungCu") == 2 &&
                ds.demTheoLoai("CanHoNoiThat") == 2 &&
                ds.demTheoLoai("CanHoCaoCap") == 0,
            "7.5 DanhSach<CanHo*>::demTheoLoai: dung so luong tung loai");

    kiemTra(xapXi(ds.tongTienThueTheoLoai("CanHoChungCu"), 26962500.0) &&
                xapXi(ds.tongTienThueTheoLoai("CanHoNoiThat"), 25100000.0),
            "7.6 DanhSach<CanHo*>::tongTienThueTheoLoai: dung tong tien theo loai");

    DanhSach<CanHo*> dsCopy(ds);
    ds.sapXepDienTichGiamDan();
    kiemTra(strcmp(ds[0]->getMaCH(), "CC02") == 0 &&
                strcmp(ds[1]->getMaCH(), "CC01") == 0 &&
                strcmp(ds[2]->getMaCH(), "NT01") == 0 &&
                strcmp(ds[3]->getMaCH(), "NT02") == 0,
            "7.7 DanhSach<CanHo*>::sapXepDienTichGiamDan: CC02 -> CC01 -> NT01 -> NT02");

    kiemTra(strcmp(dsCopy[0]->getMaCH(), "CC01") == 0,
            "7.8 DanhSach<CanHo*>: copy constructor doc lap khi ban goc sap xep");

    // Kiem tra DanhSach<CanHoChungCu> voi kieu gia tri (khong phai con tro)
    DanhSach<CanHoChungCu> dsGiaTri;
    dsGiaTri.themCuoi(cc3);
    dsGiaTri.themCuoi(cc2);
    dsGiaTri.sapXepDienTichGiamDan();
    kiemTra((dsGiaTri[0] == "CC02") &&
                dsGiaTri.demTheoLoai("CanHoChungCu") == 2 &&
                xapXi(dsGiaTri.tongTienThueTheoLoai("CanHoChungCu"), 25530000.0),
            "7.9 DanhSach<CanHoChungCu>: hoat dong dung voi kieu gia tri");

    cout << "\n=== TONG KET KIEM THU TV2: " << soTestPass << " PASS, "
         << soTestFail << " FAIL ===\n";

    if (soTestFail == 0) {
        cout << "\n--- Hien thi thu DanhSach<CanHo*> sau sap xep dien tich giam dan ---\n";
        ds.hienThi();
    }

    return (soTestFail == 0) ? 0 : 1;
}
