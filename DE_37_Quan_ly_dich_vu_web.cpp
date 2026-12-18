#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ============================================================
// CAU 1: LOP CO SO TRUU TUONG DichVuWeb
// ============================================================
class DichVuWeb {
protected:
    string maDV;
    string tenKH;
    string nhaCC;
    string ngayDK;
    string ngayHH;
    double phiCoBan;

public:
    // Ham tao mac dinh
    DichVuWeb() {
        this->maDV = "";
        this->tenKH = "";
        this->nhaCC = "";
        this->ngayDK = "";
        this->ngayHH = "";
        this->phiCoBan = 0;
    }

    // Ham tao co tham so
    DichVuWeb(string maDV, string tenKH, string nhaCC,
              string ngayDK, string ngayHH, double phiCoBan) {
        this->maDV = maDV;
        this->tenKH = tenKH;
        this->nhaCC = nhaCC;
        this->ngayDK = ngayDK;
        this->ngayHH = ngayHH;
        this->phiCoBan = phiCoBan;
    }

    // Ham tao sao chep
    DichVuWeb(const DichVuWeb& d) {
        this->maDV = d.maDV;
        this->tenKH = d.tenKH;
        this->nhaCC = d.nhaCC;
        this->ngayDK = d.ngayDK;
        this->ngayHH = d.ngayHH;
        this->phiCoBan = d.phiCoBan;
    }

    // Ham huy ao giai phong bo nho
    virtual ~DichVuWeb() {}

    // Ham thuan ao tinh phi dich vu
    virtual double tinhPhiDichVu() const = 0;

    // Ham ao phuc vu quan ly da hinh va sao chep trong DanhSach<T>
    virtual string layLoai() const = 0;
    virtual DichVuWeb* saoChep() const = 0;

    // Ham nhap
    virtual void nhap() {
        cout << "Nhap ma dich vu: ";     getline(cin >> ws, this->maDV);
        cout << "Nhap ten khach hang: "; getline(cin >> ws, this->tenKH);
        cout << "Nhap nha cung cap: ";   getline(cin >> ws, this->nhaCC);
        cout << "Nhap ngay dang ky: ";   getline(cin >> ws, this->ngayDK);
        cout << "Nhap ngay het han: ";   getline(cin >> ws, this->ngayHH);
        do {
            cout << "Nhap phi co ban (>= 0): ";
            cin >> this->phiCoBan;
        } while (this->phiCoBan < 0);
    }

    // Ham xuat
    virtual void xuat() const {
        cout << "\n  Ma DV       : " << this->maDV;
        cout << "\n  Khach hang  : " << this->tenKH;
        cout << "\n  Nha cung cap: " << this->nhaCC;
        cout << "\n  Ngay DK     : " << this->ngayDK;
        cout << "\n  Ngay HH     : " << this->ngayHH;
        cout << "\n  Phi co ban  : " << fixed << setprecision(0) << this->phiCoBan << " VND";
    }

    double getPhiCoBan() const {
        return this->phiCoBan;
    }
};

// ============================================================
// CAU 2: LOP TEN MIEN (ke thua ao tu DichVuWeb)
// ============================================================
class TenMien : virtual public DichVuWeb {
protected:
    string tenMien;
    int soNam;
    double phiNam;

    // Ham tao phu chi khoi tao phan rieng (dung cho GoiWebTronGoi)
    TenMien(string tenMien, int soNam, double phiNam) {
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }

    void nhapRieng() {
        cout << "Nhap ten mien: ";
        getline(cin >> ws, this->tenMien);
        do {
            cout << "Nhap so nam dang ky (> 0): ";
            cin >> this->soNam;
        } while (this->soNam <= 0);
        do {
            cout << "Nhap phi moi nam (>= 0): ";
            cin >> this->phiNam;
        } while (this->phiNam < 0);
    }

    void xuatRieng() const {
        cout << "\n  Ten mien    : " << this->tenMien;
        cout << "\n  So nam DK   : " << this->soNam;
        cout << "\n  Phi moi nam : " << fixed << setprecision(0) << this->phiNam << " VND";
    }

public:
    // Ham tao mac dinh
    TenMien() : DichVuWeb() {
        this->tenMien = "";
        this->soNam = 0;
        this->phiNam = 0;
    }

