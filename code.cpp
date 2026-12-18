#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// CAC HAM HELPER GIUP THUC HIEN CAC CONG VIEC LAP LAI O DUOI NGAN HON
void InputString(string &str, const string &p)
{ // HAM NHAP CHUOI CO KHOANG TRANG (BO ENTER THUA DE KHONG BI TROI LENH)
    cout << p;
    getline(cin >> ws, str);
}
void Input(string &str, const string &p)
{ // HAM NHAP CHUOI KHONG CO KHOANG TRANG
    cout << p;
    cin >> str;
}
void OutputString(const string &str, const string &p)
{ // HAM XUAT CHUOI
    cout << p << str << endl;
}
// fixed << setprecision LA HAM CUA iomanip
void FormatDouble(double num)
{ // HAM DINH DANG SO THUC KHONG LAY SO LE DE KHONG HIEN DANG e+06
    cout << fixed << setprecision(0) << num << endl;
}
void OutputDouble(double num, const string &p)
{ // HAM XUAT SO THUC
    cout << p;
    FormatDouble(num);
}
void OutputInt(const int &num, const string &p)
{ // HAM XUAT SO NGUYEN
    cout << p << num << endl;
}
void InputDouble(double &num, const string &p)
{ // DUNG DE NHAP SO THUC
    cout << p;
    cin >> num;
    while (num < 0)
    { // SINH RA DE TRANH VIEC NUM NHO HON KHONG, NHAP SAI THI BAT NHAP LAI
        cout << "Ban da nhap so be hon 0 vui long nhap lai: ";
        cin >> num;
    }
}
void InputInt(int &num, const string &p)
{ // DUNG DE NHAP SO NGUYEN
    cout << p;
    cin >> num;
    while (num < 0)
    { // SINH RA DE TRANH VIEC NUM NHO HON KHONG, NHAP SAI THI BAT NHAP LAI
        cout << "Ban da nhap so be hon 0 vui long nhap lai: ";
        cin >> num;
    }
}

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
    DichVuWeb()
    { // HAM KHONG CO THAM SO
        this->maDV = "";
        this->tenKH = "";
        this->NhaCC = "";
        this->ngayDK = "";
        this->ngayHH = "";
        this->phiCoBan = 0.0;
    }
    DichVuWeb(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH, double phiCoBan)
    { // HAM CO THAM SO
        this->maDV = maDV;
        this->tenKH = tenKH;
        this->NhaCC = NhaCC;
        this->ngayDK = ngayDK;
        this->ngayHH = ngayHH;
        this->phiCoBan = phiCoBan;
    }
    DichVuWeb(const DichVuWeb &dv)
    { // HAM SAO CHEP
        this->maDV = dv.maDV;
        this->tenKH = dv.tenKH;
        this->NhaCC = dv.NhaCC;
        this->ngayDK = dv.ngayDK;
        this->ngayHH = dv.ngayHH;
        this->phiCoBan = dv.phiCoBan;
    }

    // virtual DE KHI GOI DEN CON TRO ME CO THE TIM DEN DUNG HAM CON
    virtual ~DichVuWeb() {} // HAM HUY AO

    // CONST LAM CHO DOI TUONG KHONG DOI (CHI DOC)
    // = 0 BIEN THANH HAM THUAN AO (CHUA CO THAN HAM, BAT BUOC LOP CON VIET LAI)
    virtual double tinhPhiDichVu() const = 0; // HAM THUAN AO TINH PHI DICH VU

    virtual string layLoai() const = 0;     // HAM THUAN AO LAY LOAI
    virtual DichVuWeb *saoChep() const = 0; // HAM THUAN AO SAO CHEP

    virtual void nhap()
    { // HAM NHAP THONG TIN DICH VU
        InputString(this->maDV, "Nhap ma dich vu: ");
        InputString(this->tenKH, "Nhap ten khach hang: ");
        InputString(this->NhaCC, "Nhap nha cung cap: ");
        InputString(this->ngayDK, "Nhap ngay dang ky dd/mm/yyyy: "); // dd/mm/yyyy DINH DANG NGAY/THANG/NAM
        InputString(this->ngayHH, "Nhap ngay het han dd/mm/yyyy: ");
        InputDouble(this->phiCoBan, "Nhap so phi co ban: ");
    }
    virtual void xuat()
    { // HAM XUAT THONG TIN DICH VU
        OutputString(this->maDV, "Ma dich vu: ");
        OutputString(this->tenKH, "Ten khach hang: ");
        OutputString(this->NhaCC, "Nha cung cap: ");
        OutputString(this->ngayDK, "Ngay dang ky: ");
        OutputString(this->ngayHH, "Ngay het han: ");
        OutputDouble(this->phiCoBan, "So phi co ban: ");
    }
    double getPhiCoBan()
    { // HAM LAY PHI CO BAN
        return this->phiCoBan;
    }
};
// virtual (KE THUA AO) DUNG DE KHI GoiWebTronGoi KE THUA SE KHONG BI NHAN DOI DU LIEU
class TenMien : virtual public DichVuWeb
{
protected:
    string tenMien;
    int soNam;
    double phiNam;

