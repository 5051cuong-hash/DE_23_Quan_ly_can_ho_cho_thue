// ============================================================================
// DE 23: HE THONG QUAN LY CAN HO CHO THUE (OOP - C++)
// FILE DOC LAP TONG HOP DAY DU PHAN 1 - PHAN 9
// ============================================================================
// Gom day du noi dung cua 3 thanh vien trong 1 file duy nhat:
//   - Phan 1: Lop co so truu tuong CanHo
//   - Phan 2: Lop CanHoChungCu (ke thua ao CanHo) + toan tu ==, !=, <, >
//   - Phan 3: Lop CanHoNoiThat (ke thua ao CanHo)
//   - Phan 4: Lop CanHoCaoCap (da ke thua CanHoChungCu & CanHoNoiThat)
//   - Phan 5: Cac khuon hinh ham (Function Templates)
//   - Phan 6: Lop SanGiaoDichBDS
//   - Phan 7: Khuon hinh lop DanhSach<T>
//   - Phan 8a, 8b: Menu chuong trinh chinh (main)
//   - Phan 9: Du lieu mau toi thieu 6 doi tuong du 3 loai can ho
//
// Lenh bien dich:
//   g++ -std=c++11 -Wall -Wextra final.cpp -o final
// ============================================================================

#include <cctype>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <typeinfo>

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
// TIEN ICH HO TRO KHUON HINH (TV2)
// ============================================================================
namespace tv2_detail {

using std::cout;
using std::false_type;
using std::fixed;
using std::is_pointer;
using std::setprecision;
using std::string;
using std::true_type;

inline string rutGonChuThuong(const string& s) {
    string kq;
    kq.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (!std::isspace(c) && c != '_') {
            kq.push_back(static_cast<char>(std::tolower(c)));
        }
    }
    return kq;
}

inline string chuanHoaTenLopTypeInfo(const char* rawName) {
    if (rawName == nullptr) {
        return "";
    }
    string s(rawName);
    if (s.compare(0, 6, "class ") == 0) {
        s.erase(0, 6);
    } else if (s.compare(0, 7, "struct ") == 0) {
        s.erase(0, 7);
    }
    while (!s.empty() && std::isdigit(static_cast<unsigned char>(s[0]))) {
        s.erase(0, 1);
    }
    return rutGonChuThuong(s);
}

inline string chuanHoaLoaiCanHo(const string& loai) {
    string norm = rutGonChuThuong(loai);
    if (norm == "chungcu" || norm == "canhochungcu") {
        return "canhochungcu";
    }
    if (norm == "noithat" || norm == "canhonoithat") {
        return "canhonoithat";
    }
    if (norm == "caocap" || norm == "canhocaocap") {
        return "canhocaocap";
    }
    return norm;
}

template <typename T>
inline bool phanTuHopLe(const T&, false_type) {
    return true;
}

template <typename T>
inline bool phanTuHopLe(const T& pt, true_type) {
    return pt != nullptr;
}

template <typename T>
inline void xuatPhanTu(const T& pt, int stt, false_type) {
    cout << stt << ". " << pt;
}

template <typename T>
inline void xuatPhanTu(const T& pt, int stt, true_type) {
    cout << stt << ". ";
    if (pt != nullptr) {
        pt->xuat();
    } else {
        cout << "[Trong]\n";
    }
}

template <typename T>
inline double layTienThue(const T& pt, false_type) {
    return pt.tinhTienThue();
}

template <typename T>
inline double layTienThue(const T& pt, true_type) {
    return (pt != nullptr) ? pt->tinhTienThue() : 0.0;
}

template <typename T>
inline double layDienTich(const T& pt, false_type) {
    return pt.getDienTich();
}

template <typename T>
inline double layDienTich(const T& pt, true_type) {
    return (pt != nullptr) ? pt->getDienTich() : 0.0;
}

template <typename T>
inline string layTenLopDong(const T& pt, false_type) {
    return chuanHoaTenLopTypeInfo(typeid(pt).name());
}

template <typename T>
inline string layTenLopDong(const T& pt, true_type) {
    if (pt == nullptr) {
        return "";
    }
    return chuanHoaTenLopTypeInfo(typeid(*pt).name());
}

} // namespace tv2_detail

// ============================================================================
// PHAN 5: CAC KHUON HINH HAM (FUNCTION TEMPLATES)
// ============================================================================

// 5.1. Ham nhap danh sach phan tu
template <typename T>
void nhapDanhSach(T* ds, int n) {
    if (ds == nullptr || n <= 0) {
        return;
    }
    for (int i = 0; i < n; ++i) {
        std::cout << "\n--- Nhap thong tin phan tu thu " << (i + 1) << " ---\n";
        std::cin >> ds[i];
    }
}