    // Ham tao co tham so
    TenMien(string maDV, string tenKH, string nhaCC,
            string ngayDK, string ngayHH, double phiCoBan,
            string tenMien, int soNam, double phiNam)
        : DichVuWeb(maDV, tenKH, nhaCC, ngayDK, ngayHH, phiCoBan) {
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }

    // Ham tao sao chep
    TenMien(const TenMien& other) : DichVuWeb(other) {
        this->tenMien = other.tenMien;
        this->soNam = other.soNam;
        this->phiNam = other.phiNam;
    }

    // Ham huy giai phong bo nho
    virtual ~TenMien() {}

    // Tinh phi dich vu: phiCoBan + soNam * phiNam (soNam >= 3 giam 10%)
    virtual double tinhPhiDichVu() const {
        double tong = this->phiCoBan + this->soNam * this->phiNam;
        if (this->soNam >= 3) {
            tong = tong * 0.9;
        }
        return tong;
    }

    virtual string layLoai() const {
        return "TenMien";
    }

    virtual DichVuWeb* saoChep() const {
        return new TenMien(*this);
    }

    // Ham nhap, xuat
    virtual void nhap() {
        DichVuWeb::nhap();
        nhapRieng();
    }

    virtual void xuat() const {
        cout << "[TenMien]";
        DichVuWeb::xuat();
        xuatRieng();
        cout << "\n  => Phi DV   : " << fixed << setprecision(0) << this->tinhPhiDichVu() << " VND\n";
    }

    // Toan tu == so sanh ma dich vu voi mot chuoi
    bool operator==(string ma) const {
        return this->maDV == ma;
    }

    // Toan tu != so sanh nha cung cap voi mot chuoi
    bool operator!=(string ncc) const {
        return this->nhaCC != ncc;
    }

    // Toan tu < so sanh theo phi dich vu, bang nhau thi theo so nam dang ky
    bool operator<(const TenMien& other) const {
        if (this->tinhPhiDichVu() != other.tinhPhiDichVu()) {
            return this->tinhPhiDichVu() < other.tinhPhiDichVu();
        }
        return this->soNam < other.soNam;
    }

    // Toan tu >> va << (su dung lai ham nhap, ham xuat)
    friend istream& operator>>(istream& is, TenMien& tm) {
        tm.nhap();
        return is;
    }

    friend ostream& operator<<(ostream& os, const TenMien& tm) {
        tm.xuat();
        return os;
    }
};

// ============================================================
// CAU 3: LOP LUU TRU WEB (ke thua ao tu DichVuWeb)
// ============================================================
class LuuTruWeb : virtual public DichVuWeb {
protected:
    double dungLuong;
    double phiGB;
    string loaiMayChu;

    // Ham tao phu chi khoi tao phan rieng (dung cho GoiWebTronGoi)
    LuuTruWeb(double dungLuong, double phiGB, string loaiMayChu) {
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }

    void nhapRieng() {
        do {
            cout << "Nhap dung luong GB (> 0): ";
            cin >> this->dungLuong;
        } while (this->dungLuong <= 0);
        do {
            cout << "Nhap phi moi GB (>= 0): ";
            cin >> this->phiGB;
        } while (this->phiGB < 0);
        cout << "Nhap loai may chu: ";
        getline(cin >> ws, this->loaiMayChu);
    }

    void xuatRieng() const {
        cout << "\n  Dung luong  : " << fixed << setprecision(1) << this->dungLuong << " GB";
        cout << "\n  Phi moi GB  : " << fixed << setprecision(0) << this->phiGB << " VND";
        cout << "\n  Loai may chu: " << this->loaiMayChu;
    }

public:
    // Ham tao mac dinh
    LuuTruWeb() : DichVuWeb() {
        this->dungLuong = 0;
        this->phiGB = 0;
        this->loaiMayChu = "";
    }

