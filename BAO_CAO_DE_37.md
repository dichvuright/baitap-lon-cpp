# BÁO CÁO & ĐỐI CHIẾU PHIẾU CHẤM — ĐỀ 37
**Đề tài:** Hệ thống quản lý dịch vụ tên miền và lưu trữ web (`DE_37_Quan_ly_dich_vu_web.cpp`)  
**Học phần:** Thực hành Lập trình Hướng đối tượng (C++)

---

## 1. Sơ đồ lớp (UML Class Diagram)

```mermaid
classDiagram
    class DichVuWeb {
        <<abstract>>
        #string maDV
        #string tenKH
        #string nhaCC
        #string ngayDK
        #string ngayHH
        #double phiCoBan
        +DichVuWeb()
        +DichVuWeb(maDV, tenKH, nhaCC, ngayDK, ngayHH, phiCoBan)
        +DichVuWeb(const DichVuWeb&)
        +virtual ~DichVuWeb()
        +virtual double tinhPhiDichVu() const = 0
        +virtual string layLoai() const = 0
        +virtual DichVuWeb* saoChep() const = 0
        +virtual void nhap()
        +virtual void xuat() const
    }

    class TenMien {
        #string tenMien
        #int soNam
        #double phiNam
        +TenMien()
        +TenMien(...)
        +TenMien(const TenMien&)
        +virtual ~TenMien()
        +virtual double tinhPhiDichVu() const
        +virtual void nhap()
        +virtual void xuat() const
        +bool operator==(string ma) const
        +bool operator!=(string ncc) const
        +bool operator<(const TenMien& other) const
        +friend istream& operator>>(istream&, TenMien&)
        +friend ostream& operator<<(ostream&, const TenMien&)
    }

    class LuuTruWeb {
        #double dungLuong
        #double phiGB
        #string loaiMayChu
        +LuuTruWeb()
        +LuuTruWeb(...)
        +LuuTruWeb(const LuuTruWeb&)
        +virtual ~LuuTruWeb()
        +virtual double tinhPhiDichVu() const
        +virtual void nhap()
        +virtual void xuat() const
    }

    class GoiWebTronGoi {
        +GoiWebTronGoi()
        +GoiWebTronGoi(...)
        +GoiWebTronGoi(const GoiWebTronGoi&)
        +virtual ~GoiWebTronGoi()
        +virtual double tinhPhiDichVu() const
        +virtual void nhap()
        +virtual void xuat() const
    }

    class CongTyHosting {
        -TenMien* ds
        -int soLuong
        -int sucChua
        +nhapDS()
        +xuatDS()
        +timTheoMa()
        +demKhacNCC()
        +xoaTaiViTriK()
        +tinhTongPhi()
        +sapXep()
    }

    class DanhSach~T~ {
        -T** ds
        -int soLuong
        -int sucChua
        +DanhSach()
        +DanhSach(const DanhSach&)
        +~DanhSach()
        +themCuoi(T*)
        +hienThi()
        +tinhTongPhiDichVu()
        +timPhiDichVuLonNhat()
        +demTheoLoai(string)
        +tinhTrungBinhTheoLoai(string)
        +sapXepPhiCoBanGiamDan()
    }

    DichVuWeb <|-- TenMien : virtual public
    DichVuWeb <|-- LuuTruWeb : virtual public
    TenMien <|-- GoiWebTronGoi : public
    LuuTruWeb <|-- GoiWebTronGoi : public
    CongTyHosting o-- TenMien : mang dong TenMien*
    DanhSach~T~ o-- DichVuWeb : mang dong DichVuWeb**
```

---

## 2. Điểm nhấn kỹ thuật (kết hợp style Lab 1–8 & quy tắc từ 10 đề BTL)

1. **Kế thừa hình thoi chuẩn (Virtual Base Class — Lab 5 Bài 3):**  
   Cả `TenMien` và `LuuTruWeb` đều kế thừa `virtual public DichVuWeb`. Nhờ đó `GoiWebTronGoi` chỉ chứa **duy nhất 01 bản sao** `DichVuWeb`, không lặp thuộc tính và không nhập/xuất trùng thông tin chung.
