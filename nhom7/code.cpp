// NHOM 7, DE 37
// NGUYEN DUY KHANH, LE MANH DUNG, PHAM ANH DUC

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// HAM NHAP XUAT DUNG CHUNG
void InputString(string &str, const string &p)
{
    cout << p;
    getline(cin >> ws, str);
}

void Input(string &str, const string &p)
{
    cout << p;
    cin >> str;
}

void OutputString(const string &str, const string &p)
{
    cout << p << str << endl;
}

void FormatDouble(double num)
{
    cout << fixed << setprecision(0) << num << endl;
}

void OutputDouble(double num, const string &p)
{
    cout << p;
    FormatDouble(num);
}

void OutputInt(const int &num, const string &p)
{
    cout << p << num << endl;
}

void InputDouble(double &num, const string &p)
{
    cout << p;
    cin >> num;
    while (num < 0)
    {
        cout << "Ban da nhap so be hon 0 vui long nhap lai: ";
        cin >> num;
    }
}

void InputInt(int &num, const string &p)
{
    cout << p;
    cin >> num;
    while (num < 0)
    {
        cout << "Ban da nhap so be hon 0 vui long nhap lai: ";
        cin >> num;
    }
}

// KHANH KHAI BAO CAC THUOC TINH CHUNG
class DichVuWeb
{
protected:
    string maDV;
    string tenKH;
    string NhaCC;
    string ngayDK;
    string ngayHH;
    double phiCoBan;

public:
    DichVuWeb()  // DUNG
    {
        this->maDV = "";
        this->tenKH = "";
        this->NhaCC = "";
        this->ngayDK = "";
        this->ngayHH = "";
        this->phiCoBan = 0.0;
    }

    // DUC VIET HAM TAO CO THAM SO
    DichVuWeb(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH, double phiCoBan)
    {
        this->maDV = maDV;
        this->tenKH = tenKH;
        this->NhaCC = NhaCC;
        this->ngayDK = ngayDK;
        this->ngayHH = ngayHH;
        this->phiCoBan = phiCoBan;
    }

    DichVuWeb(const DichVuWeb &dv)  // KHANH
    {
        this->maDV = dv.maDV;
        this->tenKH = dv.tenKH;
        this->NhaCC = dv.NhaCC;
        this->ngayDK = dv.ngayDK;
        this->ngayHH = dv.ngayHH;
        this->phiCoBan = dv.phiCoBan;
    }

    virtual ~DichVuWeb() {}  // DUC

    // KHANH KHAI BAO CAC HAM THUAN AO
    virtual double tinhPhiDichVu() const = 0;

    virtual string layLoai() const = 0;
    virtual DichVuWeb *saoChep() const = 0;

    virtual void nhap()  // DUNG
    {
        InputString(this->maDV, "Nhap ma dich vu: ");
        InputString(this->tenKH, "Nhap ten khach hang: ");
        InputString(this->NhaCC, "Nhap nha cung cap: ");
        InputString(this->ngayDK, "Nhap ngay dang ky dd/mm/yyyy: ");
        InputString(this->ngayHH, "Nhap ngay het han dd/mm/yyyy: ");
        InputDouble(this->phiCoBan, "Nhap so phi co ban: ");
    }

    virtual void xuat()  // DUC
    {
        OutputString(this->maDV, "Ma dich vu: ");
        OutputString(this->tenKH, "Ten khach hang: ");
        OutputString(this->NhaCC, "Nha cung cap: ");
        OutputString(this->ngayDK, "Ngay dang ky: ");
        OutputString(this->ngayHH, "Ngay het han: ");
        OutputDouble(this->phiCoBan, "So phi co ban: ");
    }

    double getPhiCoBan()  // KHANH
    {
        return this->phiCoBan;
    }
};

class TenMien : virtual public DichVuWeb  // DUC
{
protected:
    string tenMien;
    int soNam;
    double phiNam;

    // KHANH TAO RIENG PHAN TEN MIEN CHO GOI WEB
    TenMien(string tenMien, int soNam, double phiNam)
    {
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }

