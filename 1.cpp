#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

namespace {

// Cap phat chuoi dong tu const char* (tra ve chuoi rong neu src == nullptr)
char* taoChuoiMoi(const char* src) {
    const char* s = (src != nullptr) ? src : "";
    size_t len = strlen(s);
    char* dest = new char[len + 1];
    memcpy(dest, s, len + 1);
    return dest;
}

// Gan lai gia tri cho con tro char* da cap phat dong, tranh ro ri va tu gan
void ganChuoi(char*& dest, const char* src) {
    if (dest == src) {
        return;
    }
    char* moi = taoChuoiMoi(src);
    delete[] dest;
    dest = moi;
}

// Nhap mot dong tu ban phim va luu vao char* cap phat dong
void nhapChuoi(const char* nhan, char*& dest) {
    cout << nhan;
    string temp;
    getline(cin >> ws, temp);
    ganChuoi(dest, temp.c_str());
}

} // namespace

// ============================================================================
// PHAN 1: LOP CO SO TRUU TUONG CanHo
// ============================================================================
class CanHo {
protected:
    char* maCH;
    char* tenChu;
    char* toaNha;
    int tang;
    double dienTich;
    double giaThue;

public:
    // Ham tao mac dinh
    CanHo()
        : maCH(taoChuoiMoi("")),
          tenChu(taoChuoiMoi("")),
          toaNha(taoChuoiMoi("")),
          tang(1),
          dienTich(0.0),
          giaThue(0.0) {}

    // Ham tao co tham so
    CanHo(const char* maCH,
          const char* tenChu,
          const char* toaNha,
          int tang,
          double dienTich,
          double giaThue)
        : maCH(taoChuoiMoi(maCH)),
          tenChu(taoChuoiMoi(tenChu)),
          toaNha(taoChuoiMoi(toaNha)),
          tang(tang),
          dienTich(dienTich),
          giaThue(giaThue) {}

    // Ham tao sao chep (sao chep sau cac chuoi dong)
    CanHo(const CanHo& other)
        : maCH(taoChuoiMoi(other.maCH)),
          tenChu(taoChuoiMoi(other.tenChu)),
          toaNha(taoChuoiMoi(other.toaNha)),
          tang(other.tang),
          dienTich(other.dienTich),
          giaThue(other.giaThue) {}

    // Toan tu gan
    CanHo& operator=(const CanHo& other) {
        if (this != &other) {
            ganChuoi(maCH, other.maCH);
            ganChuoi(tenChu, other.tenChu);
            ganChuoi(toaNha, other.toaNha);
            tang = other.tang;
            dienTich = other.dienTich;
            giaThue = other.giaThue;
        }
        return *this;
    }

    // Ham huy ao giai phong bo nho dong
    virtual ~CanHo() {
        delete[] maCH;
        delete[] tenChu;
        delete[] toaNha;
    }

    // Ham ao thuan tuy tinh tien thue hang thang
    virtual double tinhTienThue() const = 0;

    // Nhap thong tin co ban cua can ho
    virtual void nhap() {
        nhapChuoi("Nhap ma can ho: ", maCH);
        nhapChuoi("Nhap ten chu ho: ", tenChu);
        nhapChuoi("Nhap ten toa nha: ", toaNha);
        cout << "Nhap so tang: ";
        cin >> tang;
        cout << "Nhap dien tich (m2): ";
        cin >> dienTich;
        cout << "Nhap gia thue co ban (VND): ";
        cin >> giaThue;
    }

    // Xuat thong tin co ban cua can ho
    virtual void xuat() const {
        cout << "Ma CH: " << maCH
             << " | Chu ho: " << tenChu
             << " | Toa: " << toaNha
             << " | Tang: " << tang
             << " | Dien tich: " << fixed << setprecision(1) << dienTich << " m2"
             << " | Gia co ban: " << fixed << setprecision(0) << giaThue << " VND";
    }

    const char* getMaCH() const { return maCH; }
    const char* getTenChu() const { return tenChu; }
    const char* getToaNha() const { return toaNha; }
    int getTang() const { return tang; }
    double getDienTich() const { return dienTich; }
    double getGiaThue() const { return giaThue; }
};