    TenMien(string tenMien, int soNam, double phiNam)
    { // HAM PHU CHI KHOI TAO PHAN RIENG CUA TenMien DE GOI O GoiWebTronGoi
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }
    void nhapRieng()
    { // HAM NHAP RIENG DE TRANH NHAP LAP LAI DichVuWeb KHI GOI O GoiWebTronGoi
        InputString(this->tenMien, "Nhap ten mien: ");
        do
        {
            InputInt(this->soNam, "Nhap so nam (> 0): ");
        } while (this->soNam <= 0);
        InputDouble(this->phiNam, "Nhap so phi moi nam: ");
    }
    void xuatRieng()
    { // HAM XUAT RIENG DE TRANH XUAT LAP LAI DichVuWeb KHI GOI O GoiWebTronGoi
        OutputString(this->tenMien, "Ten mien: ");
        OutputInt(this->soNam, "So nam: ");
        OutputDouble(this->phiNam, "So Phi Nam: ");
    }

public:
    TenMien()
    { // HAM KHONG CO THAM SO
        this->tenMien = "";
        this->soNam = 0;
        this->phiNam = 0.0;
    }
    TenMien(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH,
            double phiCoBan, string tenMien,
            int soNam, double phiNam) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan)
    { // HAM CO THAM SO
        this->tenMien = tenMien;
        this->soNam = soNam;
        this->phiNam = phiNam;
    }
    TenMien(const TenMien &tm) : DichVuWeb(tm)
    { // HAM SAO CHEP
        this->tenMien = tm.tenMien;
        this->soNam = tm.soNam;
        this->phiNam = tm.phiNam;
    }

    virtual ~TenMien() {} // HAM HUY

    virtual double tinhPhiDichVu() const
    { // HAM TINH PHI DICH VU
        double phiDichVu = this->phiCoBan + (this->soNam * this->phiNam);
        if (phiDichVu < 0)
        {
            phiDichVu = 0;
        }
        if (this->soNam >= 3)
        {
            phiDichVu = phiDichVu * 0.9; // GIAM 10% CHO NHUNG DICH VU CO SO NAM DANG KY >= 3
        }
        return phiDichVu;
    }
    virtual string layLoai() const
    { // HAM LAY LOAI
        return "TenMien";
    }
    virtual DichVuWeb *saoChep() const
    { // HAM SAO CHEP DOI TUONG
        return new TenMien(*this);
    }

    virtual void nhap()
    { // HAM NHAP TEN MIEN
        DichVuWeb::nhap();
        nhapRieng();
    }
    virtual void xuat()
    { // HAM XUAT TEN MIEN
        cout << "TEN MIEN" << endl;
        DichVuWeb::xuat();
        xuatRieng();
        double phiDichVu = tinhPhiDichVu();
        OutputDouble(phiDichVu, "Phi dich vu ten mien: ");
    }
    bool operator==(string ma) const
    { // HAM SO SANH MA DV VOI MOT CHUOI
        return (this->maDV == ma);
    }
    bool operator!=(string ncc) const
    { // HAM SO SANH NCC VOI MOT CHUOI
        return (this->NhaCC != ncc);
    }
    bool operator<(const TenMien &tm) const
    { // HAM SO SANH PHI DICH VU VOI MOT DOI TUONG TenMien, BANG NHAU THI SO SANH SO NAM
        if (this->tinhPhiDichVu() != tm.tinhPhiDichVu())
        {
            return this->tinhPhiDichVu() < tm.tinhPhiDichVu();
        }
        return this->soNam < tm.soNam;
    }
    friend istream &operator>>(istream &is, TenMien &tm)
    { // HAM NHAP DU LIEU QUA TOAN TU >> (DUNG LAI HAM nhap)
        tm.nhap();
        return is;
    }
    friend ostream &operator<<(ostream &os, TenMien &tm)
    { // HAM XUAT DU LIEU QUA TOAN TU << (DUNG LAI HAM xuat)
        tm.xuat();
        return os;
    }
};
class LuuTruWeb : virtual public DichVuWeb
{
protected:
    double dungLuong;
    double phiGB;
    string loaiMayChu;