// 5.2. Ham hien thi danh sach phan tu
template <typename T>
void hienThiDanhSach(const T* ds, int n) {
    if (ds == nullptr || n <= 0) {
        std::cout << "Danh sach rong!\n";
        return;
    }
    for (int i = 0; i < n; ++i) {
        tv2_detail::xuatPhanTu(ds[i], i + 1, std::is_pointer<T>());
    }
}

// 5.3. Ham hoan vi hai phan tu
template <typename T>
void hoanVi(T& a, T& b) {
    T tam = a;
    a = b;
    b = tam;
}

// 5.4. Ham tim kiem phan tu theo ma da nhap (su dung toan tu ==)
template <typename T, typename Key>
int timTheoMa(const T* ds, int n, const Key& ma) {
    if (ds == nullptr || n <= 0) {
        return -1;
    }
    for (int i = 0; i < n; ++i) {
        if (ds[i] == ma) {
            return i;
        }
    }
    return -1;
}

// 5.5. Dem can ho khong thuoc toa nha da nhap (su dung toan tu !=)
template <typename T, typename Key>
int demKhongThuocToa(const T* ds, int n, const Key& toa) {
    if (ds == nullptr || n <= 0) {
        return 0;
    }
    int dem = 0;
    for (int i = 0; i < n; ++i) {
        if (ds[i] != toa) {
            ++dem;
        }
    }
    return dem;
}

// 5.6. Dem can ho co tien thue hang thang lon hon muc cho truoc (su dung toan tu >)
template <typename T>
int demTienThueLonHon(const T* ds, int n, double nguong) {
    if (ds == nullptr || n <= 0) {
        return 0;
    }
    int dem = 0;
    for (int i = 0; i < n; ++i) {
        if (ds[i] > nguong) {
            ++dem;
        }
    }
    return dem;
}

// 5.7. Tinh tong tien thue hang thang cua cac can ho
template <typename T>
double tinhTongTienThue(const T* ds, int n) {
    if (ds == nullptr || n <= 0) {
        return 0.0;
    }
    double tong = 0.0;
    for (int i = 0; i < n; ++i) {
        tong += tv2_detail::layTienThue(ds[i], std::is_pointer<T>());
    }
    return tong;
}

// 5.8. Sap xep danh sach tang dan theo tang, neu bang thi theo dien tich (toan tu <)
template <typename T>
void sapXepTangDan(T* ds, int n) {
    if (ds == nullptr || n <= 1) {
        return;
    }
    for (int i = 0; i < n - 1; ++i) {
        int viTriMin = i;
        for (int j = i + 1; j < n; ++j) {
            if (ds[j] < ds[viTriMin]) {
                viTriMin = j;
            }
        }
        if (viTriMin != i) {
            hoanVi(ds[i], ds[viTriMin]);
        }
    }
}

// ============================================================================
// PHAN 6: LOP SanGiaoDichBDS (Quan ly mang dong CanHoChungCu)
// ============================================================================
class SanGiaoDichBDS {
private:
    CanHoChungCu* ds;
    int n;

public:
    SanGiaoDichBDS() : ds(nullptr), n(0) {}

    SanGiaoDichBDS(const CanHoChungCu* arr, int soLuong) : ds(nullptr), n(0) {
        setDanhSach(arr, soLuong);
    }

    SanGiaoDichBDS(const SanGiaoDichBDS& other) : ds(nullptr), n(0) {
        setDanhSach(other.ds, other.n);
    }

    SanGiaoDichBDS& operator=(const SanGiaoDichBDS& other) {
        if (this != &other) {
            setDanhSach(other.ds, other.n);
        }
        return *this;
    }

    ~SanGiaoDichBDS() {
        delete[] ds;
    }

    void setDanhSach(const CanHoChungCu* arr, int soLuong) {
        if (arr == nullptr || soLuong <= 0) {
            delete[] ds;
            ds = nullptr;
            n = 0;
            return;
        }
        CanHoChungCu* moi = new CanHoChungCu[soLuong];
        for (int i = 0; i < soLuong; ++i) {
            moi[i] = arr[i];
        }
        delete[] ds;
        ds = moi;
        n = soLuong;
    }