// ============================================================================
// PHAN 2: LOP CanHoChungCu (Ke thua ao CanHo de ho tro da ke thua o Phan 4)
// ============================================================================
class CanHoChungCu : virtual public CanHo {
protected:
    double phiQL;
    int soChoDo;
    double phiDo;

    void nhapRiengChungCu() {
        cout << "Nhap phi quan ly (VND/m2): ";
        cin >> phiQL;
        cout << "Nhap so cho do xe: ";
        cin >> soChoDo;
        cout << "Nhap phi do xe (VND/cho): ";
        cin >> phiDo;
    }

    void xuatRiengChungCu() const {
        cout << " | Phi QL: " << fixed << setprecision(0) << phiQL << " VND/m2"
             << " | So cho do: " << soChoDo
             << " | Phi do: " << fixed << setprecision(0) << phiDo << " VND";
    }

public:
    CanHoChungCu() : CanHo(), phiQL(0.0), soChoDo(0), phiDo(0.0) {}

    CanHoChungCu(const char* maCH,
                 const char* tenChu,
                 const char* toaNha,
                 int tang,
                 double dienTich,
                 double giaThue,
                 double phiQL,
                 int soChoDo,
                 double phiDo)
        : CanHo(maCH, tenChu, toaNha, tang, dienTich, giaThue),
          phiQL(phiQL),
          soChoDo(soChoDo),
          phiDo(phiDo) {}

    CanHoChungCu(const CanHoChungCu& other)
        : CanHo(other),
          phiQL(other.phiQL),
          soChoDo(other.soChoDo),
          phiDo(other.phiDo) {}

    CanHoChungCu& operator=(const CanHoChungCu& other) {
        if (this != &other) {
            CanHo::operator=(other);
            phiQL = other.phiQL;
            soChoDo = other.soChoDo;
            phiDo = other.phiDo;
        }
        return *this;
    }

    ~CanHoChungCu() override = default;

    // Tien thue = giaThue + dienTich * phiQL + soChoDo * phiDo
    double tinhTienThue() const override {
        return giaThue + dienTich * phiQL + soChoDo * phiDo;
    }

    void nhap() override {
        CanHo::nhap();
        nhapRiengChungCu();
    }

    void xuat() const override {
        cout << "[Chung cu] ";
        CanHo::xuat();
        xuatRiengChungCu();
        cout << " | Tong thue: " << fixed << setprecision(0) << tinhTienThue() << " VND\n";
    }

    // Toan tu == so sanh ma can ho voi chuoi
    bool operator==(const char* ma) const {
        return ma != nullptr && strcmp(maCH, ma) == 0;
    }

    bool operator==(const string& ma) const {
        return strcmp(maCH, ma.c_str()) == 0;
    }

    // Toan tu != so sanh toa nha voi chuoi
    bool operator!=(const char* toa) const {
        return toa == nullptr || strcmp(toaNha, toa) != 0;
    }

    bool operator!=(const string& toa) const {
        return strcmp(toaNha, toa.c_str()) != 0;
    }

    // Toan tu < sap xep tang dan theo tang, neu bang thi theo dien tich
    bool operator<(const CanHoChungCu& other) const {
        if (tang != other.tang) {
            return tang < other.tang;
        }
        return dienTich < other.dienTich;
    }

    // Toan tu > so sanh tien thue hang thang voi mot so thuc
    bool operator>(double nguongTienThue) const {
        return tinhTienThue() > nguongTienThue;
    }

    friend istream& operator>>(istream& is, CanHoChungCu& ch) {
        (void)is;
        ch.nhap();
        return cin;
    }

    friend ostream& operator<<(ostream& os, const CanHoChungCu& ch) {
        (void)os;
        ch.xuat();
        return cout;
    }

    double getPhiQL() const { return phiQL; }
    int getSoChoDo() const { return soChoDo; }
    double getPhiDo() const { return phiDo; }
};