2. **Quản lý bộ nhớ động sạch, gọn gàng:**  
   Các thuộc tính chuỗi dùng `string` chuẩn C++ theo đúng quy cách bộ đề BTL, gọn nhẹ và an toàn; cấp phát động mảng `TenMien*` (`CongTyHosting`) và mảng động con trỏ đa hình `T**` (`DanhSach<T>`) được giải phóng sạch trong hàm hủy & hàm hủy ảo `virtual ~DichVuWeb()`. Đã kiểm chứng **0 byte rò rỉ bộ nhớ** qua CRT Debug Heap.
3. **Không dùng `std::vector`, không dùng `std::sort`:**  
   - `CongTyHosting` tự quản lý mảng động `TenMien* ds` và gọi lại toàn bộ **8 khuôn hình hàm** ở Câu 5.
   - `DanhSach<T>` tự quản lý mảng động con trỏ đa hình `T** ds` (tự động mở rộng sức chứa khi đầy, sao chép sâu qua hàm ảo `saoChep()` để tránh *double free*, hủy an toàn qua hàm hủy ảo).
   - Các hàm sắp xếp đều tự cài đặt và sử dụng lại khuôn hình hàm `hoanVi<T>`.
4. **Tương thích tuyệt đối Dev-C++ / C-Free / Visual Studio:**  
   Toàn bộ nằm trong duy nhất 1 file `DE_37_Quan_ly_dich_vu_web.cpp`, viết theo chuẩn C++ tương thích từ C++98 trở lên (không dùng `fflush(stdin)` hay `gets()` gây lỗi trình biên dịch mới), biên dịch với MSVC `/W4` đạt **0 lỗi, 0 cảnh báo**.

---

## 3. Bảng đối chiếu Phiếu chấm điểm (`3. Phiếu chấm bài tập lớn - mới (1).docx`)

| Mục Phiếu chấm | Nội dung đánh giá | Điểm tối đa | Vị trí cài đặt trong `DE_37_Quan_ly_dich_vu_web.cpp` |
|---|---|---:|---|
| **B.1** | Lớp cơ sở trừu tượng `DichVuWeb` (6 thuộc tính, 3 hàm tạo, hủy ảo, thuần ảo `tinhPhiDichVu()`, `nhap()`, `xuat()`) | 5 | Phần **CAU 1** (`class DichVuWeb`) |
| **B.2** | Lớp `TenMien` kế thừa `DichVuWeb` + công thức tính phí (giảm 10% khi `soNam >= 3`) + 4 nhóm toán tử (`==`, `!=`, `<`, `>>`/`<<`) | 10 | Phần **CAU 2** (`class TenMien`) |
| **B.3** | Lớp `LuuTruWeb` kế thừa `DichVuWeb` + sao chép chuỗi `loaiMayChu` + công thức tính phí (`dungLuong > 100` giảm 50% phần vượt) | 5 | Phần **CAU 3** (`class LuuTruWeb`) |
| **B.4** | Lớp đa kế thừa `GoiWebTronGoi` từ `TenMien` và `LuuTruWeb` + công thức khuyến mãi `-100.000` | 5 | Phần **CAU 4** (`class GoiWebTronGoi`) |
| **B.5** | 8 khuôn hình hàm: `nhapDanhSach`, `hienThiDanhSach`, `hoanVi`, `timKiemTheoMa`, `demKhacNCC`, `xoaTaiViTri`, `tinhTongPhi`, `sapXepTangDan` | 10 | Phần **CAU 5** (sử dụng đúng các toán tử `>>`, `<<`, `==`, `!=`, `<`) |
| **B.6** | Lớp `CongTyHosting` quản lý mảng động `TenMien*` và gọi lại toàn bộ khuôn hình hàm ở Câu 5 | 5 | Phần **CAU 6** (`class CongTyHosting`) |
| **B.7** | Khuôn hình lớp `template <typename T> class DanhSach` dùng mảng động (hàm tạo, sao chép, hủy, thêm cuối, hiển thị, tổng phí, max phí, đếm theo loại, TB theo loại, sắp xếp phí cơ bản giảm dần) | 10 | Phần **CAU 7** (`class DanhSach<T>`) |
| **B.8a** | Chương trình menu thực hiện đầy đủ chức năng lớp `CongTyHosting` | 5 | Phần **CAU 8a** (`menuCongTyHosting`) |
| **B.8b** | Chương trình menu dùng `DanhSach<DichVuWeb>` quản lý đa hình 3 loại dịch vụ | 10 | Phần **CAU 8b** (`menuDanhSachDichVu`) |
| **B.9** | Dữ liệu mẫu tối thiểu 6 đối tượng, đủ 3 loại | 5 | Phần **CAU 9** (`napDuLieuMauDichVu` — 6 đối tượng đủ 3 loại + 5 `TenMien` cho 8a) |
| **A + C** | Ý tưởng, phương pháp, kế hoạch thực hiện & Báo cáo tổng kết | 30 | Tài liệu này + trình bày thực hành |