    void nhapDanhSach() {
        int soLuong = 0;
        while (true) {
            std::cout << "Nhap so luong can ho chung cu (n > 0): ";
            if (std::cin >> soLuong && soLuong > 0) {
                break;
            }
            std::cout << "So luong khong hop le, vui long nhap so nguyen duong!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        CanHoChungCu* moi = new CanHoChungCu[soLuong];
        delete[] ds;
        ds = moi;
        n = soLuong;

        ::nhapDanhSach(ds, n);
    }

    void xuatDanhSach() const {
        if (ds == nullptr || n <= 0) {
            std::cout << "Danh sach san giao dich rong!\n";
            return;
        }
        std::cout << "\n--- DANH SACH CAN HO CHUNG CU (" << n << " can) ---\n";
        ::hienThiDanhSach(ds, n);
    }

    int timViTriTheoMa(const char* ma) const {
        const char* khoa = (ma != nullptr) ? ma : "";
        return ::timTheoMa(ds, n, khoa);
    }

    void timTheoMa(const char* ma) const {
        const char* khoa = (ma != nullptr) ? ma : "";
        int vt = ::timTheoMa(ds, n, khoa);
        if (vt != -1) {
            std::cout << "Tim thay can ho co ma \"" << khoa << "\":\n";
            ds[vt].xuat();
        } else {
            std::cout << "Khong tim thay can ho co ma \"" << khoa << "\"!\n";
        }
    }

    void timTheoMa(const std::string& ma) const {
        timTheoMa(ma.c_str());
    }

    int demKhongThuocToa(const char* toa) const {
        const char* tenToa = (toa != nullptr) ? toa : "";
        return ::demKhongThuocToa(ds, n, tenToa);
    }

    int demKhongThuocToa(const std::string& toa) const {
        return demKhongThuocToa(toa.c_str());
    }

    int demTienThueLonHon(double nguong) const {
        return ::demTienThueLonHon(ds, n, nguong);
    }

    double tinhTongTienThue() const {
        return ::tinhTongTienThue(ds, n);
    }

    void sapXepTangDan() {
        ::sapXepTangDan(ds, n);
    }

    int getSoLuong() const { return n; }
    const CanHoChungCu* getDanhSach() const { return ds; }
};

// ============================================================================
// PHAN 7: KHUON HINH LOP DanhSach<T> (Dung mang dong)
// ============================================================================
template <typename T>
class DanhSach {
private:
    T* ds;
    int n;
    int sucChua;

    void moRongNeuDay() {
        if (n < sucChua) {
            return;
        }
        int sucChuaMoi = (sucChua == 0) ? 4 : sucChua * 2;
        T* moi = new T[sucChuaMoi];
        for (int i = 0; i < n; ++i) {
            moi[i] = ds[i];
        }
        delete[] ds;
        ds = moi;
        sucChua = sucChuaMoi;
    }

public:
    // Ham tao mac dinh
    DanhSach() : ds(nullptr), n(0), sucChua(0) {}

    // Ham tao sao chep
    DanhSach(const DanhSach& other) : ds(nullptr), n(other.n), sucChua(other.sucChua) {
        if (sucChua > 0 && other.ds != nullptr) {
            ds = new T[sucChua];
            for (int i = 0; i < n; ++i) {
                ds[i] = other.ds[i];
            }
        } else {
            n = 0;
            sucChua = 0;
        }
    }

    // Toan tu gan sao chep
    DanhSach& operator=(const DanhSach& other) {
        if (this != &other) {
            T* moi = nullptr;
            int nMoi = (other.n > 0 && other.ds != nullptr) ? other.n : 0;
            int sucChuaMoi = (nMoi > 0) ? other.sucChua : 0;
            if (sucChuaMoi > 0) {
                moi = new T[sucChuaMoi];
                for (int i = 0; i < nMoi; ++i) {
                    moi[i] = other.ds[i];
                }
            }
            delete[] ds;
            ds = moi;
            n = nMoi;
            sucChua = sucChuaMoi;
        }
        return *this;
    }

    // Ham huy
    ~DanhSach() {
        delete[] ds;
    }

    // Them phan tu vao cuoi danh sach
    void themCuoi(const T& pt) {
        moRongNeuDay();
        ds[n++] = pt;
    }

    // Hien thi danh sach phan tu
    void hienThi() const {
        if (ds == nullptr || n <= 0) {
            std::cout << "Danh sach rong!\n";
            return;
        }
        std::cout << "\n--- DANH SACH CAN HO (" << n << " phan tu) ---\n";
        for (int i = 0; i < n; ++i) {
            tv2_detail::xuatPhanTu(ds[i], i + 1, std::is_pointer<T>());
        }
    }