    // Ham tao co tham so
    LuuTruWeb(string maDV, string tenKH, string nhaCC,
              string ngayDK, string ngayHH, double phiCoBan,
              double dungLuong, double phiGB, string loaiMayChu)
        : DichVuWeb(maDV, tenKH, nhaCC, ngayDK, ngayHH, phiCoBan) {
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }

    // Ham tao sao chep (sao chep chuoi)
    LuuTruWeb(const LuuTruWeb& other) : DichVuWeb(other) {
        this->dungLuong = other.dungLuong;
        this->phiGB = other.phiGB;
        this->loaiMayChu = other.loaiMayChu;
    }

    // Ham huy giai phong bo nho
    virtual ~LuuTruWeb() {}

    // Tinh phi dich vu: phiCoBan + dungLuong * phiGB
    // Neu dungLuong > 100 tru them (dungLuong - 100) * phiGB * 0.5
    virtual double tinhPhiDichVu() const {
        double tong = this->phiCoBan + this->dungLuong * this->phiGB;
        if (this->dungLuong > 100) {
            tong -= (this->dungLuong - 100) * this->phiGB * 0.5;
        }
        return tong;
    }

    virtual string layLoai() const {
        return "LuuTruWeb";
    }

    virtual DichVuWeb* saoChep() const {
        return new LuuTruWeb(*this);
    }

    // Ham nhap, xuat
    virtual void nhap() {
        DichVuWeb::nhap();
        nhapRieng();
    }

    virtual void xuat() const {
        cout << "[LuuTruWeb]";
        DichVuWeb::xuat();
        xuatRieng();
        cout << "\n  => Phi DV   : " << fixed << setprecision(0) << this->tinhPhiDichVu() << " VND\n";
    }
};

// ============================================================
// CAU 4: LOP DA KE THUA GoiWebTronGoi
// ============================================================
class GoiWebTronGoi : public TenMien, public LuuTruWeb {
public:
    // Ham tao mac dinh
    GoiWebTronGoi() : DichVuWeb(), TenMien(), LuuTruWeb() {}

    // Ham tao co tham so
    GoiWebTronGoi(string maDV, string tenKH, string nhaCC,
                  string ngayDK, string ngayHH, double phiCoBan,
                  string tenMien, int soNam, double phiNam,
                  double dungLuong, double phiGB, string loaiMayChu)
        : DichVuWeb(maDV, tenKH, nhaCC, ngayDK, ngayHH, phiCoBan),
          TenMien(tenMien, soNam, phiNam),
          LuuTruWeb(dungLuong, phiGB, loaiMayChu) {}

    // Ham tao sao chep (sao chep chuoi qua ca 3 lop)
    GoiWebTronGoi(const GoiWebTronGoi& other)
        : DichVuWeb(other), TenMien(other), LuuTruWeb(other) {}

    // Ham huy giai phong bo nho
    virtual ~GoiWebTronGoi() {}

    // Tinh phi dich vu: phiCoBan + soNam * phiNam + dungLuong * phiGB - 100000
    virtual double tinhPhiDichVu() const {
        double tong = this->phiCoBan + this->soNam * this->phiNam
                    + this->dungLuong * this->phiGB - 100000;
        return (tong > 0) ? tong : 0;
    }

    virtual string layLoai() const {
        return "GoiWebTronGoi";
    }

    virtual DichVuWeb* saoChep() const {
        return new GoiWebTronGoi(*this);
    }

    // Ham nhap (chi nhap DichVuWeb 1 lan, khong bi trung)
    virtual void nhap() {
        DichVuWeb::nhap();
        TenMien::nhapRieng();
        LuuTruWeb::nhapRieng();
    }

    // Ham xuat
    virtual void xuat() const {
        cout << "[GoiWebTronGoi]";
        DichVuWeb::xuat();
        TenMien::xuatRieng();
        LuuTruWeb::xuatRieng();
        cout << "\n  => Phi DV   : " << fixed << setprecision(0) << this->tinhPhiDichVu() << " VND\n";
    }
};

// ============================================================
// CAU 5: CAC KHUON HINH HAM (FUNCTION TEMPLATES)
// ============================================================