    void nhapRieng()  // DUNG
    {
        InputString(this->tenMien, "Nhap ten mien: ");
        do
        {
            InputInt(this->soNam, "Nhap so nam (> 0): ");
        } while (this->soNam <= 0);
        InputDouble(this->phiNam, "Nhap so phi moi nam: ");
    }

    void xuatRieng()  // DUC
    {
        OutputString(this->tenMien, "Ten mien: ");
        OutputInt(this->soNam, "So nam: ");
        OutputDouble(this->phiNam, "So Phi Nam: ");
    }

public:
    TenMien()  // DUNG
    {
        this->tenMien = "";
        this->soNam = 0;
        this->phiNam = 0.0;
    }

    // KHANH VIET HAM TAO DAY DU THAM SO
    TenMien(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH,
            double phiCoBan, string tenMien,
            int soNam, double phiNam) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan)
    {
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }

    TenMien(const TenMien &tm) : DichVuWeb(tm)  // DUC
    {
        this->tenMien = tm.tenMien;
        this->soNam = tm.soNam;
        this->phiNam = tm.phiNam;
    }

    virtual ~TenMien() {}  // DUNG

    virtual double tinhPhiDichVu() const  // KHANH
    {
        double phiDichVu = this->phiCoBan + (this->soNam * this->phiNam);
        if (phiDichVu < 0)
        {
            phiDichVu = 0;
        }
        // DANG KY TU 3 NAM TRO LEN THI GIAM 10%
        if (this->soNam >= 3)
        {
            phiDichVu = phiDichVu * 0.9;
        }
        return phiDichVu;
    }

    // DUC LAY TEN LOAI VA TAO BAN SAO
    virtual string layLoai() const
    {
        return "TenMien";
    }

    virtual DichVuWeb *saoChep() const
    {
        return new TenMien(*this);
    }

    virtual void nhap()  // DUNG
    {
        DichVuWeb::nhap();
        nhapRieng();
    }

    virtual void xuat()  // DUC
    {
        cout << "TEN MIEN" << endl;
        DichVuWeb::xuat();
        xuatRieng();
        double phiDichVu = tinhPhiDichVu();
        OutputDouble(phiDichVu, "Phi dich vu ten mien: ");
    }

    bool operator==(string ma) const  // DUC
    {
        return (this->maDV == ma);
    }

    bool operator!=(string ncc) const  // KHANH
    {
        return (this->NhaCC != ncc);
    }

    bool operator<(const TenMien &tm) const  // DUNG
    {
        if (this->tinhPhiDichVu() != tm.tinhPhiDichVu())
        {
            return this->tinhPhiDichVu() < tm.tinhPhiDichVu();
        }
        // BANG PHI THI XET SO NAM
        return this->soNam < tm.soNam;
    }

    // KHANH VIET HAI TOAN TU NHAP XUAT
    friend istream &operator>>(istream &is, TenMien &tm)
    {
        tm.nhap();
        return is;
    }

    friend ostream &operator<<(ostream &os, TenMien &tm)
    {
        tm.xuat();
        return os;
    }
};

class LuuTruWeb : virtual public DichVuWeb  // DUNG
{
protected:
    double dungLuong;
    double phiGB;
    string loaiMayChu;

    // DUC TAO RIENG PHAN LUU TRU CHO GOI WEB
    LuuTruWeb(double dungLuong, double phiGB, string loaiMayChu)
    {
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }

    void nhapRieng()  // KHANH
    {
        do
        {
            InputDouble(this->dungLuong, "Nhap dung luong GB (> 0): ");
        } while (this->dungLuong <= 0);
        InputDouble(this->phiGB, "Nhap so phi moi GB: ");
        InputString(this->loaiMayChu, "Nhap loai may chu: ");
    }

    void xuatRieng()  // DUNG
    {
        OutputDouble(this->dungLuong, "So dung luong GB la: ");
        OutputDouble(this->phiGB, "So phi moi GB la: ");
        OutputString(this->loaiMayChu, "Loai may chu la: ");
    }

public:
    LuuTruWeb()  // KHANH
    {
        this->dungLuong = 0.0;
        this->phiGB = 0.0;
        this->loaiMayChu = "";
    }