    LuuTruWeb(double dungLuong, double phiGB, string loaiMayChu)
    { // HAM PHU CHI KHOI TAO PHAN RIENG CUA LuuTruWeb DE GOI O GoiWebTronGoi
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }
    void nhapRieng()
    { // HAM NHAP RIENG DE TRANH LAP LAI 2 LAN KHI GOI O GoiWebTronGoi
        do
        {
            InputDouble(this->dungLuong, "Nhap dung luong GB (> 0): ");
        } while (this->dungLuong <= 0);
        InputDouble(this->phiGB, "Nhap so phi moi GB: ");
        InputString(this->loaiMayChu, "Nhap loai may chu: ");
    }
    void xuatRieng()
    { // HAM XUAT RIENG DE TRANH LAP LAI 2 LAN KHI GOI O GoiWebTronGoi
        OutputDouble(this->dungLuong, "So dung luong GB la: ");
        OutputDouble(this->phiGB, "So phi moi GB la: ");
        OutputString(this->loaiMayChu, "Loai may chu la: ");
    }

public:
    LuuTruWeb()
    { // HAM MAC DINH KO THAM SO
        this->dungLuong = 0.0;
        this->phiGB = 0.0;
        this->loaiMayChu = "";
    }
    LuuTruWeb(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH,
              double phiCoBan, double dungLuong, double phiGB, string loaiMayChu) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan)
    { // HAM CO THAM SO
        this->dungLuong = dungLuong;
        this->phiGB = phiGB;
        this->loaiMayChu = loaiMayChu;
    }
    LuuTruWeb(const LuuTruWeb &ltw) : DichVuWeb(ltw)
    { // HAM SAO CHEP
        this->dungLuong = ltw.dungLuong;
        this->phiGB = ltw.phiGB;
        this->loaiMayChu = ltw.loaiMayChu;
    }
    virtual ~LuuTruWeb()
    { // HAM HUY
    }
    virtual double tinhPhiDichVu() const
    { // HAM TINH PHI DICH VU
        double phi = this->phiCoBan + (this->dungLuong * this->phiGB);
        if (this->dungLuong > 100)
        {
            phi = phi - (this->dungLuong - 100) * this->phiGB * 0.5; // DUNG LUONG > 100 GB THI TRU THEM 50% PHAN VUOT
        }
        return (phi > 0) ? phi : 0;
    }
    virtual string layLoai() const
    { // HAM LAY LOAI
        return "LuuTruWeb";
    }
    virtual DichVuWeb *saoChep() const
    { // HAM SAO CHEP DOI TUONG
        return new LuuTruWeb(*this);
    }
    virtual void nhap()
    { // HAM NHAP LUU TRU WEB
        DichVuWeb::nhap();
        nhapRieng();
    }
    virtual void xuat()
    { // HAM XUAT LUU TRU WEB
        cout << "LUU TRU WEB" << endl;
        DichVuWeb::xuat();
        xuatRieng();
        double phidichvu = tinhPhiDichVu();
        OutputDouble(phidichvu, "Phi dich vu luu tru web: ");
    }
};
class GoiWebTronGoi : public TenMien, public LuuTruWeb
{
public:
    GoiWebTronGoi() : DichVuWeb(), TenMien(), LuuTruWeb() {} // HAM MAC DINH

    GoiWebTronGoi(string maDV, string tenKH, string NhaCC, string ngayDK, string ngayHH, double phiCoBan,
                  string tenMien, int soNam, double phiNam,
                  double dungLuong, double phiGB, string loaiMayChu) : DichVuWeb(maDV, tenKH, NhaCC, ngayDK, ngayHH, phiCoBan),
                                                                       TenMien(tenMien, soNam, phiNam),
                                                                       LuuTruWeb(dungLuong, phiGB, loaiMayChu) {} // HAM CO THAM SO

    GoiWebTronGoi(const GoiWebTronGoi &gwtg) : DichVuWeb(gwtg), TenMien(gwtg), LuuTruWeb(gwtg)
    { // HAM SAO CHEP
    }