// 1. Nhap danh sach phan tu (su dung toan tu >>)
template <typename T>
void nhapDanhSach(T* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap phan tu thu " << i + 1 << " ---\n";
        cin >> a[i];
    }
}

// 2. Hien thi danh sach phan tu (su dung toan tu <<)
template <typename T>
void hienThiDanhSach(T* a, int n) {
    if (n == 0) {
        cout << "\nDanh sach rong!\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << "\n(" << i << ") " << a[i];
    }
}

// 3. Hoan vi hai phan tu
template <typename T>
void hoanVi(T& x, T& y) {
    T tam = x;
    x = y;
    y = tam;
}

// 4. Tim kiem phan tu theo ma da nhap (su dung toan tu ==)
template <typename T>
int timKiemTheoMa(T* a, int n, string ma) {
    for (int i = 0; i < n; i++) {
        if (a[i] == ma) {
            return i;
        }
    }
    return -1;
}

// 5. Dem dich vu khong phai cua nha cung cap da nhap (su dung toan tu !=)
template <typename T>
int demKhacNCC(T* a, int n, string ncc) {
    int dem = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] != ncc) {
            dem++;
        }
    }
    return dem;
}

// 6. Xoa phan tu tai vi tri k (tu 0 den n - 1)
template <typename T>
bool xoaTaiViTri(T* a, int& n, int k) {
    if (k < 0 || k >= n) {
        return false;
    }
    for (int i = k; i < n - 1; i++) {
        a[i] = a[i + 1];
    }
    n--;
    return true;
}

// 7. Tinh tong phi dich vu
template <typename T>
double tinhTongPhi(T* a, int n) {
    double tong = 0;
    for (int i = 0; i < n; i++) {
        tong += a[i].tinhPhiDichVu();
    }
    return tong;
}

// 8. Sap xep tang dan theo phi dich vu, bang nhau theo so nam (su dung toan tu <)
template <typename T>
void sapXepTangDan(T* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[i]) {
                hoanVi(a[i], a[j]);
            }
        }
    }
}

// ============================================================
// CAU 6: LOP CongTyHosting (quan ly mang dong TenMien)
// ============================================================
class CongTyHosting {
private:
    TenMien* ds;
    int n;

public:
    CongTyHosting() {
        this->ds = NULL;
        this->n = 0;
    }

    ~CongTyHosting() {
        delete[] this->ds;
    }

    // Nhap danh sach n ten mien (dung khuon hinh nhapDanhSach)
    void nhap() {
        do {
            cout << "Nhap so luong ten mien n (> 0): ";
            cin >> this->n;
        } while (this->n <= 0);

        delete[] this->ds;
        this->ds = new TenMien[this->n];
        nhapDanhSach(this->ds, this->n);
    }

    // Xuat danh sach (dung khuon hinh hienThiDanhSach)
    void xuat() {
        cout << "\n=== DANH SACH TEN MIEN (" << this->n << " phan tu) ===\n";
        hienThiDanhSach(this->ds, this->n);
    }

    // Tim theo ma (dung khuon hinh timKiemTheoMa)
    void timTheoMa() {
        string ma;
        cout << "Nhap ma dich vu can tim: ";
        getline(cin >> ws, ma);

        int vt = timKiemTheoMa(this->ds, this->n, ma);
        if (vt != -1) {
            cout << "\nTim thay tai vi tri k = " << vt << ":\n" << this->ds[vt];
        } else {
            cout << "\nKhong tim thay ma " << ma << "!\n";
        }
    }

    // Dem khac nha cung cap (dung khuon hinh demKhacNCC)
    void demKhacNhaCC() {
        string ncc;
        cout << "Nhap ten nha cung cap: ";
        getline(cin >> ws, ncc);

        int kq = demKhacNCC(this->ds, this->n, ncc);
        cout << "\nSo dich vu KHONG phai cua \"" << ncc << "\" la: " << kq << "\n";
    }