    // DUC VIET HAM TAO CO THAM SO
    LuuTruWeb(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH,
              double phiCoBan, double dungLuong, double phiGB, string loaiMayChu) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan)
    {
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }

    LuuTruWeb(const LuuTruWeb &ltw) : DichVuWeb(ltw)  // DUNG
    {
        this->dungLuong = ltw.dungLuong;
        this->phiGB = ltw.phiGB;
        this->loaiMayChu = ltw.loaiMayChu;
    }

    virtual ~LuuTruWeb()  // KHANH
    {
    }

    virtual double tinhPhiDichVu() const  // DUC
    {
        double phi = this->phiCoBan + (this->dungLuong * this->phiGB);
        // CHI PHAN VUOT 100 GB MOI TINH NUA GIA
        if (this->dungLuong > 100)
        {
            phi = phi - (this->dungLuong - 100) * this->phiGB * 0.5;
        }
        return (phi > 0) ? phi : 0;
    }

    virtual string layLoai() const  // DUNG
    {
        return "LuuTruWeb";
    }

    // KHANH TAO BAN SAO VA NHAP THONG TIN LUU TRU
    virtual DichVuWeb *saoChep() const
    {
        return new LuuTruWeb(*this);
    }

    virtual void nhap()
    {
        DichVuWeb::nhap();
        nhapRieng();
    }

    virtual void xuat()  // DUNG
    {
        cout << "LUU TRU WEB" << endl;
        DichVuWeb::xuat();
        xuatRieng();
        double phidichvu = tinhPhiDichVu();
        OutputDouble(phidichvu, "Phi dich vu luu tru web: ");
    }
};

// DUNG KHAI BAO LOP GOI WEB VA VIET HAM TAO MAC DINH
class GoiWebTronGoi : public TenMien, public LuuTruWeb
{
public:
    GoiWebTronGoi() : DichVuWeb(), TenMien(), LuuTruWeb() {}

    // KHANH KHOI TAO CA TEN MIEN VA LUU TRU
    GoiWebTronGoi(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH, double phiCoBan,
                  string tenMien, int soNam, double phiNam,
                  double dungLuong, double phiGB, string loaiMayChu) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan),
                                                                       TenMien(tenMien, soNam, phiNam),
                                                                       LuuTruWeb(dungLuong, phiGB, loaiMayChu) {}

    // DUC VIET HAM TAO SAO CHEP
    GoiWebTronGoi(const GoiWebTronGoi &gwtg) : DichVuWeb(gwtg), TenMien(gwtg), LuuTruWeb(gwtg)
    {
    }

    // DUNG VIET HAM HUY VA TINH TIEN GOI WEB
    virtual ~GoiWebTronGoi() {}

    virtual double tinhPhiDichVu() const
    {
        double tong = this->phiCoBan + this->soNam * this->phiNam + this->dungLuong * this->phiGB - 100000;
        return (tong > 0) ? tong : 0;
    }

    virtual string layLoai() const  // DUC
    {
        return "GoiWebTronGoi";
    }

    virtual DichVuWeb *saoChep() const  // KHANH
    {
        return new GoiWebTronGoi(*this);
    }

    virtual void nhap()  // DUC
    {
        DichVuWeb::nhap();
        TenMien::nhapRieng();
        LuuTruWeb::nhapRieng();
    }

    virtual void xuat()  // KHANH
    {
        cout << "GOI WEB TRON GOI" << endl;
        DichVuWeb::xuat();
        TenMien::xuatRieng();
        LuuTruWeb::xuatRieng();
        double phidichvu = tinhPhiDichVu();
        OutputDouble(phidichvu, "Phi dich vu tron goi website la: ");
    }
};

template <typename T>
void nhapDanhSach(T *a, int n)  // DUNG
{
    for (int i = 0; i < n; i++)
    {
        cout << "\n-----Nhap phan tu thu " << i + 1 << "------\n";
        cin >> a[i];
    }
}

template <typename T>
void HienThiDanhSach(T *a, int n)  // DUC
{
    if (n == 0)
    {
        cout << "\n Danh sach rong!\n";
        return;
    }
    for (int i = 0; i < n; i++)
    {
        cout << "\n(" << i << ")" << a[i];
    }
}

template <typename T>
void hoanVi(T &x, T &y)  // KHANH
{
    T tam = x;
    x = y;
    y = tam;
}

