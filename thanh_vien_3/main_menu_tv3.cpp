// ============================================================================
// THANH VIEN 3 - CHUONG TRINH CHINH (MUC 8a, 8b) & DU LIEU MAU (MUC 9)
// ============================================================================
// Ghi chu tich hop:
// File nay su dung cac lop & khuon hinh do Thanh vien 1 va Thanh vien 2 cai dat:
//   - TV1 (Phan 1-4): CanHo, CanHoChungCu, CanHoNoiThat, CanHoCaoCap
//   - TV2 (Phan 5-7): cac khuon hinh ham, SanGiaoDichBDS, DanhSach<T>
// Khi TV1 va TV2 da merge Phan 4-7 vao `main`, chi can ghep phan include/code
// tuong ung vao dau file (hoac thay main trong file tong hop) va bien dich.
// ============================================================================

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

// Khi bien dich rieng file nay, tu dong nap code cua TV1 (1.cpp) va TV2 (phan_5_6_7.hpp).
// Khi bien dich qua main.cpp o thu muc goc, cac file da duoc include san.
#ifndef DE23_DA_NAP_LOP_CO_SO
#define DE23_KHONG_DUNG_MAIN_TV1
#include "../1.cpp"
#include "../thanh_vien_2/phan_5_6_7.hpp"
#endif

using namespace std;

// Tien ich xoa bo dem nhap khi nguoi dung nhap sai kieu du lieu
void xoaBoDemNhap() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int nhapLuaChon(const string& thongBao) {
    int chon;
    while (true) {
        cout << thongBao;
        if (cin >> chon) {
            xoaBoDemNhap();
            return chon;
        }
        cout << "Lua chon khong hop le, vui long nhap so nguyen!\n";
        xoaBoDemNhap();
    }
}

string nhapChuoiDong(const string& thongBao) {
    cout << thongBao;
    string s;
    getline(cin >> ws, s);
    return s;
}

// ============================================================================
// MUC 9: KHOI TAO DU LIEU MAU TOI THIEU 6 DOI TUONG DU 3 LOAI CAN HO
// ============================================================================
// Nap 6 can ho mau (2 CanHoChungCu, 2 CanHoNoiThat, 2 CanHoCaoCap) vao DanhSach
// Gia su DanhSach<CanHo*> co phuong thuc `themCuoi(CanHo*)`.
template <typename DanhSachCanHo>
void napDuLieuMau6CanHo(DanhSachCanHo& ds) {
    // 1-2. CanHoChungCu (giaThue + dienTich * phiQL + soChoDo * phiDo)
    // CC01: 10,000,000 + 75.5 * 15,000 + 1 * 1,200,000 = 12,332,500 VND
    ds.themCuoi(new CanHoChungCu("CC01", "Nguyen Van An", "A1", 8, 75.5,
                                 10000000, 15000, 1, 1200000));
    // CC02: 11,000,000 + 82.0 * 15,000 + 2 * 1,200,000 = 14,630,000 VND
    ds.themCuoi(new CanHoChungCu("CC02", "Tran Thi Binh", "B2", 8, 82.0,
                                 11000000, 15000, 2, 1200000));

    // 3-4. CanHoNoiThat ((giaThue + mucNoiThat * phiNT) * (tang >= 20 ? 1.05 : 1.0))
    // NT01: (9,500,000 + 3 * 1,500,000) * 1.05 = 14,700,000 VND
    ds.themCuoi(new CanHoNoiThat("NT01", "Le Hoang Nam", "C1", 22, 68.0,
                                 9500000, 3, 1500000, "Hien dai"));
    // NT02: 8,000,000 + 2 * 1,200,000 = 10,400,000 VND
    ds.themCuoi(new CanHoNoiThat("NT02", "Pham Minh Chau", "A1", 12, 55.0,
                                 8000000, 2, 1200000, "Toi gian"));

    // 5-6. CanHoCaoCap (giaThue + dienTich*phiQL + soChoDo*phiDo + mucNT*phiNT + 1,000,000)
    // VIP01: 20,000,000 + 110*20,000 + 2*1,500,000 + 3*2,500,000 + 1,000,000 = 33,700,000 VND
    ds.themCuoi(new CanHoCaoCap("VIP01", "Vu Quoc Khanh", "S1", 25, 110.0,
                                20000000, 20000, 2, 1500000,
                                3, 2500000, "Chau Au"));
    // VIP02: 17,500,000 + 95*18,000 + 1*1,500,000 + 2*2,000,000 + 1,000,000 = 25,710,000 VND
    ds.themCuoi(new CanHoCaoCap("VIP02", "Doan Thu Ha", "S2", 18, 95.0,
                                17500000, 18000, 1, 1500000,
                                2, 2000000, "Tan co dien"));
}