    // Xoa tai vi tri k (dung khuon hinh xoaTaiViTri)
    void xoaViTriK() {
        if (this->n == 0) {
            cout << "\nDanh sach rong!\n";
            return;
        }
        int k;
        cout << "Nhap vi tri k can xoa (0 .. " << this->n - 1 << "): ";
        cin >> k;
        if (xoaTaiViTri(this->ds, this->n, k)) {
            cout << "\nDa xoa thanh cong phan tu tai vi tri " << k << "!\n";
        } else {
            cout << "\nVi tri k khong hop le!\n";
        }
    }

    // Tinh tong phi (dung khuon hinh tinhTongPhi)
    void tongPhi() {
        cout << "\nTong phi dich vu: " << fixed << setprecision(0)
             << tinhTongPhi(this->ds, this->n) << " VND\n";
    }

    // Sap xep tang dan (dung khuon hinh sapXepTangDan)
    void sapXep() {
        sapXepTangDan(this->ds, this->n);
        cout << "\nDa sap xep danh sach tang dan theo phi dich vu!\n";
    }

    // Tao san du lieu mau de test nhanh
    void taoDuLieuMau() {
        delete[] this->ds;
        this->n = 5;
        this->ds = new TenMien[this->n];
        this->ds[0] = TenMien("TM01", "Nguyen Van An", "Mat Bao", "10/01/2025", "10/01/2027", 100000, "anstore.vn", 2, 350000);       // 800.000 (2 nam)
        this->ds[1] = TenMien("TM02", "Tran Thi Binh", "PA Viet Nam", "15/02/2025", "15/02/2029", 200000, "binhtech.com", 4, 300000); // 1.260.000 (4 nam)
        this->ds[2] = TenMien("TM03", "Le Quoc Huy", "Mat Bao", "01/03/2025", "01/03/2028", 100000, "huydev.net", 3, 300000);         // 900.000 (3 nam)
        this->ds[3] = TenMien("TM04", "Pham Thu Trang", "AZDIGI", "20/03/2025", "20/03/2027", 100000, "trangshop.vn", 2, 400000);     // 900.000 (2 nam)
        this->ds[4] = TenMien("TM05", "Do Minh Khang", "Viettel IDC", "05/04/2025", "05/04/2030", 150000, "khangcloud.org", 5, 250000); // 1.260.000 (5 nam)
    }
};

// ============================================================
// CAU 7: KHUON HINH LOP template <typename T> class DanhSach
// ============================================================
template <typename T>
class DanhSach {
private:
    T** ds;       // Mang dong con tro (quan ly da hinh)
    int n;        // So luong phan tu hien co
    int sucChua;  // Suc chua cua mang dong

public:
    // Ham tao
    DanhSach(int sc = 10) {
        this->n = 0;
        this->sucChua = sc;
        this->ds = new T*[this->sucChua];
    }

    // Ham tao sao chep (sao chep sau de tranh loi giai phong 2 lan)
    DanhSach(const DanhSach& other) {
        this->n = other.n;
        this->sucChua = other.sucChua;
        this->ds = new T*[this->sucChua];
        for (int i = 0; i < this->n; i++) {
            this->ds[i] = other.ds[i]->saoChep();
        }
    }

    // Ham huy
    ~DanhSach() {
        for (int i = 0; i < this->n; i++) {
            delete this->ds[i];
        }
        delete[] this->ds;
    }

    // Them phan tu vao cuoi danh sach
    void themCuoi(T* x) {
        if (this->n == this->sucChua) {
            this->sucChua = this->sucChua * 2;
            T** moi = new T*[this->sucChua];
            for (int i = 0; i < this->n; i++) {
                moi[i] = this->ds[i];
            }
            delete[] this->ds;
            this->ds = moi;
        }
        this->ds[this->n++] = x;
    }

    // Hien thi danh sach phan tu
    void hienThi() {
        if (this->n == 0) {
            cout << "\nDanh sach rong!\n";
            return;
        }
        cout << "\n=== DANH SACH DICH VU WEB (" << this->n << " phan tu) ===\n";
        for (int i = 0; i < this->n; i++) {
            cout << "\n--- STT " << i + 1 << " ---\n";
            this->ds[i]->xuat();
        }
    }