template <typename T>
int timKiemTheoMa(T *a, int n, string ma)  // DUC
{
    for (int i = 0; i < n; i++)
    {
        if (a[i] == ma)
        {
            return i;
        }
    }
    return -1;
}

template <typename T>
int demKhacNCC(T *a, int n, string ncc)  // KHANH
{
    int dem = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] != ncc)
        {
            dem++;
        }
    }
    return dem;
}

template <typename T>
bool xoaTaiViTri(T *a, int &n, int k)  // DUNG
{
    if (k < 0 || k >= n)
    {
        return false;
    }
    // DON CAC PHAN TU SAU VI TRI K LEN MOT O
    for (int i = k; i < n - 1; i++)
    {
        a[i] = a[i + 1];
    }
    n--;
    return true;
}

template <typename T>
double tinhTongPhi(T *a, int n)  // DUC
{
    double tong = 0;
    for (int i = 0; i < n; i++)
    {
        tong += a[i].tinhPhiDichVu();
    }
    return tong;
}

template <typename T>
void sapXepTangDan(T *a, int n)  // KHANH
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (a[j] < a[i])
            {
                hoanVi(a[i], a[j]);
            }
        }
    }
}

// DUC KHAI BAO MANG TEN MIEN VA KHOI TAO DANH SACH
class CongTyHosting
{
private:
    TenMien *ds;
    int n;

public:
    CongTyHosting()
    {
        this->ds = NULL;
        this->n = 0;
    }

    ~CongTyHosting()  // KHANH
    {
        delete[] this->ds;
    }

    void nhap()  // DUNG
    {
        do
        {
            InputInt(this->n, "Nhap so luong ten mien (> 0): ");
        } while (this->n <= 0);
        delete[] this->ds;
        this->ds = new TenMien[this->n];
        nhapDanhSach(this->ds, this->n);
    }

    // DUC XUAT DANH SACH VA TIM THEO MA
    void xuat()
    {
        cout << "\n --- DANH SACH TEN MIEN (" << this->n << " phan tu) ----\n";
        HienThiDanhSach(this->ds, this->n);
    }

    void timTheoMa()
    {
        string ma;
        InputString(ma, "Nhap ma dich vu can tim: ");

        int vt = timKiemTheoMa(this->ds, this->n, ma);
        if (vt != -1)
        {
            cout << "\nTim thay tai vi tri k = " << vt << ":\n"
                 << this->ds[vt];
        }
        else
        {
            cout << "\nKhong tim thay ma " << ma << "!\n";
        }
    }

    void demKhacNhaCC()  // KHANH
    {
        string ncc;
        InputString(ncc, "Nhap ten nha cung cap: ");

        int kq = demKhacNCC(this->ds, this->n, ncc);
        cout << "\nSo dich vu KHONG phai cua \"" << ncc << "\" la: " << kq << "\n";
    }

    void xoaViTriK()  // DUNG
    {
        if (this->n == 0)
        {
            cout << "\nDanh sach rong!\n";
            return;
        }
        int k;
        cout << "Nhap vi tri k can xoa (0 .. " << this->n - 1 << "): ";
        cin >> k;
        if (xoaTaiViTri(this->ds, this->n, k))
        {
            cout << "\nDa xoa thanh cong phan tu tai vi tri " << k << "!\n";
        }
        else
        {
            cout << "\nVi tri k khong hop le!\n";
        }
    }

    void tongPhi()  // DUC
    {
        double tong = tinhTongPhi(this->ds, this->n);
        OutputDouble(tong, "Tong phi dich vu: ");
    }

    void sapXep()  // KHANH
    {
        sapXepTangDan(this->ds, this->n);
        cout << "\nDa sap xep danh sach tang dan theo phi dich vu!\n";
    }