    virtual ~GoiWebTronGoi() {} // HAM HUY GIAI PHONG BO NHO

    virtual double tinhPhiDichVu() const
    { // HAM TINH PHI DICH VU (TRU 100.000 KHUYEN MAI GOI)
        double tong = this->phiCoBan + this->soNam * this->phiNam + this->dungLuong * this->phiGB - 100000;
        return (tong > 0) ? tong : 0;
    }
    virtual string layLoai() const
    { // HAM LAY LOAI
        return "GoiWebTronGoi";
    }
    virtual DichVuWeb *saoChep() const
    { // HAM SAO CHEP DOI TUONG
        return new GoiWebTronGoi(*this);
    }
    virtual void nhap()
    { // HAM NHAP GOI WEB TRON GOI (CHI NHAP DichVuWeb 1 LAN)
        DichVuWeb::nhap();
        TenMien::nhapRieng();
        LuuTruWeb::nhapRieng();
    }
    virtual void xuat()
    { // HAM XUAT GOI WEB TRON GOI
        cout << "GOI WEB TRON GOI" << endl;
        DichVuWeb::xuat();
        TenMien::xuatRieng();
        LuuTruWeb::xuatRieng();
        double phidichvu = tinhPhiDichVu();
        OutputDouble(phidichvu, "Phi dich vu tron goi website la: ");
    }
};

// template <typename T> DUNG LAM KHUON HINH, DE VIET CODE 1 LAN DUY NHAT

template <typename T> // HAM NHAP DANH SACH PHAN TU (DUNG TOAN TU >>)
void nhapDanhSach(T *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\n-----Nhap phan tu thu " << i + 1 << "------\n";
        cin >> a[i];
    }
}
template <typename T> // HAM HIEN THI DANH SACH (DUNG TOAN TU <<)
void HienThiDanhSach(T *a, int n)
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
template <typename T> // HAM HOAN VI 2 PHAN TU
void hoanVi(T &x, T &y)
{
    T tam = x;
    x = y;
    y = tam;
}
template <typename T> // HAM TIM KIEM THEO MA (DUNG TOAN TU ==)
int timKiemTheoMa(T *a, int n, string ma)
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
template <typename T> // HAM DEM KHAC NCC (DUNG TOAN TU !=)
int demKhacNCC(T *a, int n, string ncc)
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
template <typename T> // HAM XOA PHAN TU O VI TRI K
bool xoaTaiViTri(T *a, int &n, int k)
{
    if (k < 0 || k >= n)
    {
        return false;
    }
    for (int i = k; i < n - 1; i++)
    {
        a[i] = a[i + 1];
    }
    n--;
    return true;
}
template <typename T> // HAM TINH TONG PHI DICH VU
double tinhTongPhi(T *a, int n)
{
    double tong = 0;
    for (int i = 0; i < n; i++)
    {
        tong += a[i].tinhPhiDichVu();
    }
    return tong;
}
template <typename T> // HAM SAP XEP TANG DAN (DUNG TOAN TU < VA hoanVi)
void sapXepTangDan(T *a, int n)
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
class CongTyHosting
{
private:
    TenMien *ds; // MANG DONG TEN MIEN
    int n;       // SO LUONG PHAN TU

public:
    CongTyHosting()
    { // HAM MAC DINH
        this->ds = NULL;
        this->n = 0;
    }
    ~CongTyHosting()
    { // HAM HUY
        delete[] this->ds;
    }