    // Tinh tong phi dich vu
    double tinhTongPhiDichVu() {
        double tong = 0;
        for (int i = 0; i < this->n; i++) {
            tong += this->ds[i]->tinhPhiDichVu();
        }
        return tong;
    }

    // Tim phan tu co phi dich vu lon nhat
    void timPhiLonNhat() {
        if (this->n == 0) {
            cout << "\nDanh sach rong!\n";
            return;
        }
        int vtMax = 0;
        for (int i = 1; i < this->n; i++) {
            if (this->ds[i]->tinhPhiDichVu() > this->ds[vtMax]->tinhPhiDichVu()) {
                vtMax = i;
            }
        }
        cout << "\nDich vu co phi lon nhat la:\n";
        this->ds[vtMax]->xuat();
    }

    // Dem so luong phan tu theo loai nhap tu ban phim
    int demTheoLoai(string loai) {
        int dem = 0;
        for (int i = 0; i < this->n; i++) {
            if (this->ds[i]->layLoai() == loai) {
                dem++;
            }
        }
        return dem;
    }

    // Tinh trung binh phi dich vu theo loai nhap tu ban phim
    double tinhTrungBinhTheoLoai(string loai) {
        double tong = 0;
        int dem = 0;
        for (int i = 0; i < this->n; i++) {
            if (this->ds[i]->layLoai() == loai) {
                tong += this->ds[i]->tinhPhiDichVu();
                dem++;
            }
        }
        if (dem == 0) return 0;
        return tong / dem;
    }

    // Sap xep danh sach theo phi co ban giam dan
    void sapXepPhiCoBanGiamDan() {
        for (int i = 0; i < this->n - 1; i++) {
            for (int j = i + 1; j < this->n; j++) {
                if (this->ds[i]->getPhiCoBan() < this->ds[j]->getPhiCoBan()) {
                    hoanVi(this->ds[i], this->ds[j]);
                }
            }
        }
    }
};

// ============================================================
// CAU 9: TAO DU LIEU MAU TOI THIEU 6 DOI TUONG, DU 3 LOAI
// ============================================================
void taoDuLieuMau(DanhSach<DichVuWeb>& ds) {
    // 2 TenMien
    ds.themCuoi(new TenMien("TM01", "Nguyen Van An", "Mat Bao", "10/01/2025", "10/01/2027", 100000, "anstore.vn", 2, 350000));
    ds.themCuoi(new TenMien("TM02", "Tran Thi Binh", "PA Viet Nam", "15/02/2025", "15/02/2029", 200000, "binhtech.com", 4, 300000));
    // 2 LuuTruWeb
    ds.themCuoi(new LuuTruWeb("LT01", "Le Hoang Cuong", "Viettel IDC", "01/03/2025", "01/03/2026", 150000, 80, 12000, "Shared Hosting"));
    ds.themCuoi(new LuuTruWeb("LT02", "Pham Minh Dung", "FPT Cloud", "20/03/2025", "20/03/2026", 300000, 160, 15000, "VPS Linux"));
    // 2 GoiWebTronGoi
    ds.themCuoi(new GoiWebTronGoi("GT01", "Hoang Gia Bao", "Mat Bao", "05/04/2025", "05/04/2027", 250000, "giabao.vn", 2, 300000, 100, 10000, "Cloud Server"));
    ds.themCuoi(new GoiWebTronGoi("GT02", "Vo Thanh Ha", "AZDIGI", "12/05/2025", "12/05/2028", 400000, "thanhha.com.vn", 3, 350000, 200, 12000, "Dedicated Server"));
}