    void taoDuLieuMau()  // DUNG
    {
        delete[] this->ds;
        this->n = 5;
        this->ds = new TenMien[this->n];
        this->ds[0] = TenMien("TM01", "Nguyen Van An", "DICHVURIGHT", "10/01/2025", "10/01/2027", 100000, "dichvuright.com", 2, 350000);
        this->ds[1] = TenMien("TM02", "Tran Thi Binh", "SUNIHOST", "15/02/2025", "15/02/2029", 200000, "sunihost.com", 4, 300000);
        this->ds[2] = TenMien("TM03", "Le Quoc Huy", "THUECLOUD", "01/03/2025", "01/03/2028", 100000, "thuecloud.vn", 3, 300000);
        this->ds[3] = TenMien("TM04", "Pham Thu Trang", "DICHVUDARK", "20/03/2025", "20/03/2027", 100000, "dvd.vn", 2, 400000);
        this->ds[4] = TenMien("TM05", "Do Minh Khang", "VIEROUTER", "05/04/2025", "05/04/2030", 150000, "vierouter.com", 5, 250000);
    }
};

// DUNG KHAI BAO VA CAP PHAT MANG CON TRO
template <typename T>
class DanhSach
{
private:
    T **ds;
    int n;
    int sucChua;
public:
    DanhSach(int sc = 10)
    {
        this->n = 0;
        this->sucChua = sc;
        this->ds = new T *[this->sucChua];
    }

    DanhSach(const DanhSach &O)  // KHANH
    {
        this->n = O.n;
        this->sucChua = O.sucChua;
        this->ds = new T *[this->sucChua];
        // TAO BAN SAO RIENG CHO TUNG DICH VU
        for (int i = 0; i < this->n; i++)
        {
            this->ds[i] = O.ds[i]->saoChep();
        }
    }

    ~DanhSach()  // DUC
    {
        for (int i = 0; i < this->n; i++)
        {
            delete this->ds[i];
        }
        delete[] this->ds;
    }

    void ThemCuoi(T *x)  // DUNG
    {
        if (this->n == this->sucChua)
        {
            this->sucChua = this->sucChua * 2;
            T **moi = new T *[this->sucChua];
            for (int i = 0; i < this->n; i++)
            {
                moi[i] = this->ds[i];
            }
            delete[] this->ds;
            this->ds = moi;
        }
        this->ds[this->n++] = x;
    }

    void hienThi()  // KHANH
    {
        if (this->n == 0)
        {
            cout << "\nDanh sach rong!\n";
            return;
        }
        cout << "\n=== DANH SACH DICH VU WEB (" << this->n << " phan tu) ===\n";
        for (int i = 0; i < this->n; i++)
        {
            cout << "\n--- STT " << i + 1 << " ---\n";
            this->ds[i]->xuat();
        }
    }

    double tinhTongPhiDichVu()  // DUC
    {
        double tong = 0;
        for (int i = 0; i < this->n; i++)
        {
            tong += this->ds[i]->tinhPhiDichVu();
        }
        return tong;
    }

    void timPhiLonNhat()  // KHANH
    {
        if (this->n == 0)
        {
            cout << "\nDanh sach rong!\n";
            return;
        }
        int vtMax = 0;
        for (int i = 1; i < this->n; i++)
        {
            // NEU BANG PHI THI GIU LAI DICH VU DA TIM THAY
            if (this->ds[i]->tinhPhiDichVu() > this->ds[vtMax]->tinhPhiDichVu())
            {
                vtMax = i;
            }
        }
        cout << "\nDich vu co phi lon nhat la:\n";
        this->ds[vtMax]->xuat();
    }

    int demTheoLoai(string loai)  // DUNG
    {
        int dem = 0;
        for (int i = 0; i < this->n; i++)
        {
            if (this->ds[i]->layLoai() == loai)
            {
                dem++;
            }
        }
        return dem;
    }

    double tinhTrungBinhTheoLoai(string loai)  // DUC
    {
        double tong = 0;
        int dem = 0;
        for (int i = 0; i < this->n; i++)
        {
            if (this->ds[i]->layLoai() == loai)
            {
                tong += this->ds[i]->tinhPhiDichVu();
                dem++;
            }
        }
        if (dem == 0)
            return 0;
        return tong / dem;
    }

    void sapXepPhiCoBanGiamDan()  // DUNG
    {
        for (int i = 0; i < this->n - 1; i++)
        {
            for (int j = i + 1; j < this->n; j++)
            {
                if (this->ds[i]->getPhiCoBan() < this->ds[j]->getPhiCoBan())
                {
                    hoanVi(this->ds[i], this->ds[j]);
                }
            }
        }
    }
};