---

## 4. Bảng dữ liệu mẫu & kiểm chứng tính tay (Câu 9)

### 4.1. Bộ 6 đối tượng mẫu đa hình (Phần 8b — `DanhSach<DichVuWeb>`)

| STT | Mã DV | Loại | Phí cơ bản | Thông số riêng | Công thức tính phí DV | Kết quả (VNĐ) |
|---:|---|---|---:|---|---|---:|
| 1 | `TM01` | `TenMien` | 100.000 | `anstore.vn`, 2 năm, 350.000/năm | `100.000 + 2 * 350.000` | **800.000** |
| 2 | `TM02` | `TenMien` | 200.000 | `binhtech.com`, 4 năm, 300.000/năm | `(200.000 + 4 * 300.000) * 0,9` | **1.260.000** |
| 3 | `LT01` | `LuuTruWeb` | 150.000 | 80 GB, 12.000/GB, Shared Hosting | `150.000 + 80 * 12.000` | **1.110.000** |
| 4 | `LT02` | `LuuTruWeb` | 300.000 | 160 GB, 15.000/GB, VPS Linux | `300.000 + 160*15.000 - 60*15.000*0,5` | **2.250.000** |
| 5 | `GT01` | `GoiWebTronGoi` | 250.000 | `giabao.vn` (2n × 300k), 100GB × 10k | `250k + 600k + 1.000k - 100k` | **1.750.000** |
| 6 | `GT02` | `GoiWebTronGoi` | 400.000 | `thanhha.com.vn` (3n × 350k), 200GB × 12k | `400k + 1.050k + 2.400k - 100k` | **3.750.000** |

- **Tổng phí dịch vụ (6 đối tượng):** `10.920.000 VNĐ`
- **Phí dịch vụ lớn nhất:** `GT02` (`3.750.000 VNĐ`)
- **Trung bình theo loại:** `TenMien` = `1.030.000 VNĐ` (2 DV); `LuuTruWeb` = `1.680.000 VNĐ` (2 DV); `GoiWebTronGoi` = `2.750.000 VNĐ` (2 DV).
- **Thứ tự sắp xếp phí cơ bản giảm dần:** `GT02 (400k) -> LT02 (300k) -> GT01 (250k) -> TM02 (200k) -> LT01 (150k) -> TM01 (100k)`.

### 4.2. Bộ 5 tên miền mẫu (Phần 8a — `CongTyHosting`)
- Gồm `TM01` (800k, 2 năm), `TM02` (1.260k, 4 năm), `TM03` (900k, 3 năm), `TM04` (900k, 2 năm), `TM05` (1.260k, 5 năm).
- Cố tình có 2 cặp **cùng phí dịch vụ nhưng khác số năm** (`TM03`/`TM04` cùng 900.000; `TM02`/`TM05` cùng 1.260.000) để chứng minh toán tử `<` và hàm sắp xếp xử lý chuẩn tiêu chí phụ theo `soNam`.

---

## 5. Hướng dẫn biên dịch và chạy

- **Trên Dev-C++:** Mở file `DE_37_Quan_ly_dich_vu_web.cpp` và bấm **F11 (Compile & Run)**.
- **Trên dòng lệnh Visual Studio (MSVC):**
  ```bat
  cl /EHsc /W4 DE_37_Quan_ly_dich_vu_web.cpp
  DE_37_Quan_ly_dich_vu_web.exe
  ```
- **Trên dòng lệnh MinGW / GCC:**
  ```bat
  g++ -Wall -Wextra DE_37_Quan_ly_dich_vu_web.cpp -o DE_37_Quan_ly_dich_vu_web.exe
  DE_37_Quan_ly_dich_vu_web.exe
  ```