// ============================================================================
// PHAN 3: LOP CanHoNoiThat (Ke thua ao CanHo de ho tro da ke thua o Phan 4)
// ============================================================================
class CanHoNoiThat : virtual public CanHo {
protected:
    int mucNoiThat; // 1: co ban, 2: kha, 3: cao cap
    double phiNT;
    char* loaiNT;

    void nhapRiengNoiThat() {
        do {
            cout << "Nhap muc noi that (1: co ban, 2: kha, 3: cao cap): ";
            cin >> mucNoiThat;
            if (mucNoiThat < 1 || mucNoiThat > 3) {
                cout << "Gia tri khong hop le, vui long nhap tu 1 den 3.\n";
            }
        } while (mucNoiThat < 1 || mucNoiThat > 3);

        cout << "Nhap phi noi that moi muc (VND): ";
        cin >> phiNT;
        nhapChuoi("Nhap loai noi that: ", loaiNT);
    }

    void xuatRiengNoiThat() const {
        cout << " | Muc NT: " << mucNoiThat
             << " | Phi NT: " << fixed << setprecision(0) << phiNT << " VND"
             << " | Loai NT: " << loaiNT;
    }

public:
    CanHoNoiThat()
        : CanHo(), mucNoiThat(1), phiNT(0.0), loaiNT(taoChuoiMoi("")) {}

    CanHoNoiThat(const char* maCH,
                 const char* tenChu,
                 const char* toaNha,
                 int tang,
                 double dienTich,
                 double giaThue,
                 int mucNoiThat,
                 double phiNT,
                 const char* loaiNT)
        : CanHo(maCH, tenChu, toaNha, tang, dienTich, giaThue),
          mucNoiThat(mucNoiThat),
          phiNT(phiNT),
          loaiNT(taoChuoiMoi(loaiNT)) {}

    // Ham tao sao chep (sao chep chuoi loaiNT)
    CanHoNoiThat(const CanHoNoiThat& other)
        : CanHo(other),
          mucNoiThat(other.mucNoiThat),
          phiNT(other.phiNT),
          loaiNT(taoChuoiMoi(other.loaiNT)) {}

    CanHoNoiThat& operator=(const CanHoNoiThat& other) {
        if (this != &other) {
            CanHo::operator=(other);
            mucNoiThat = other.mucNoiThat;
            phiNT = other.phiNT;
            ganChuoi(loaiNT, other.loaiNT);
        }
        return *this;
    }

    // Ham huy giai phong bo nho chuoi loaiNT
    ~CanHoNoiThat() override {
        delete[] loaiNT;
    }

    // Tien thue = giaThue + mucNoiThat * phiNT (tang >= 20 cong them 5%)
    double tinhTienThue() const override {
        double tong = giaThue + mucNoiThat * phiNT;
        if (tang >= 20) {
            tong *= 1.05;
        }
        return tong;
    }

    void nhap() override {
        CanHo::nhap();
        nhapRiengNoiThat();
    }

    void xuat() const override {
        cout << "[Noi that] ";
        CanHo::xuat();
        xuatRiengNoiThat();
        cout << " | Tong thue: " << fixed << setprecision(0) << tinhTienThue() << " VND\n";
    }

    int getMucNoiThat() const { return mucNoiThat; }
    double getPhiNT() const { return phiNT; }
    const char* getLoaiNT() const { return loaiNT; }
};

// ============================================================================
// PHAN 4: LOP CanHoCaoCap (Da ke thua CanHoChungCu va CanHoNoiThat)
// ============================================================================
class CanHoCaoCap : public CanHoChungCu, public CanHoNoiThat {
public:
    static constexpr double PHI_DICH_VU_QUAN_GIA = 1000000.0;

    CanHoCaoCap() : CanHo(), CanHoChungCu(), CanHoNoiThat() {}