    void nhap()
    { // HAM DE NHAP DU LIEU
        do
        {
            InputInt(this->n, "Nhap so luong ten mien (> 0): ");
        } while (this->n <= 0);
        delete[] this->ds;               // CAN CO DE TRANH BI RO RI BO NHO (KHI DA CO DU LIEU MAU MA 8a NHAP LAI NUA)
        this->ds = new TenMien[this->n]; // KHOI TAO MOT MANG DONG MOI
        nhapDanhSach(this->ds, this->n); // HAM NHAP DANH SACH TU 5a
    }
    void xuat()
    { // HAM XUAT DANH SACH
        cout << "\n --- DANH SACH TEN MIEN (" << this->n << " phan tu) ----\n";
        HienThiDanhSach(this->ds, this->n); // HAM DA VIET TU 5b
    }
    void timTheoMa()
    { // HAM TIM DICH VU THEO MA
        string ma;
        InputString(ma, "Nhap ma dich vu can tim: ");

        int vt = timKiemTheoMa(this->ds, this->n, ma); // HAM DA VIET TU 5d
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
    void demKhacNhaCC()
    { // HAM DEM DICH VU KHAC NHA CUNG CAP
        string ncc;
        InputString(ncc, "Nhap ten nha cung cap: ");

        int kq = demKhacNCC(this->ds, this->n, ncc); // HAM DA VIET TU 5e
        cout << "\nSo dich vu KHONG phai cua \"" << ncc << "\" la: " << kq << "\n";
    }
    void xoaViTriK()
    { // HAM XOA PHAN TU TAI VI TRI K
        if (this->n == 0)
        { // SINH RA DE TRANH BI LOI KHI DANH SACH RONG
            cout << "\nDanh sach rong!\n";
            return;
        }
        int k;
        cout << "Nhap vi tri k can xoa (0 .. " << this->n - 1 << "): ";
        cin >> k;
        if (xoaTaiViTri(this->ds, this->n, k))
        { // SU DUNG HAM DA VIET TU 5f
            cout << "\nDa xoa thanh cong phan tu tai vi tri " << k << "!\n";
        }
        else
        {
            cout << "\nVi tri k khong hop le!\n";
        }
    }
    void tongPhi()
    { // HAM TINH TONG PHI
        double tong = tinhTongPhi(this->ds, this->n); // SU DUNG HAM DA VIET TU 5g
        OutputDouble(tong, "Tong phi dich vu: ");
    }
    void sapXep()
    { // HAM SAP XEP TANG DAN
        sapXepTangDan(this->ds, this->n); // SU DUNG HAM DA VIET TU 5h
        cout << "\nDa sap xep danh sach tang dan theo phi dich vu!\n";
    }
    void taoDuLieuMau()
    { // HAM TAO DU LIEU MAU CHO CongTyHosting
        delete[] this->ds; // GIAI PHONG BO NHO CU TRANH RO RI
        this->n = 5;
        this->ds = new TenMien[this->n];                                                                                                 // CAP PHAT MANG DONG MOI GOM 5 PHAN TU
        this->ds[0] = TenMien("TM01", "Nguyen Van An", "DICHVURIGHT", "10/01/2025", "10/01/2027", 100000, "dichvuright.com", 2, 350000); // 800.000 (2 NAM)
        this->ds[1] = TenMien("TM02", "Tran Thi Binh", "SUNIHOST", "15/02/2025", "15/02/2029", 200000, "sunihost.com", 4, 300000);       // 1.260.000 (4 NAM)
        this->ds[2] = TenMien("TM03", "Le Quoc Huy", "THUECLOUD", "01/03/2025", "01/03/2028", 100000, "thuecloud.vn", 3, 300000);        // 900.000 (3 NAM)
        this->ds[3] = TenMien("TM04", "Pham Thu Trang", "DICHVUDARK", "20/03/2025", "20/03/2027", 100000, "dvd.vn", 2, 400000);          // 900.000 (2 NAM)
        this->ds[4] = TenMien("TM05", "Do Minh Khang", "VIEROUTER", "05/04/2025", "05/04/2030", 150000, "vierouter.com", 5, 250000);     // 1.260.000 (5 NAM)
    }
};
template <typename T>
class DanhSach
{
private:
    T **ds;      // MANG DONG CON TRO (QUAN LY DA HINH)
    int n;       // SO LUONG PHAN TU
    int sucChua; // SUC CHUA CUA MANG DONG
public:
    DanhSach(int sc = 10)
    { // HAM KHOI TAO
        this->n = 0;
        this->sucChua = sc;
        this->ds = new T *[this->sucChua];
    }
    DanhSach(const DanhSach &O)
    { // HAM SAO CHEP
        this->n = O.n;
        this->sucChua = O.sucChua;
        this->ds = new T *[this->sucChua];
        for (int i = 0; i < this->n; i++)
        {
            this->ds[i] = O.ds[i]->saoChep(); // SAO CHEP TUNG DOI TUONG DE TRANH LOI GIAI PHONG 2 LAN
        }
    }
    ~DanhSach()
    { // LUC NAY NO CO 2 TANG DU LIEU TAO BANG new T*[sucChua] VA TAO BANG new TenMien(), LuuTruWeb(), ...
        for (int i = 0; i < this->n; i++)
        {                       // DUNG VONG FOR DE GIAI PHONG TUNG DOI TUONG O TANG 2
            delete this->ds[i]; // NHO virtual ~DichVuWeb() MA GOI DEN DUNG TUNG HAM HUY CUA LOP CON
        }
        delete[] this->ds; // GIAI PHONG TANG 1 LA MANG CON TRO ds
    }
    void ThemCuoi(T *x)
    { // HAM THEM PHAN TU VAO CUOI DANH SACH
        if (this->n == this->sucChua)
        { // XAY RA KHI MANG DAY NEN CAN PHAI MO RONG
            this->sucChua = this->sucChua * 2; // TANG SUC CHUA LEN GAP DOI
            T **moi = new T *[this->sucChua];  // XIN CAP PHAT MANG MOI
            for (int i = 0; i < this->n; i++)
            {
                moi[i] = this->ds[i]; // CHUYEN TOAN BO CON TRO CU SANG MANG MOI
            }
            delete[] this->ds; // DON DEP MANG CU TRANH RO RI BO NHO
            this->ds = moi;    // CHO DANH SACH TRO SANG MANG MOI
        }
        this->ds[this->n++] = x; // CHO PHAN TU X VAO CUOI DANH SACH VA TANG BIEN DEM PHAN TU LEN 1
    }
    void hienThi()
    { // HAM HIEN THI DANH SACH
        if (this->n == 0)
        { // TRANH TRUONG HOP DANH SACH RONG
            cout << "\nDanh sach rong!\n";
            return;
        }
        cout << "\n=== DANH SACH DICH VU WEB (" << this->n << " phan tu) ===\n";
        for (int i = 0; i < this->n; i++)
        {
            cout << "\n--- STT " << i + 1 << " ---\n";
            this->ds[i]->xuat(); // GOI HAM XUAT CUA DOI TUONG CON
        }
    }
    double tinhTongPhiDichVu()
    { // HAM TINH TONG PHI DICH VU
        double tong = 0;
        for (int i = 0; i < this->n; i++)
        {
            tong += this->ds[i]->tinhPhiDichVu(); // GOI HAM TINH PHI DICH VU CUA DOI TUONG CON
        }
        return tong;
    }
    void timPhiLonNhat()
    { // HAM TIM DICH VU CO PHI LON NHAT
        if (this->n == 0)
        { // TRANH TRUONG HOP DANH SACH RONG
            cout << "\nDanh sach rong!\n";
            return;
        }
        int vtMax = 0; // KHOI TAO COI DS[0] LA MAX
        for (int i = 1; i < this->n; i++)
        {
            // DS LA MANG CON TRO NEN CAN DUNG TOAN TU -> DE GOI HAM CUA DOI TUONG CON
            if (this->ds[i]->tinhPhiDichVu() > this->ds[vtMax]->tinhPhiDichVu())
            { // SO SANH PHI DICH VU CUA DOI TUONG CON
                vtMax = i;
            }
        }
        cout << "\nDich vu co phi lon nhat la:\n";
        this->ds[vtMax]->xuat(); // GOI HAM XUAT CUA DOI TUONG CON
    }
    int demTheoLoai(string loai)
    { // HAM DEM SO LUONG DICH VU THEO LOAI
        int dem = 0;
        for (int i = 0; i < this->n; i++)
        {
            if (this->ds[i]->layLoai() == loai)
            { // SO SANH LOAI CUA DOI TUONG CON VOI LOAI TRUYEN VAO
                dem++;
            }
        }
        return dem;
    }