// ============================================================================
// MUC 8a: MENU QUAN LY SAN GIAO DICH BAT DONG SAN (SanGiaoDichBDS)
// ============================================================================
// Quy uoc cac phuong thuc cua SanGiaoDichBDS (do TV2 cai dat):
//   - nhapDanhSach()
//   - xuatDanhSach() const
//   - timTheoMa(const char* ma) const
//   - demKhongThuocToa(const char* toa) const
//   - demTienThueLonHon(double nguong) const
//   - tinhTongTienThue() const
//   - sapXepTangDan()
void chayMenuPhanA() {
    SanGiaoDichBDS san;
    bool daNhap = false;
    int chon;

    do {
        cout << "\n================ MENU 8a: SAN GIAO DICH BDS ================\n";
        cout << "1. Nhap danh sach n can ho chung cu\n";
        cout << "2. Xuat thong tin danh sach can ho\n";
        cout << "3. Tim can ho theo ma (su dung toan tu ==)\n";
        cout << "4. Dem can ho khong thuoc toa nha (su dung toan tu !=)\n";
        cout << "5. Dem can ho co tien thue > muc tien (su dung toan tu >)\n";
        cout << "6. Tinh tong tien thue hang thang cua cac can ho\n";
        cout << "7. Sap xep danh sach tang dan theo tang, dien tich (<)\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "============================================================\n";
        chon = nhapLuaChon("Chon chuc nang (0-7): ");

        if (chon >= 2 && chon <= 7 && !daNhap) {
            cout << "Danh sach chua duoc nhap. Vui long chon muc 1 truoc!\n";
            continue;
        }

        switch (chon) {
            case 1:
                san.nhapDanhSach();
                daNhap = true;
                break;
            case 2:
                san.xuatDanhSach();
                break;
            case 3: {
                string ma = nhapChuoiDong("Nhap ma can ho can tim: ");
                san.timTheoMa(ma.c_str());
                break;
            }
            case 4: {
                string toa = nhapChuoiDong("Nhap ten toa nha can loai tru: ");
                cout << "So can ho khong thuoc toa " << toa << ": "
                     << san.demKhongThuocToa(toa.c_str()) << "\n";
                break;
            }
            case 5: {
                double nguong = 0.0;
                cout << "Nhap muc tien thue nguong (VND): ";
                while (!(cin >> nguong)) {
                    cout << "Gia tri khong hop le, nhap lai: ";
                    xoaBoDemNhap();
                }
                xoaBoDemNhap();
                cout << "So can ho co tien thue > " << fixed << setprecision(0) << nguong << " VND: "
                     << san.demTienThueLonHon(nguong) << "\n";
                break;
            }
            case 6:
                cout << "Tong tien thue hang thang: " << fixed << setprecision(0)
                     << san.tinhTongTienThue() << " VND\n";
                break;
            case 7:
                san.sapXepTangDan();
                cout << "Da sap xep danh sach tang dan theo tang va dien tich!\n";
                san.xuatDanhSach();
                break;
            case 0:
                cout << "Quay lai menu chinh...\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}

// ============================================================================
// MUC 8b: MENU QUAN LY CAC LOAI CAN HO BANG KHUON HINH LOP DanhSach
// ============================================================================
// Quy uoc cac phuong thuc cua DanhSach<CanHo*> (do TV2 cai dat):
//   - themCuoi(CanHo*)
//   - hienThi() const
//   - tinhTrungBinhTienThue() const
//   - timTienThueLonNhat() const
//   - demTheoLoai(const string& loai) const
//   - tongTienThueTheoLoai(const string& loai) const
//   - sapXepDienTichGiamDan()
void themCanHoMoi(DanhSach<CanHo*>& ds) {
    cout << "\n--- CHON LOAI CAN HO CAN THEM ---\n";
    cout << "1. Can ho chung cu (CanHoChungCu)\n";
    cout << "2. Can ho noi that (CanHoNoiThat)\n";
    cout << "3. Can ho cao cap (CanHoCaoCap)\n";
    int loai = nhapLuaChon("Chon loai (1-3): ");

    CanHo* ch = nullptr;
    switch (loai) {
        case 1:
            ch = new CanHoChungCu();
            break;
        case 2:
            ch = new CanHoNoiThat();
            break;
        case 3:
            ch = new CanHoCaoCap();
            break;
        default:
            cout << "Loai can ho khong hop le!\n";
            return;
    }

    ch->nhap();
    ds.themCuoi(ch);
    cout << "Da them can ho vao danh sach!\n";
}

void chayMenuPhanB() {
    DanhSach<CanHo*> ds;
    int chon;

    do {
        cout << "\n========== MENU 8b: QUAN LY DANH SACH CAN HO (TEMPLATE) ==========\n";
        cout << "1. Them can ho (CanHoChungCu / CanHoNoiThat / CanHoCaoCap)\n";
        cout << "2. Hien thi danh sach can ho\n";
        cout << "3. Tinh trung binh tien thue hang thang cua cac can ho\n";
        cout << "4. Tim can ho co tien thue hang thang lon nhat\n";
        cout << "5. Dem so luong can ho theo loai (nhap tu ban phim)\n";
        cout << "6. Tinh tong tien thue hang thang theo loai (nhap tu ban phim)\n";
        cout << "7. Sap xep danh sach can ho theo dien tich giam dan\n";
        cout << "8. Nap du lieu mau (6 doi tuong du 3 loai)\n";
        cout << "0. Thoat menu 8b\n";
        cout << "==================================================================\n";
        chon = nhapLuaChon("Chon chuc nang (0-8): ");

        switch (chon) {
            case 1:
                themCanHoMoi(ds);
                break;
            case 2:
                ds.hienThi();
                break;
            case 3:
                cout << "Trung binh tien thue hang thang: " << fixed << setprecision(0)
                     << ds.tinhTrungBinhTienThue() << " VND\n";
                break;
            case 4: {
                CanHo* maxCH = ds.timTienThueLonNhat();
                if (maxCH != nullptr) {
                    cout << "Can ho co tien thue lon nhat:\n";
                    maxCH->xuat();
                } else {
                    cout << "Danh sach dang rong!\n";
                }
                break;
            }
            case 5: {
                string loai = nhapChuoiDong(
                    "Nhap loai can ho (CanHoChungCu / CanHoNoiThat / CanHoCaoCap): ");
                cout << "So luong can ho loai " << loai << ": "
                     << ds.demTheoLoai(loai) << "\n";
                break;
            }
            case 6: {
                string loai = nhapChuoiDong(
                    "Nhap loai can ho (CanHoChungCu / CanHoNoiThat / CanHoCaoCap): ");
                cout << "Tong tien thue loai " << loai << ": " << fixed << setprecision(0)
                     << ds.tongTienThueTheoLoai(loai) << " VND\n";
                break;
            }
            case 7:
                ds.sapXepDienTichGiamDan();
                cout << "Da sap xep theo dien tich giam dan!\n";
                ds.hienThi();
                break;
            case 8:
                napDuLieuMau6CanHo(ds);
                cout << "Da nap 6 doi tuong mau du 3 loai!\n";
                break;
            case 0:
                cout << "Thoat menu 8b...\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    // Giai phong cac can ho da cap phat dong
    for (int i = 0; i < ds.getSoLuong(); ++i) {
        delete ds[i];
    }
}

// ============================================================================
// CHUONG TRINH CHINH (MAIN)
// ============================================================================
int main() {
    int chon;
    do {
        cout << "\n============= CHUONG TRINH QUAN LY CAN HO CHO THUE (DE 23) =============\n";
        cout << "1. Phan 8a: Quan ly San giao dich BDS (SanGiaoDichBDS)\n";
        cout << "2. Phan 8b: Quan ly da loai can ho (Khuon hinh DanhSach + 6 mau)\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "========================================================================\n";
        chon = nhapLuaChon("Chon phan muon chay (0-2): ");

        switch (chon) {
            case 1:
                chayMenuPhanA();
                break;
            case 2:
                chayMenuPhanB();
                break;
            case 0:
                cout << "Ket thuc chuong trinh. Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