    CanHoCaoCap(const char* maCH,
                const char* tenChu,
                const char* toaNha,
                int tang,
                double dienTich,
                double giaThue,
                double phiQL,
                int soChoDo,
                double phiDo,
                int mucNoiThat,
                double phiNT,
                const char* loaiNT)
        : CanHo(maCH, tenChu, toaNha, tang, dienTich, giaThue),
          CanHoChungCu(maCH, tenChu, toaNha, tang, dienTich, giaThue, phiQL, soChoDo, phiDo),
          CanHoNoiThat(maCH, tenChu, toaNha, tang, dienTich, giaThue, mucNoiThat, phiNT, loaiNT) {}

    CanHoCaoCap(const CanHoCaoCap& other)
        : CanHo(other), CanHoChungCu(other), CanHoNoiThat(other) {}

    CanHoCaoCap& operator=(const CanHoCaoCap& other) {
        if (this != &other) {
            CanHo::operator=(other);
            phiQL = other.phiQL;
            soChoDo = other.soChoDo;
            phiDo = other.phiDo;
            mucNoiThat = other.mucNoiThat;
            phiNT = other.phiNT;
            ganChuoi(loaiNT, other.loaiNT);
        }
        return *this;
    }

    ~CanHoCaoCap() override = default;

    // Tien thue = giaThue + dienTich*phiQL + soChoDo*phiDo + mucNoiThat*phiNT + 1,000,000
    double tinhTienThue() const override {
        return giaThue + dienTich * phiQL + soChoDo * phiDo +
               mucNoiThat * phiNT + PHI_DICH_VU_QUAN_GIA;
    }

    void nhap() override {
        CanHo::nhap();
        nhapRiengChungCu();
        nhapRiengNoiThat();
    }

    void xuat() const override {
        cout << "[Cao cap] ";
        CanHo::xuat();
        xuatRiengChungCu();
        xuatRiengNoiThat();
        cout << " | Phi quan gia: " << fixed << setprecision(0) << PHI_DICH_VU_QUAN_GIA << " VND"
             << " | Tong thue: " << fixed << setprecision(0) << tinhTienThue() << " VND\n";
    }
};

// ============================================================================
// KIEM THU NHANH PHAN 1, 2, 3, 4
// (Bi vo hieu hoa khi ghep vao chuong trinh tong hop qua DE23_KHONG_DUNG_MAIN_TV1)
// ============================================================================
#ifndef DE23_KHONG_DUNG_MAIN_TV1
int main() {
    CanHoChungCu cc1("CC01", "Nguyen Van An", "A1", 8, 75.5, 10000000, 15000, 1, 1200000);
    CanHoChungCu cc2("CC02", "Tran Thi Binh", "B2", 8, 82.0, 11000000, 15000, 2, 1200000);
    CanHoNoiThat nt1("NT01", "Le Hoang Nam", "C1", 22, 68.0, 9500000, 3, 1500000, "Hien dai");
    CanHoNoiThat nt2(nt1); // Kiem tra ham tao sao chep sau

    CanHo* ds[] = {&cc1, &cc2, &nt1, &nt2};
    cout << "=== DANH SACH KIEM THU PHAN 1, 2, 3 ===\n";
    for (CanHo* ch : ds) {
        ch->xuat();
    }

    cout << "\n=== KIEM TRA TOAN TU CanHoChungCu ===\n";
    cout << "cc1 == \"CC01\": " << (cc1 == "CC01" ? "Dung" : "Sai") << "\n";
    cout << "cc1 != \"B2\": " << (cc1 != "B2" ? "Dung" : "Sai") << "\n";
    cout << "cc1 < cc2: " << (cc1 < cc2 ? "Dung" : "Sai") << "\n";
    cout << "cc2 > 14000000: " << (cc2 > 14000000.0 ? "Dung" : "Sai") << "\n";

    cout << "\n=== KIEM TRA PHAN 4: CanHoCaoCap ===\n";
    CanHoCaoCap vip1("VIP01", "Vu Quoc Khanh", "S1", 25, 110.0, 20000000,
                     20000, 2, 1500000, 3, 2500000, "Chau Au");
    CanHoCaoCap vip2(vip1);
    vip1.xuat();
    vip2.xuat();

    return 0;
}
#endif // DE23_KHONG_DUNG_MAIN_TV1