    double tinhTrungBinhTheoLoai(string loai)
    { // HAM TINH TRUNG BINH PHI DICH VU THEO LOAI
        double tong = 0;
        int dem = 0;
        for (int i = 0; i < this->n; i++)
        {
            if (this->ds[i]->layLoai() == loai)
            { // SO SANH LOAI CUA DOI TUONG CON VOI LOAI TRUYEN VAO
                tong += this->ds[i]->tinhPhiDichVu(); // CONG PHI DICH VU CUA DOI TUONG CON
                dem++;
            }
        }
        if (dem == 0)
            return 0;
        return tong / dem;
    }

    void sapXepPhiCoBanGiamDan()
    { // HAM SAP XEP DANH SACH THEO PHI CO BAN GIAM DAN
        for (int i = 0; i < this->n - 1; i++)
        {
            for (int j = i + 1; j < this->n; j++)
            {
                if (this->ds[i]->getPhiCoBan() < this->ds[j]->getPhiCoBan())
                { // SO SANH PHI CO BAN CUA DOI TUONG CON
                    hoanVi(this->ds[i], this->ds[j]);
                }
            }
        }
    }
};
void taoDuLieuMau(DanhSach<DichVuWeb> &ds)
{ // HAM TAO DU LIEU MAU 6 DOI TUONG DU 3 LOAI
    // 2 TEN MIEN
    ds.ThemCuoi(new TenMien("TM01", "Nguyen Van An", "Mat Bao", "10/01/2025", "10/01/2027", 100000, "anstore.vn", 2, 350000));
    ds.ThemCuoi(new TenMien("TM02", "Tran Thi Binh", "PA Viet Nam", "15/02/2025", "15/02/2029", 200000, "binhtech.com", 4, 300000));
    // 2 LUU TRU WEB
    ds.ThemCuoi(new LuuTruWeb("LT01", "Le Hoang Cuong", "Viettel IDC", "01/03/2025", "01/03/2026", 150000, 80, 12000, "Shared Hosting"));
    ds.ThemCuoi(new LuuTruWeb("LT02", "Pham Minh Dung", "FPT Cloud", "20/03/2025", "20/03/2026", 300000, 160, 15000, "VPS Linux"));
    // 2 GOI WEB TRON GOI
    ds.ThemCuoi(new GoiWebTronGoi("GT01", "Hoang Gia Bao", "Mat Bao", "05/04/2025", "05/04/2027", 250000, "giabao.vn", 2, 300000, 100, 10000, "Cloud Server"));
    ds.ThemCuoi(new GoiWebTronGoi("GT02", "Vo Thanh Ha", "AZDIGI", "12/05/2025", "12/05/2028", 400000, "thanhha.com.vn", 3, 350000, 200, 12000, "Dedicated Server"));
}
void menu8a(CongTyHosting &ct)
{ // MENU QUAN LY CongTyHosting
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
        case 1: ct.nhap(); break;             // GOI HAM NHAP CUA CongTyHosting
        case 2: ct.xuat(); break;             // GOI HAM XUAT CUA CongTyHosting
        case 3: ct.timTheoMa(); break;        // GOI HAM TIM THEO MA CUA CongTyHosting
        case 4: ct.demKhacNhaCC(); break;     // GOI HAM DEM KHAC NCC CUA CongTyHosting
        case 5: ct.xoaViTriK(); break;        // GOI HAM XOA VI TRI K CUA CongTyHosting
        case 6: ct.tongPhi(); break;          // GOI HAM TINH TONG PHI CUA CongTyHosting
        case 7: ct.sapXep(); ct.xuat(); break; // GOI HAM SAP XEP CUA CongTyHosting
        case 0: break;
        default: cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}
void menu8b(DanhSach<DichVuWeb> &ds)
{ // MENU QUAN LY DA HINH DanhSach<DichVuWeb>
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
        { // THEM DICH VU MOI VAO DANH SACH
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
        case 2: // HIEN THI DANH SACH
            ds.hienThi();
            break;
        case 3: // TINH TONG PHI DICH VU
            cout << "\nTong phi dich vu: " << fixed << setprecision(0)
                 << ds.tinhTongPhiDichVu() << " VND\n";
            break;
        case 4: // TIM DICH VU CO PHI LON NHAT
            ds.timPhiLonNhat();
            break;
        case 5:
        { // DEM SO LUONG DICH VU THEO LOAI
            string loai;
            cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
            getline(cin >> ws, loai);
            cout << "So luong dich vu loai " << loai << " la: "
                 << ds.demTheoLoai(loai) << "\n";
            break;
        }
        case 6:
        { // TINH TRUNG BINH PHI DICH VU THEO LOAI
            string loai;
            cout << "Nhap loai dich vu (TenMien / LuuTruWeb / GoiWebTronGoi): ";
            getline(cin >> ws, loai);
            int dem = ds.demTheoLoai(loai);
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
        case 7: // SAP XEP DANH SACH THEO PHI CO BAN GIAM DAN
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

int main()
{
    CongTyHosting congTy;
    congTy.taoDuLieuMau(); // NAP SAN DU LIEU MAU CHO PHAN 8a

    DanhSach<DichVuWeb> danhSachDV;
    taoDuLieuMau(danhSachDV); // NAP SAN DU LIEU MAU CHO PHAN 8b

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