    // Tinh trung binh tien thue hang thang cua cac phan tu
    double tinhTrungBinhTienThue() const {
        if (ds == nullptr || n <= 0) {
            return 0.0;
        }
        double tong = 0.0;
        int demHopLe = 0;
        for (int i = 0; i < n; ++i) {
            if (tv2_detail::phanTuHopLe(ds[i], std::is_pointer<T>())) {
                tong += tv2_detail::layTienThue(ds[i], std::is_pointer<T>());
                ++demHopLe;
            }
        }
        return (demHopLe > 0) ? (tong / demHopLe) : 0.0;
    }

    // Tim phan tu co tien thue hang thang lon nhat
    T timTienThueLonNhat() const {
        int viTriMax = -1;
        double maxTien = 0.0;
        for (int i = 0; i < n; ++i) {
            if (!tv2_detail::phanTuHopLe(ds[i], std::is_pointer<T>())) {
                continue;
            }
            double tien = tv2_detail::layTienThue(ds[i], std::is_pointer<T>());
            if (viTriMax == -1 || tien > maxTien) {
                maxTien = tien;
                viTriMax = i;
            }
        }
        return (viTriMax != -1) ? ds[viTriMax] : T();
    }

    // Dem so luong phan tu theo loai (ten loai truyen vao)
    int demTheoLoai(const std::string& loai) const {
        std::string loaiCanTim = tv2_detail::chuanHoaLoaiCanHo(loai);
        if (loaiCanTim.empty() || ds == nullptr || n <= 0) {
            return 0;
        }
        int dem = 0;
        for (int i = 0; i < n; ++i) {
            if (tv2_detail::layTenLopDong(ds[i], std::is_pointer<T>()) == loaiCanTim) {
                ++dem;
            }
        }
        return dem;
    }

    // Phien ban nhap loai tu ban phim
    int demTheoLoai() const {
        std::cout << "Nhap loai can ho (CanHoChungCu / CanHoNoiThat / CanHoCaoCap): ";
        std::string loai;
        std::getline(std::cin >> std::ws, loai);
        return demTheoLoai(loai);
    }

    // Tinh tong tien thue hang thang theo loai (ten loai truyen vao)
    double tongTienThueTheoLoai(const std::string& loai) const {
        std::string loaiCanTim = tv2_detail::chuanHoaLoaiCanHo(loai);
        if (loaiCanTim.empty() || ds == nullptr || n <= 0) {
            return 0.0;
        }
        double tong = 0.0;
        for (int i = 0; i < n; ++i) {
            if (tv2_detail::layTenLopDong(ds[i], std::is_pointer<T>()) == loaiCanTim) {
                tong += tv2_detail::layTienThue(ds[i], std::is_pointer<T>());
            }
        }
        return tong;
    }

    // Phien ban nhap loai tu ban phim
    double tongTienThueTheoLoai() const {
        std::cout << "Nhap loai can ho (CanHoChungCu / CanHoNoiThat / CanHoCaoCap): ";
        std::string loai;
        std::getline(std::cin >> std::ws, loai);
        return tongTienThueTheoLoai(loai);
    }

    // Sap xep danh sach theo dien tich giam dan
    void sapXepDienTichGiamDan() {
        if (ds == nullptr || n <= 1) {
            return;
        }
        for (int i = 0; i < n - 1; ++i) {
            int viTriMax = i;
            double maxDT = tv2_detail::layDienTich(ds[i], std::is_pointer<T>());
            for (int j = i + 1; j < n; ++j) {
                double dt = tv2_detail::layDienTich(ds[j], std::is_pointer<T>());
                if (dt > maxDT) {
                    maxDT = dt;
                    viTriMax = j;
                }
            }
            if (viTriMax != i) {
                hoanVi(ds[i], ds[viTriMax]);
            }
        }
    }

    int getSoLuong() const { return n; }
    bool rong() const { return n == 0; }

    const T& operator[](int index) const { return ds[index]; }
    T& operator[](int index) { return ds[index]; }
};

// ============================================================================
// TIEN ICH NHAP MENU (TV3)
// ============================================================================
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
// PHAN 9: KHOI TAO DU LIEU MAU TOI THIEU 6 DOI TUONG DU 3 LOAI CAN HO
// ============================================================================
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
// PHAN 8a: MENU QUAN LY SAN GIAO DICH BAT DONG SAN (SanGiaoDichBDS)
// ============================================================================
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
// PHAN 8b: MENU QUAN LY CAC LOAI CAN HO BANG KHUON HINH LOP DanhSach
// ============================================================================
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
// PHAN 8: CHUONG TRINH CHINH (MAIN)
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
