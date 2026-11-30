#ifndef FUNCTIONS_H
#define FUNCTIONS_H

// --- HẰNG ---
#define MAX_MAHD        10
#define MAX_MAHANG      10
#define MAX_TENHANG     50
#define MAX_DVT         10
#define MAX_DATE        11
#define MAX_GROUPS      1000
#define LOG_FILE        "QuanLiBanHang.log"

// --- CẤU TRÚC DỮ LIỆU --- 
typedef struct {
    char MaHang[MAX_MAHANG];
    char TenHang[MAX_TENHANG];
    char DonViTinh[MAX_DVT];
    float DonGia;
    int SoLuong;
} MatHang;

typedef struct {
    char SoHD[MAX_MAHD];
    char NgayHD[MAX_DATE];
    float TongTienHang;
    float ChietKhau;
    float TongThanhToan;
    float TyLeChietKhau;
} HoaDon;

typedef struct {
    char SoHD[MAX_MAHD];
    char MaHang[MAX_MAHANG];
    int SoLuongMua;
    float DonGia;
    float ThanhTien;
} ChiTietHD;

// --- NGUYÊN MẪU HÀM ---

// HÀM TIỆN ÍCH
void ghiLog(const char *capDo, const char *fmt, ...);
void xoaBoDemNhapLieu();
int laChuoiToanKhoangTrang(const char *s);
char *docDong(char *buf, int size);
int docSo(const char *nhan, int min, int max);
void docChuoi(const char *nhan, char *buf, int size);
int hopLeNgay(const char *s);
int laMaHopLe(const char *ma);
int xacNhan(const char *thongBao);
int menuTongQuat(const char *title, const char *options[], int size);

// MẶT HÀNG
void themMatHang();
void capNhatMatHang();
void xoaMatHang();
void danhSachMatHang();
void timKiemMatHang();

// HÓA ĐƠN
void themHoaDon();
void capNhatHoaDon();
void xoaHoaDon();
void danhSachHoaDon();
void timKiemHoaDon();

// CHI TIẾT HÓA ĐƠN 
void themChiTietHD();
void capNhatChiTietHD();
void xoaChiTietHD();
void danhSachChiTietHD();

// TÍNH TOÁN THANH TOÁN, BÁO CÁO DOANH THU 
void tinhTienThanhToan(const char *soHD);
void hienThiHoaDon(const char *soHD);
void thongKeDoanhThu();

#endif