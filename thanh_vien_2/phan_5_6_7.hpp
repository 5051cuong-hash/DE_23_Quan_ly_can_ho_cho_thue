#ifndef PHAN_5_6_7_HPP
#define PHAN_5_6_7_HPP

#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <typeinfo>

// ============================================================================
// THANH VIEN 2 - PHAN 5, 6, 7 (KHUON HINH HAM, SanGiaoDichBDS, DanhSach<T>)
// ============================================================================
// Luu y khi tich hop: Include file nay SAU khi da dinh nghia cac lop
// CanHo, CanHoChungCu, CanHoNoiThat (trong 1.cpp) va CanHoCaoCap (neu co).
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

#endif // PHAN_5_6_7_HPP
