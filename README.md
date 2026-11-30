# MI3310-prog-tech-final

Chương trình quản lý bán hàng chạy trên console (C) — bài tập lớn cuối kỳ, 06/2025

Quản lý mặt hàng, hoá đơn và chi tiết hoá đơn; in hoá đơn; thống kê doanh thu. Dữ liệu lưu
trong ba file nhị phân, thao tác được ghi vào file log.

Học phần: MI3310 — Kĩ thuật lập trình (học kỳ 2024.2).

## Trong thư mục có gì

| Tệp | Là gì |
|---|---|
| `main.c` | menu chính và các menu con |
| `functions.h`, `functions.c` | cấu trúc `MatHang`, `HoaDon`, `ChiTietHD` và toàn bộ hàm xử lý |
| `MH.BIN`, `HD.BIN`, `CTDH.BIN` | dữ liệu mặt hàng, hoá đơn, chi tiết hoá đơn; chương trình đọc và ghi ở **thư mục đang đứng**, thiếu thì tự tạo |
| `DS_MatHang.txt`, `DS_HoaDon.txt`, `DS_CTHoaDon.txt`, `HoaDon_HD01.txt` | file văn bản do chương trình xuất ra |

Không đưa lên Git (xem `.gitignore`), chương trình tự tạo lại khi build và chạy:
`Quan_Li_Ban_Hang.exe` (bản build), `QuanLiBanHang.log` (log ghi nối tiếp mỗi lần chạy),
`tempMH.bin`, `tempHD.bin`, `tempCTDH.BIN` (file tạm khi xoá bản ghi).

## Chạy

Cần Windows (mã dùng `conio.h`) và `gcc`.

```powershell
gcc main.c functions.c -o Quan_Li_Ban_Hang.exe
.\Quan_Li_Ban_Hang.exe
```