void taoDuLieuMau(DanhSach<DichVuWeb> &ds)
{
    // KHANH THEM TEN MIEN, DUNG THEM LUU TRU, DUC THEM GOI WEB
    ds.ThemCuoi(new TenMien("TM01", "Nguyen Van An", "Mat Bao", "10/01/2025", "10/01/2027", 100000, "anstore.vn", 2, 350000));
    ds.ThemCuoi(new TenMien("TM02", "Tran Thi Binh", "PA Viet Nam", "15/02/2025", "15/02/2029", 200000, "binhtech.com", 4, 300000));

    ds.ThemCuoi(new LuuTruWeb("LT01", "Le Hoang Cuong", "Viettel IDC", "01/03/2025", "01/03/2026", 150000, 80, 12000, "Shared Hosting"));
    ds.ThemCuoi(new LuuTruWeb("LT02", "Pham Minh Dung", "FPT Cloud", "20/03/2025", "20/03/2026", 300000, 160, 15000, "VPS Linux"));

    ds.ThemCuoi(new GoiWebTronGoi("GT01", "Hoang Gia Bao", "Mat Bao", "05/04/2025", "05/04/2027", 250000, "giabao.vn", 2, 300000, 100, 10000, "Cloud Server"));
    ds.ThemCuoi(new GoiWebTronGoi("GT02", "Vo Thanh Ha", "AZDIGI", "12/05/2025", "12/05/2028", 400000, "thanhha.com.vn", 3, 350000, 200, 12000, "Dedicated Server"));
}

// PHAN 8A, DUNG LAM MUC 1, 2, 5 VA XU LY KHI CHON SAI
// KHANH LAM MUC 3 VA 4, DUC LAM MUC 6 VA 7
void menu8a(CongTyHosting &ct)
{
    int chon;
    do
    {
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

        switch (chon)
        {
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

// PHAN 8B, DUC VIET VONG LAP VA XU LY CAC MUC 0, 2, 3, 6
// KHANH LAM MUC 1 VA 4, DUNG LAM MUC 5 VA 7
void menu8b(DanhSach<DichVuWeb> &ds)
{
    int chon;
    do
    {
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

        switch (chon)
        {
        case 1:
        {
            int loai;
            cout << "Chon loai (1. TenMien | 2. LuuTruWeb | 3. GoiWebTronGoi): ";
            cin >> loai;
            DichVuWeb *dv = NULL;
            if (loai == 1) dv = new TenMien();
            else if (loai == 2) dv = new LuuTruWeb();
            else if (loai == 3) dv = new GoiWebTronGoi();
            else
            {
                cout << "Loai khong hop le!\n";
                break;
            }
            dv->nhap();
            ds.ThemCuoi(dv);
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

        case 5:
        {
            string loai;
            cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
            getline(cin >> ws, loai);
            cout << "So luong dich vu loai " << loai << " la: "
                 << ds.demTheoLoai(loai) << "\n";
            break;
        }

        case 6:
        {
            string loai;
            cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
            getline(cin >> ws, loai);
            int dem = ds.demTheoLoai(loai);
            // KHONG CO DICH VU THI BO QUA PHEP CHIA
            if (dem == 0)
            {
                cout << "Khong co dich vu nao thuoc loai " << loai << "!\n";
            }
            else
            {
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

// KHANH NAP DU LIEU MAU VA GHEP HAI PHAN 8A, 8B
int main()
{
    CongTyHosting congTy;
    congTy.taoDuLieuMau();

    DanhSach<DichVuWeb> danhSachDV;
    taoDuLieuMau(danhSachDV);

    int chon;
    do
    {
        cout << "\n================ MENU CHINH ================\n";
        cout << "1. Phan 8a - Quan ly TenMien (CongTyHosting)\n";
        cout << "2. Phan 8b - Quan ly cac loai DichVuWeb (DanhSach<T>)\n";
        cout << "0. Thoat\n";
        cout << "Moi chon: ";
        cin >> chon;

        switch (chon)
        {
        case 1: menu8a(congTy); break;
        case 2: menu8b(danhSachDV); break;
        case 0: cout << "Ket thuc chuong trinh!\n"; break;
        default: cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