// ============================================================
// CAU 8a: MENU QUAN LY CongTyHosting
// ============================================================
void menu8a(CongTyHosting& ct) {
    int chon;
    do {
        cout << "\n========== MENU 8a: QUAN LY CongTyHosting ==========\n";
        cout << "1. Nhap danh sach n ten mien\n";
        cout << "2. Xuat danh sach ten mien\n";
        cout << "3. Tim dich vu theo ma\n";
        cout << "4. Dem dich vu khong phai cua nha cung cap\n";
        cout << "5. Xoa phan tu tai vi tri k\n";
        cout << "6. Tinh tong phi dich vu\n";
        cout << "7. Sap xep tang dan theo phi dich vu (bang nhau theo so nam)\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Moi chon: ";
        cin >> chon;

        switch (chon) {
            case 1: ct.nhap(); break;
            case 2: ct.xuat(); break;
            case 3: ct.timTheoMa(); break;
            case 4: ct.demKhacNhaCC(); break;
            case 5: ct.xoaViTriK(); break;
            case 6: ct.tongPhi(); break;
            case 7: ct.sapXep(); ct.xuat(); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}

// ============================================================
// CAU 8b: MENU QUAN LY DA HINH DanhSach<DichVuWeb>
// ============================================================
void menu8b(DanhSach<DichVuWeb>& ds) {
    int chon;
    do {
        cout << "\n========== MENU 8b: QUAN LY DanhSach<DichVuWeb> ==========\n";
        cout << "1. Them dich vu (TenMien / LuuTruWeb / GoiWebTronGoi)\n";
        cout << "2. Hien thi danh sach\n";
        cout << "3. Tinh tong phi dich vu\n";
        cout << "4. Tim dich vu co phi dich vu lon nhat\n";
        cout << "5. Dem so luong dich vu theo loai\n";
        cout << "6. Tinh trung binh phi dich vu theo loai\n";
        cout << "7. Sap xep danh sach theo phi co ban giam dan\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Moi chon: ";
        cin >> chon;

        switch (chon) {
            case 1: {
                int loai;
                cout << "Chon loai (1. TenMien | 2. LuuTruWeb | 3. GoiWebTronGoi): ";
                cin >> loai;
                DichVuWeb* dv = NULL;
                if (loai == 1) dv = new TenMien();
                else if (loai == 2) dv = new LuuTruWeb();
                else if (loai == 3) dv = new GoiWebTronGoi();
                else {
                    cout << "Loai khong hop le!\n";
                    break;
                }
                dv->nhap();
                ds.themCuoi(dv);
                cout << "Da them thanh cong!\n";
                break;
            }
            case 2:
                ds.hienThi();
                break;
            case 3:
                cout << "\nTong phi dich vu: " << fixed << setprecision(0)
                     << ds.tinhTongPhiDichVu() << " VND\n";
                break;
            case 4:
                ds.timPhiLonNhat();
                break;
            case 5: {
                string loai;
                cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
                getline(cin >> ws, loai);
                cout << "So luong dich vu loai " << loai << " la: "
                     << ds.demTheoLoai(loai) << "\n";
                break;
            }
            case 6: {
                string loai;
                cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
                getline(cin >> ws, loai);
                int dem = ds.demTheoLoai(loai);
                if (dem == 0) {
                    cout << "Khong co dich vu nao thuoc loai " << loai << "!\n";
                } else {
                    cout << "Trung binh phi dich vu loai " << loai << " la: "
                         << fixed << setprecision(2) << ds.tinhTrungBinhTheoLoai(loai) << " VND\n";
                }
                break;
            }
            case 7:
                ds.sapXepPhiCoBanGiamDan();
                cout << "\nDa sap xep theo phi co ban giam dan!\n";
                ds.hienThi();
                break;
            case 0:
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}

// ============================================================
// HAM MAIN
// ============================================================
int main() {
    CongTyHosting congTy;
    congTy.taoDuLieuMau();

    DanhSach<DichVuWeb> danhSachDV;
    taoDuLieuMau(danhSachDV);

    int chon;
    do {
        cout << "\n================ MENU CHINH ================\n";
        cout << "1. Phan 8a - Quan ly TenMien (CongTyHosting)\n";
        cout << "2. Phan 8b - Quan ly cac loai DichVuWeb (DanhSach<T>)\n";
        cout << "0. Thoat\n";
        cout << "Moi chon: ";
        cin >> chon;

        switch (chon) {
            case 1: menu8a(congTy); break;
            case 2: menu8b(danhSachDV); break;
            case 0: cout << "Ket thuc chuong trinh!\n"; break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
