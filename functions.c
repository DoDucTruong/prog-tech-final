#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <conio.h>
#include <time.h>
#include "functions.h"


// HÀM TIỆN ÍCH
int menuTongQuat(const char *title, const char *options[], int size) {
    int sel = 0, key;
    do {
        system("cls");
        printf("=== %s ===\n", title);
        for (int i = 0; i < size; i++) {
            printf(" %s %s\n", i == sel ? "-->" : " ", options[i]);
        }
        key = getch();
        if (key == 224) {
            key = getch();
            if (key == 72) sel = (sel + size - 1) % size;
            else if (key == 80) sel = (sel + 1) % size; 
        } else if (key == 13) { 
            return sel;
        }
    } while (key != 27); 
    return -1; 
}
void ghiLog(const char *capDo, const char *fmt, ...) {
    FILE *f = fopen(LOG_FILE, "a");
    if (!f) {
        perror("MH.BIN"); 
        exit(EXIT_FAILURE); 
    }

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d [%s] ",
        tm->tm_year + 1900,
        tm->tm_mon + 1,
        tm->tm_mday,
        tm->tm_hour,
        tm->tm_min,
        tm->tm_sec,
        capDo);

    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);

    fprintf(f, "\n");
    fclose(f);
}
void xoaBoDemNhapLieu() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
int laChuoiToanKhoangTrang(const char *s) {
    for (int i = 0; s[i]; ++i)
        if (!isspace((unsigned char)s[i])) return 0;
    return 1;
}
char *docDong(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) return NULL;
    size_t len = strlen(buf);
    if (len > 0 && buf[len-1] == '\n') buf[len - 1] = '\0';
    return buf;
}
int docSo(const char *nhan, int min, int max) {
    char buf[32]; int v;
    do {
        printf("%s", nhan);
        docDong(buf, sizeof(buf));
    } while (sscanf(buf, "%d", &v) != 1 || v < min || v > max);
    return v;
}
void docChuoi(const char *nhan, char *buf, int size) {
    while (1) {
        printf("%s", nhan);
        docDong(buf, size);
        int len = strlen(buf);

        if (len == 0 || laChuoiToanKhoangTrang(buf)) {
            printf("[LOI] Khong duoc de trong hoac toan khoang trang, vui long nhap lai!\n");
            continue;
        }
        if (len >= size) {
            printf("[LOI] Chuoi qua dai, toi da %d ky tu. Vui long nhap lai!\n", size - 1);
            continue;
        }
        break;
    }
}
int hopLeNgay(const char *s) {
    int maxd = 31;
    int d, m, y;
    if (sscanf(s, "%d/%d/%d", &d, &m, &y) != 3) return 0;
    if (y < 1900) return 0;
    if (m < 1 || m > 12) return 0;
    if (m == 2) {
        maxd = 28;
        if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
            maxd = 29;
        }
    }
    else if (m==4||m==6||m==9||m==11) maxd = 30;
    return (d >= 1 && d <= maxd);
}
int laMaHopLe(const char *ma) {
    for (int i = 0; ma[i]; ++i)
        if (!isalnum(ma[i])) return 0;
    return 1;
}
int xacNhan(const char *thongBao) {
    char confirm;
    printf("%s [Y/N]? ", thongBao);
    confirm = toupper(getch());
    xoaBoDemNhapLieu();
    return (confirm == 'Y');
}

// MẶT HÀNG
void themMatHang() {
    MatHang mh, tmp;
    int daTonTai = 0, soLuongMoi;
    long pos = 0;

    printf ("=== THEM MAT HANG ===\n");

    FILE *f = fopen("MH.BIN", "rb+");
    if (!f) f = fopen("MH.BIN", "wb+");
    if (!f) {
        printf("[LOI] Khong mo duoc MH.BIN!\n"); 
        return;  
    }

    // Nhập mã hàng và kiểm tra hợp lệ
    do {
        docChuoi("Nhap ma hang (Toi da 9 ky tu, chi chu va so): ", mh.MaHang, MAX_MAHANG);
        if (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG) {
            printf("[LOI] Ma hang KHONG hop le!\n");
            printf(" - Chi duoc dung cac ky tu a-z, A-Z, 0-9, khong co khoang trang, toi da %d ky tu.\n", MAX_MAHANG-1);
            printf(" - Vi du: SP01, GACH99\n");
        }
    } while (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG);

    // Kiểm tra trùng mã hàng
    rewind(f);
    while (fread(&tmp, sizeof(tmp), 1, f)) {
        if (strcmp(tmp.MaHang, mh.MaHang) == 0) {
            daTonTai = 1;
            pos = ftell(f) - sizeof(tmp);
            break;
        }
    }

    if (daTonTai) {
        soLuongMoi = docSo("Ma hang da ton tai. Nhap so luong bo sung: ", 1, INT_MAX);
        fseek(f, pos, SEEK_SET);
        fread(&tmp, sizeof(tmp), 1, f);  

        tmp.SoLuong += soLuongMoi;
        fseek(f, pos, SEEK_SET);
        fwrite(&tmp, sizeof(tmp), 1, f);
        fclose(f);
        ghiLog("INFO", "Cap nhat SoLuong Mat Hang %s (+%d)", tmp.MaHang, soLuongMoi);
        printf("[CAP NHAT] Ma hang %s da ton tai. Da cap nhat so luong thanh %d.\n", tmp.MaHang, tmp.SoLuong);
        return;
    }

    do {
        docChuoi("Nhap Ten Hang (toi da 49 ky tu): ", mh.TenHang, MAX_TENHANG);
        if (strlen(mh.TenHang) == 0 || strlen(mh.TenHang) >= MAX_TENHANG) {
            printf("[LOI] Ten hang khong duoc de trong va toi da %d ky tu.\n", MAX_TENHANG-1);
            printf(" - Vi du: Gach ong, Xi mang Ha Tien\n");
        }
    } while (strlen(mh.TenHang) == 0 || strlen(mh.TenHang) >= MAX_TENHANG);

    docChuoi("Nhap Don Vi Tinh: ", mh.DonViTinh, MAX_DVT);
    mh.DonGia = docSo("Nhap Don Gia: ", 0, INT_MAX);
    mh.SoLuong = docSo("Nhap So Luong: ", 1, INT_MAX);

    fwrite(&mh, sizeof(mh), 1, f);
    fclose(f);
    ghiLog("INFO", "Da them Mat Hang %s", mh.MaHang);
    printf("[THANH CONG] Da them mat hang ma %s.\n", mh.MaHang);
}
void capNhatMatHang() {
    MatHang mh;
    int found = 0;
    char code[MAX_MAHANG];

    printf("=== CAP NHAT MAT HANG ===\n");

    FILE *f = fopen("MH.BIN", "rb+");
    if (!f) { 
        printf("[LOI] Khong mo duoc MH.BIN!\n"); 
        return; 
    }
    
    // Nhập mã hàng cần cập nhật và kiểm tra tính hợp lệ
    do {
        docChuoi("Nhap ma hang (Toi da 9 ky tu, chi chu va so, khong cach): ", mh.MaHang, MAX_MAHANG);
        if (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG) {
            printf("[LOI] Ma hang KHONG hop le!\n");
            printf(" - Chi duoc dung cac ky tu a-z, A-Z, 0-9, khong co khoang trang, toi da %d ky tu.\n", MAX_MAHANG-1);
            printf(" - Vi du: SP01, GACH99\n");
        }
    } while (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG);


    // Xác nhận cập nhật
    if (!xacNhan("Ban co chac chan muon cap nhat")) {
        printf("Huy cap nhat mat hang.\n");
        fclose(f);
        return;
    }

    // Kiểm tra mã hàng có tồn tại không
    rewind(f);
    while (fread(&mh, sizeof(mh), 1, f)) {
        if (strcmp(mh.MaHang, code) == 0) { 
            found = 1; 
            break; 
        }
    }
    if (!found) {
        printf("[LOI] Khong tim thay Ma hang %s!\n", code);
        fclose(f); 
        return;
    }

    // Nhập thông tin mới
    do {
        docChuoi("Nhap Ten Hang (toi da 49 ky tu): ", mh.TenHang, MAX_TENHANG);
        if (strlen(mh.TenHang) == 0 || strlen(mh.TenHang) >= MAX_TENHANG) {
            printf("[LOI] Ten hang khong duoc de trong va toi da %d ky tu.\n", MAX_TENHANG-1);
            printf(" - Vi du: Gach ong, Xi mang Ha Tien\n");
        }
    } while (strlen(mh.TenHang) == 0 || strlen(mh.TenHang) >= MAX_TENHANG);

    docChuoi("Nhap Don Vi Tinh moi: ", mh.DonViTinh, MAX_DVT);
    mh.DonGia = docSo("Nhap Don Gia moi: ", 0, INT_MAX);
    mh.SoLuong = docSo("Nhap So Luong moi: ", 0, INT_MAX);

    fseek(f, -(long)sizeof(mh), SEEK_CUR);
    fwrite(&mh, sizeof(mh), 1, f);
    fclose(f);
    ghiLog("INFO", "Cap nhat Mat hang %s", code);
    printf("[THANH CONG] Cap nhat mat hang ma %s.\n", code);
}
void xoaMatHang() {
    MatHang mh;
    ChiTietHD ct;
    int used = 0, found = 0;
    char code[MAX_MAHANG];

    printf("=== XOA MAT HANG ===\n");

    FILE *f = fopen("MH.BIN", "rb");
    if (!f) { 
        printf("[LOI] Khong mo duoc MH.BIN!\n"); 
        return; 
    }
    
    // Nhập mã hàng cần xóa và kiểm tra tính hợp lệ
    do {
        docChuoi("Nhap ma hang (Toi da 9 ky tu, chi chu & so, khong cach): ", code, MAX_MAHANG);
        if (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG) {
            printf("[LOI] Ma hang KHONG hop le!\n");
            printf(" - Chi duoc dung cac ky tu a-z, A-Z, 0-9, khong co khoang trang, toi da %d ky tu.\n", MAX_MAHANG-1);
            printf(" - Vi du: SP01, GACH99\n");
        }
    } while (!laMaHopLe(mh.MaHang) || strlen(mh.MaHang) >= MAX_MAHANG);


    // Xác nhận xóa
    if (!xacNhan("Ban co chac chan muon xoa")) {
        printf("Huy thao tac!\n");
        return;
    }

    // Kiểm tra toàn vẹn dữ liệu trước khi xóa mặt hàng
    FILE *fct = fopen("CTDH.BIN", "rb");
    if (fct) {
        while (fread(&ct, sizeof(ct), 1, fct)) {
            if (strcmp(ct.MaHang, code) == 0) {
                used = 1; break;
            }
        }
        fclose(fct);
        if (used) {
            printf("[THONG BAO] Khong the xoa ma hang %s vi da ton tai trong chi tiet hoa don!\n", code);
            return;
        }
    }

    // Tìm và xóa mặt hàng
    FILE *tmpf = fopen("tempMH.bin", "wb");
    while (fread(&mh, sizeof(mh), 1, f)) {
        if (strcmp(mh.MaHang, code) == 0) found = 1;
        else fwrite(&mh, sizeof(mh), 1, tmpf);
    }
    fclose(f); 
    fclose(tmpf);

    if (!found) {
        printf("Khong tim thay Ma hang %s!\n", code);
        remove("tempMH.bin");
        return;
    }

    remove("MH.BIN");
    rename("tempMH.bin", "MH.BIN");
    ghiLog("INFO", "Xoa Mat hang %s", code);
    printf("[THANH CONG] Xoa ma hang %s.\n", code);
}
void danhSachMatHang() {
    MatHang mh;
    int dem = 0;

    printf("=== DANH SACH MAT HANG ===\n");

    FILE *f = fopen("MH.BIN", "rb");
    if (!f) {
        printf("[LOI] Khong mo duoc file mat hang!\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %10s %8s\n", "MaHang", "TenHang", "DonViTinh", "DonGia", "SoLuong");
    printf("--------------------------------------------------------------\n");

    // Ghi file TXT
    FILE *ftxt = fopen("DS_MatHang.txt", "w");
    if (ftxt) {
        fprintf(ftxt, "%-10s %-20s %-10s %10s %8s\n", "MaHang", "TenHang", "DonViTinh", "DonGia", "SoLuong");
        fprintf(ftxt, "--------------------------------------------------------------\n");
    }
    while (fread(&mh, sizeof(mh), 1, f)) {
        printf("%-10s %-20s %-10s %10.2f %8d\n",
               mh.MaHang, mh.TenHang, mh.DonViTinh, mh.DonGia, mh.SoLuong);
        if (ftxt)
            fprintf(ftxt, "%-10s %-20s %-10s %10.2f %8d\n",
                    mh.MaHang, mh.TenHang, mh.DonViTinh, mh.DonGia, mh.SoLuong);
        ++dem;
    }
    fclose(f);
    if (ftxt) {
        fclose(ftxt);
        printf("\n[THANH CONG] Da xuat danh sach mat hang ra DS_MatHang.txt\n");
    }
    if (!dem)
        printf("[THONG BAO] Khong co mat hang nao trong kho.\n");
}
void timKiemMatHang() {
    int ch, found = 0;
    char maTim[MAX_MAHANG];
    char tenTim[MAX_TENHANG];
    MatHang mh;

    const char *options[] = {
        "Tim theo ma mat hang",
        "Tim theo ten mat hang",
        "Quay lai"
    };
    
    ch = menuTongQuat("TIM KIEM MAT HANG" ,options, sizeof(options)/sizeof(options[0]));
    if (ch == sizeof(options)/sizeof(options[0])-1) return;
    
    if (ch == 0) {
        system("cls");    
        do {
            docChuoi("Nhap ma mat hang can tim: ", maTim, MAX_MAHANG);
            if (!laMaHopLe(maTim))
                printf("[LOI] Ma mat hang chi duoc chua chu va so!\n");
        } while (!laMaHopLe(maTim));
        
        FILE *f = fopen("MH.BIN", "rb");
        if (!f) { 
            printf("[LOI] Chua co du lieu mat hang!\n"); 
            getch(); 
            return; 
        }
        
        while (fread(&mh, sizeof(mh), 1, f)) {
            if (strcmp(mh.MaHang, maTim) == 0) {
                printf("Da tim thay:\nMa: %s | Ten: %s | DVT: %s | Gia: %.2f | SL: %d\n",
                       mh.MaHang, mh.TenHang, mh.DonViTinh, mh.DonGia, mh.SoLuong);
                found = 1; break;
            }
        }

        fclose(f);
        if (!found) printf("[LOI] Khong tim thay ma hang %s.\n", maTim);
        getch();

    } else if (ch == 1) {
        system("cls");
        docChuoi("Nhap ten (hoac tu khoa) can tim: ", tenTim, MAX_TENHANG);
        FILE *f = fopen("MH.BIN", "rb");
        if (!f) { 
            printf("[LOI] Chua co du lieu mat hang!\n"); 
            getch(); 
            return; 
        }
        
        while (fread(&mh, sizeof(mh), 1, f)) {
            if (strstr(mh.TenHang, tenTim)) {
                if (!found)
                    printf("%-10s %-20s %-10s %10s %8s\n", "MaHang", "TenHang", "DonViTinh", "DonGia", "SoLuong");
                printf("%-10s %-20s %-10s %10.2f %8d\n",
                       mh.MaHang, mh.TenHang, mh.DonViTinh, mh.DonGia, mh.SoLuong);
                found = 1;
            }
        }
        fclose(f);
        if (!found) printf("Khong tim thay mat hang co ten chua: %s\n", tenTim);
        getch();
    } 
}

// HÓA ĐƠN 
void themHoaDon() {
    int tyle;
    HoaDon hd, tmp;

    printf("=== THEM HOA DON ===\n");

    FILE *f = fopen("HD.BIN", "rb+");
    if (!f) f = fopen("HD.BIN", "wb+");
    if (!f) {
        printf("[LOI] Khong mo duoc HD.BIN!\n"); 
        return; 
    }

    // Nhập Số Hóa Đơn và kiểm tra tính hợp lệ
    do {
        docChuoi("Nhap So Hoa Don: ", hd.SoHD, MAX_MAHD);
        if (!laMaHopLe(hd.SoHD))
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
    } while (!laMaHopLe(hd.SoHD));
    
    // Kiểm tra trùng Số Hóa Đơn
    rewind(f);
    while (fread(&tmp, sizeof(tmp), 1, f)) {
        if (strcmp(tmp.SoHD, hd.SoHD) == 0) {
            printf("[LOI] So hoa don da ton tai!");
            fclose(f);
            return;
        }
    }

    // Nhập Ngày Hóa Đơn
    do {
        docChuoi("Nhap Ngay Hoa Don (dd/mm/yyyy): ", hd.NgayHD, MAX_DATE);
        if (!hopLeNgay(hd.NgayHD)) {
            printf("[LOI] Ngay khong hop le!\n");
            printf(" - Dinh dang dung: dd/mm/yyyy (Vi du: 09/06/2025)\n");
            printf(" - Kiem tra nam nhuan, ngay/thang hop le.\n");
        }
        xoaBoDemNhapLieu();
    } while (!hopLeNgay(hd.NgayHD));


    // Nhập Tỷ Lệ Chiết Khấu
    do {
        tyle = docSo("Nhap ty le chiet khau (0-100%%): ", 0, 100);
        if (tyle < 0 || tyle > 100)
            printf("[LOI] Ty le phai tu 0 den 100.\n");
    } while (tyle < 0 || tyle > 100);
    hd.TyLeChietKhau = tyle / 100.0f;

    // Khởi tạo giá trị
    hd.TongTienHang = 0.0f;
    hd.ChietKhau = 0.0f;
    hd.TongThanhToan = 0.0f;

    fwrite(&hd, sizeof(hd), 1, f);
    fclose(f);
    ghiLog("INFO", "Them Hoa Don %s", hd.SoHD);
    printf("[THANH CONG] Da them hoa don %s.", hd.SoHD);
}
void capNhatHoaDon() {
    HoaDon hd;
    int found = 0, tyle;
    char code[MAX_MAHD];
    
    printf("=== CAP NHAT HOA DON ===\n");

    FILE *f = fopen("HD.BIN", "rb+");
    if (!f) { 
        printf("[LOI] Khong mo duoc HD.BIN!\n"); 
        return; 
    }

    // Nhập Số Hóa Đơn cần cập nhật và kiểm tra tính hợp lệ
    do {
        docChuoi("Nhap So Hoa Don can cap nhat: ", code, MAX_MAHD);
        if (!laMaHopLe(code))
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
    } while (!laMaHopLe(code));

    // Xác nhận cập nhật
    if (!xacNhan("Ban co chac chan muon cap nhat hoa don")) {
        printf("Huy cap nhat hoa don.\n");
        fclose(f);
        return;
    }

    // Tìm Số Hóa Đơn trong file
    rewind(f);
    while (fread(&hd, sizeof(hd), 1, f)) {
        if (strcmp(hd.SoHD, code) == 0) { 
            found = 1; 
            break; 
        }
    }
    if (!found) {
        printf("[LOI] Khong tim thay hoa don %s!\n", code);
        fclose(f); 
        return;
    }

    // Nhập thông tin mới
    do {
        docChuoi("Nhap Ngay Hoa Don moi (dd/mm/yyyy): ", hd.NgayHD, MAX_DATE);
        if (!hopLeNgay(hd.NgayHD))
            printf("[LOI] Ngay khong hop le, vui long nhap lai!\n");
        xoaBoDemNhapLieu();
    } while (!hopLeNgay(hd.NgayHD));

    do {
        tyle = docSo("Nhap ty le chiet khau moi (0-100%%): ", 0, 100);
        if (tyle < 0 || tyle > 100)
            printf("[LỖI] Ty le phai tu 0 den 100.\n");
    } while (tyle < 0 || tyle > 100);
    hd.TyLeChietKhau = tyle / 100.0f;

    fseek(f, -(long)sizeof(hd), SEEK_CUR);
    fwrite(&hd, sizeof(hd), 1, f);
    fclose(f);
    ghiLog("INFO", "Cap nhat Hoa don %s", code);
    printf("[THANH CONG] Cap nhat hoa don %s.\n", code);
}
void xoaHoaDon() {
    HoaDon hd;
    int found = 0;
    char code[MAX_MAHD];

    printf("=== XOA HOA DON ===\n");

    FILE *f = fopen("HD.BIN", "rb");
    if (!f) { 
        printf("[LOI] Khong mo duoc HD.BIN!\n"); 
        return; 
    }
    
    // Nhập Số Hóa Đơn cần xóa và kiểm tra tính hợp lệ
    do {
        docChuoi("Nhap So Hoa Don can xoa: ", code, MAX_MAHD);
        if (!laMaHopLe(code))
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
    } while (!laMaHopLe(code));
    
    // Xác nhận xóa
    if (!xacNhan("Ban co chac chan muon xoa hoa don")) {
        printf("Huy thao tac xoa hoa don.\n");
        fclose(f);
        return;
    }

    // Tìm Số Hóa Đơn trong file
    FILE *tmpf = fopen("tempHD.bin", "wb");
    while (fread(&hd, sizeof(hd), 1, f)) {
        if (strcmp(hd.SoHD, code) == 0) found = 1;
        else fwrite(&hd, sizeof(hd), 1, tmpf);
    }
    fclose(f); fclose(tmpf);
    if (!found) {
        printf("[LOI] Khong tim thay hoa don %s!\n", code);
        remove("tempHD.bin");
        return;
    }
    remove("HD.BIN");
    rename("tempHD.bin", "HD.BIN");
    ghiLog("INFO", "Xoa Hoa don %s", code);
    printf("[THANH CONG] Xoa hoa don %s.\n", code);

    // Xóa toàn bộ chi tiết liên quan đến hóa đơn
    FILE *fct_old = fopen("CTDH.BIN", "rb");
    FILE *fct_new = fopen("tempCTDH.BIN", "wb");
    if (fct_old && fct_new) {
        ChiTietHD ct;
        while (fread(&ct, sizeof(ct), 1, fct_old)) {
            if (strcmp(ct.SoHD, code) != 0) {
                fwrite(&ct, sizeof(ct), 1, fct_new);
            }
        }
        fclose(fct_old); fclose(fct_new);
        remove("CTDH.BIN");
        rename("tempCTDH.BIN", "CTDH.BIN");
        printf("[THANH CONG] Da xoa tat ca chi tiet hoa don lien quan den hoa don %s.\n", code);
    }

}
void danhSachHoaDon() {
    FILE *f = fopen("HD.BIN", "rb");
    if (!f) {
        printf("[LOI] Khong mo duoc file hoa don!\n");
        return;
    }
    printf("\n%-10s %-12s %12s %10s %12s %8s\n",
           "SoHD", "NgayHD", "TongHang", "ChietKhau", "TongTT", "CK(%)");
    printf("--------------------------------------------------------------------------\n");

    FILE *ftxt = fopen("DS_HoaDon.txt", "w");
    if (ftxt) {
        fprintf(ftxt, "%-10s %-12s %12s %10s %12s %8s\n",
                "SoHD", "NgayHD", "TongHang", "ChietKhau", "TongTT", "CK(%)");
        fprintf(ftxt, "--------------------------------------------------------------------------\n");
    }

    HoaDon hd;
    int dem = 0;
    while (fread(&hd, sizeof(hd), 1, f)) {
        printf("%-10s %-12s %12.2f %10.2f %12.2f %7.2f\n",
               hd.SoHD, hd.NgayHD, hd.TongTienHang, hd.ChietKhau, hd.TongThanhToan, hd.TyLeChietKhau * 100);
        if (ftxt)
            fprintf(ftxt, "%-10s %-12s %12.2f %10.2f %12.2f %7.2f\n",
                    hd.SoHD, hd.NgayHD, hd.TongTienHang, hd.ChietKhau, hd.TongThanhToan, hd.TyLeChietKhau * 100);
        ++dem;
    }
    fclose(f);
    if (ftxt) {
        fclose(ftxt);
        printf("\n[THANH CONG] Da xuat danh sach hoa don ra DS_HoaDon.txt\n");
    }
    if (!dem)
        printf("[THONG BAO] Khong co hoa don nao trong kho.\n");
}
void timKiemHoaDon() {
    HoaDon hd;
    int found = 0, ch;
    char soTim[MAX_MAHD];
    char ngayTim[MAX_DATE];

    const char *options[] = {
        "Tim theo so hoa don",
        "Tim theo ngay hoa don (dd/mm/yyyy)",
        "Quay lai"
    };
    
    ch = menuTongQuat("TIM KIEM HOA DON", options, sizeof(options)/sizeof(options[0]));
    if (ch == sizeof(options)/sizeof(options[0])-1) return;

    if (ch == 0) {
        system("cls");
        // Nhập Số Hóa Đơn cần tìm và kiểm tra tính hợp lệ
        do {
            docChuoi("Nhap so hoa don can tim: ", soTim, MAX_MAHD);
            if (!laMaHopLe(soTim))
                printf("[LOI] So hoa don chi duoc chua chu va so!\n");
        } while (!laMaHopLe(soTim));

        FILE *f = fopen("HD.BIN", "rb");
        if (!f) { 
            printf("[LOI] Chua co du lieu hoa don!\n");
            getch();
            return; 
        }

        // Tìm Số Hóa Đơn trong file
        while (fread(&hd, sizeof(hd), 1, f)) {
            if (strcmp(hd.SoHD, soTim) == 0) {
                printf("Da tim thay:\nSo HD: %s | Ngay: %s | Tong: %.2f | Chiet Khau: %.2f | Thanh Toan: %.2f\n",
                   hd.SoHD, hd.NgayHD, hd.TongTienHang, hd.ChietKhau, hd.TongThanhToan);
                found = 1;
                break;
            }
        }
        fclose(f);
        if (!found) printf("[LOI] Khong tim thay hoa don so %s.\n", soTim);
        getch();
    } else if (ch == 1) {
        do {
            docChuoi("Nhap ngay hoa don (dd/mm/yyyy): ", ngayTim, MAX_DATE);
            if (!hopLeNgay(ngayTim))
                printf("[LOI] Ngay khong hop le, vui long nhap lai!\n");
            xoaBoDemNhapLieu();
        } while (!hopLeNgay(ngayTim));

        FILE *f = fopen("HD.BIN", "rb");
        if (!f) { 
            printf("[LOI] Chua co du lieu hoa don!\n"); 
            getch(); 
            return; 
        }

        while (fread(&hd, sizeof(hd), 1, f)) {
            if (strcmp(hd.NgayHD, ngayTim) == 0) {
                if (!found) printf("%-10s %-12s %12s %10s %12s\n", "SoHD", "NgayHD", "TongHang", "ChietKhau", "TongTT");
                printf("%-10s %-12s %12.2f %10.2f %12.2f\n",
                       hd.SoHD, hd.NgayHD, hd.TongTienHang, hd.ChietKhau, hd.TongThanhToan);
                found = 1;
            }
        }
        fclose(f);
        if (!found) printf("[LOI] Khong tim thay hoa don ngay %s.\n", ngayTim);
        getch();
    }
}

// CHI TIẾT HÓA ĐƠN
void themChiTietHD() {
    int foundHD = 0, foundMH = 0;
    ChiTietHD ct;
    MatHang mh;
    HoaDon hd;

    printf("=== THEM CHI TIET HOA DON ===\n");

    FILE *fct = fopen("CTDH.BIN", "rb+");
    if (!fct) fct = fopen("CTDH.BIN", "wb+");
    if (!fct) { 
        printf("[LOI] Khong mo duoc CTHD.BIN!\n"); 
        return; 
    }

    // Nhập Số Hóa Đơn và kiểm tra tồn tại trong HD.BIN
    do {
        docChuoi("Nhap so Hoa Don: ", ct.SoHD, MAX_MAHD);
        if (!laMaHopLe(ct.SoHD))
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
    } while (!laMaHopLe(ct.SoHD));
    
    FILE *fhd = fopen("HD.BIN", "rb");
    if (!fhd) { 
        printf("[LOI] Chua co hoa don nao!"); 
        fclose(fct); 
        return; 
    }
    
    // Tìm Số Hóa Đơn trong HD.BIN
    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (strcmp(hd.SoHD, ct.SoHD) == 0) { 
            foundHD = 1; 
            break; 
        }
    }
    fclose(fhd);
    if (!foundHD) { 
        printf("[LOI] Hoa don %s khong ton tai!", ct.SoHD); 
        fclose(fct); 
        return; 
    }

    // Nhập Mã Hàng và kiểm tra tồn tại trong MH.BIN
    do {
        docChuoi("Nhap ma Hang: ", ct.MaHang, MAX_MAHANG);
        if (!laMaHopLe(ct.MaHang))
            printf("[LOI] Ma hang chi duoc chua chu va so!\n");
    } while (!laMaHopLe(ct.MaHang));

    FILE *fmh = fopen("MH.BIN", "rb");
    if (!fmh) { 
        printf("[LOI] Chua co mat hang nao!"); 
        fclose(fct); 
        return; 
    }
    
    while (fread(&mh, sizeof(mh), 1, fmh)) {
        if (strcmp(mh.MaHang, ct.MaHang) == 0) { foundMH = 1; break; }
    }
    fclose(fmh);
    if (!foundMH) { 
        printf("[LOI] Ma hang %s khong ton tai!", ct.MaHang); 
        fclose(fct); 
        return; 
    }

    // Kiểm tra trùng trong CTDH.BIN
    rewind(fct);
    ChiTietHD tmp;
    while (fread(&tmp, sizeof(tmp), 1, fct)) {
        if (strcmp(tmp.SoHD, ct.SoHD) == 0 && strcmp(tmp.MaHang, ct.MaHang) == 0) {
            printf("[LOI] Chi tiet don hang da ton tai!");
            fclose(fct);
            return;
        }
    }

    // Nhập số lượng mua
    do {
        printf("Ton kho hien tai: %d\n", mh.SoLuong);
        ct.SoLuongMua = docSo("Nhap So Luong Mua: ", 1, mh.SoLuong);
        if (ct.SoLuongMua > mh.SoLuong) {
            printf("[LOI] So luong mua khong duoc vuot qua ton kho! Vui long nhap lai.\n");
        }
    } while (ct.SoLuongMua > mh.SoLuong);

    ct.DonGia = mh.DonGia;
    ct.ThanhTien = ct.DonGia * ct.SoLuongMua;

    fwrite(&ct, sizeof(ct), 1, fct);
    fclose(fct);

    // Cập nhật MH.BIN: trừ tồn kho
    fmh = fopen("MH.BIN", "rb+");
    while (fread(&mh, sizeof(mh), 1, fmh)) {
        if (strcmp(mh.MaHang, ct.MaHang) == 0) {
            mh.SoLuong -= ct.SoLuongMua;
            fseek(fmh, -(long)sizeof(mh), SEEK_CUR);
            fwrite(&mh, sizeof(mh), 1, fmh);
            break;
        }
    }
    fclose(fmh);

    // Cập nhật HD.BIN: cộng doanh thu
    fhd = fopen("HD.BIN", "rb+");
    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (strcmp(hd.SoHD, ct.SoHD) == 0) {
            hd.TongTienHang += ct.ThanhTien;
            hd.ChietKhau = hd.TongTienHang * hd.TyLeChietKhau;
            hd.TongThanhToan = hd.TongTienHang - hd.ChietKhau;
            fseek(fhd, -(long)sizeof(hd), SEEK_CUR);
            fwrite(&hd, sizeof(hd), 1, fhd);
            break;
        }
    }
    fclose(fhd);

    ghiLog("INFO", "Them Chi Tiet Hoa Don SoDH:%s - MaHang:%s", ct.SoHD, ct.MaHang);
    printf("[THANH CONG] Da them chi tiet hoa don %s - %s.", ct.SoHD, ct.MaHang);
}
void capNhatChiTietHD() {
    ChiTietHD ct;
    MatHang mh;
    HoaDon hd;
    int found = 0;
    int oldSL = ct.SoLuongMua;
    float oldThanhTien = ct.ThanhTien;
    char confirm;
    char soHD[MAX_MAHD];
    char maHang[MAX_MAHANG];

    printf("=== CAP NHAT CHI TIET HOA DON ===\n");

    do {
        docChuoi("Nhap So Hoa Don: ", soHD, MAX_MAHD);
        if (!laMaHopLe(soHD)) {
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
        }
    } while (!laMaHopLe(soHD));

    do {
        docChuoi("Nhap Ma Hang: ", maHang, MAX_MAHANG);
        if (!laMaHopLe(maHang)) {
            printf("[LOI] Ma hang chi duoc chua chu va so!\n");
        }
    } while (!laMaHopLe(maHang));

    FILE *fct = fopen("CTDH.BIN", "rb+");
    if (!fct) { 
        printf("[LOI] Khong co chi tiet hoa don!\n"); 
        return; 
    }
    
    // Xác nhận cập nhật
    if (!xacNhan("Ban co chac chan muon cap nhat chi tiet hoa don")) {
        printf("Huy cap nhat chi tiet hoa don.\n");
        fclose(fct);
        return;
    }
    
    while (fread(&ct, sizeof(ct), 1, fct)) {
        if (strcmp(ct.SoHD, soHD) == 0 && strcmp(ct.MaHang, maHang) == 0) { found = 1; break; }
    }
    if (!found) {
        printf("[LOI] Khong tim thay chi tiet %s - %s!\n", soHD, maHang);
        fclose(fct); return;
    }

    // Lấy tồn kho hiện tại
    FILE *fmh = fopen("MH.BIN", "rb");
    while (fread(&mh, sizeof(mh), 1, fmh)) {
        if (strcmp(mh.MaHang, maHang) == 0) break;
    }
    fclose(fmh);

    ct.SoLuongMua = docSo("Nhap So Luong Mua moi: ", 1, mh.SoLuong + oldSL);
    ct.ThanhTien = ct.SoLuongMua * ct.DonGia;
    fseek(fct, -(long)sizeof(ct), SEEK_CUR);
    fwrite(&ct, sizeof(ct), 1, fct);
    fclose(fct);

    // Cập nhật kho
    fmh = fopen("MH.BIN", "rb+");
    while (fread(&mh, sizeof(mh), 1, fmh)) {
        if (strcmp(mh.MaHang, maHang) == 0) {
            mh.SoLuong += oldSL - ct.SoLuongMua;
            fseek(fmh, -(long)sizeof(mh), SEEK_CUR);
            fwrite(&mh, sizeof(mh), 1, fmh);
            break;
        }
    }
    fclose(fmh);

    // Cập nhật hóa đơn
    FILE *fhd = fopen("HD.BIN", "rb+");
    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (strcmp(hd.SoHD, soHD) == 0) {
            hd.TongTienHang += ct.ThanhTien - oldThanhTien;
            hd.ChietKhau = hd.TongTienHang * hd.TyLeChietKhau;
            hd.TongThanhToan = hd.TongTienHang - hd.ChietKhau;
            fseek(fhd, -(long)sizeof(hd), SEEK_CUR);
            fwrite(&hd, sizeof(hd), 1, fhd);
            break;
        }
    }
    fclose(fhd);

    ghiLog("INFO", "Cap nhat Chi tiet HD %s - %s", soHD, maHang);
    printf("[THANH CONG] Cap nhat chi tiet %s - %s.\n", soHD, maHang);
}
void xoaChiTietHD() {
    char confirm, soHD[MAX_MAHD], maHang[MAX_MAHANG];
    ChiTietHD ct;
    int found = 0;

    printf("=== XOA CHI TIET HOA DON ===\n");

    // Nhập Số Hóa Đơn và Mã Hàng cần xóa
    do {
        docChuoi("Nhap So Hoa Don: ", soHD, MAX_MAHD);
        if (!laMaHopLe(soHD)) {
            printf("[LOI] So hoa don chi duoc chua chu va so!\n");
        }
    } while (!laMaHopLe(soHD));

    do {
        docChuoi("Nhap Ma Hang: ", maHang, MAX_MAHANG);
        if (!laMaHopLe(maHang)) {
            printf("[LOI] Ma hang chi duoc chua chu va so!\n");
        }
    } while (!laMaHopLe(maHang));

    if (!xacNhan("Ban co chac chan muon xoa chi tiet hoa don")) {
        printf("Huy thao tac xoa chi tiet hoa don.\n");
        return;
    }

    FILE *fct = fopen("CTDH.BIN", "rb");
    if (!fct) { 
        printf("[LOI] Khong co chi tiet hoa don!\n"); 
        return; 
    }

    while (fread(&ct, sizeof(ct), 1, fct)) {
        if (strcmp(ct.SoHD, soHD) == 0 && strcmp(ct.MaHang, maHang) == 0) { found = 1; break; }
    }
    fclose(fct);
    if (!found) {
        printf("[LOI] Khong tim thay chi tiet %s - %s!\n", soHD, maHang);
        return;
    }
    int oldSL = ct.SoLuongMua;
    float oldThanhTien = ct.ThanhTien;

    FILE *oldf = fopen("CTDH.BIN", "rb");
    FILE *tmpf = fopen("tempCT.bin", "wb");
    while (fread(&ct, sizeof(ct), 1, oldf)) {
        if (!(strcmp(ct.SoHD, soHD) == 0 && strcmp(ct.MaHang, maHang) == 0)) {
            fwrite(&ct, sizeof(ct), 1, tmpf);
        }
    }
    fclose(oldf); fclose(tmpf);
    remove("CTDH.BIN");
    rename("tempCT.bin", "CTDH.BIN");

    // Trả lại tồn kho
    MatHang mh2;
    FILE *fmh2 = fopen("MH.BIN", "rb+");
    while (fread(&mh2, sizeof(mh2), 1, fmh2)) {
        if (strcmp(mh2.MaHang, maHang) == 0) {
            mh2.SoLuong += oldSL;
            fseek(fmh2, -(long)sizeof(mh2), SEEK_CUR);
            fwrite(&mh2, sizeof(mh2), 1, fmh2);
            break;
        }
    }
    fclose(fmh2);

    // Cập nhật hóa đơn
    HoaDon hd2;
    FILE *fhd2 = fopen("HD.BIN", "rb+");
    while (fread(&hd2, sizeof(hd2), 1, fhd2)) {
        if (strcmp(hd2.SoHD, soHD) == 0) {
            hd2.TongTienHang -= oldThanhTien;
            hd2.ChietKhau = hd2.TongTienHang * hd2.TyLeChietKhau;
            hd2.TongThanhToan = hd2.TongTienHang - hd2.ChietKhau;
            fseek(fhd2, -(long)sizeof(hd2), SEEK_CUR);
            fwrite(&hd2, sizeof(hd2), 1, fhd2);
            break;
        }
    }
    fclose(fhd2);

    ghiLog("INFO", "Xoa Chi tiet HD %s - %s", soHD, maHang);
    printf("[THANH CONG] Xoa chi tiet %s - %s.\n", soHD, maHang);
}
void danhSachChiTietHD() {
    ChiTietHD ct;
    int dem = 0;

    FILE *f = fopen("CTDH.BIN", "rb");
    if (!f) {
        printf("[LOI] Khong mo duoc file chi tiet hoa don!\n");
        return;
    }
    printf("\n%-10s %-10s %10s %10s %12s\n",
           "SoHD", "MaHang", "SoLuong", "DonGia", "ThanhTien");
    printf("-------------------------------------------------------------\n");

    FILE *ftxt = fopen("DS_CTHoaDon.txt", "w");
    if (ftxt) {
        fprintf(ftxt, "%-10s %-10s %10s %10s %12s\n",
                "SoHD", "MaHang", "SoLuong", "DonGia", "ThanhTien");
        fprintf(ftxt, "-------------------------------------------------------------\n");
    }

    while (fread(&ct, sizeof(ct), 1, f)) {
        printf("%-10s %-10s %10d %10.2f %12.2f\n",
               ct.SoHD, ct.MaHang, ct.SoLuongMua, ct.DonGia, ct.ThanhTien);
        if (ftxt)
            fprintf(ftxt, "%-10s %-10s %10d %10.2f %12.2f\n",
                    ct.SoHD, ct.MaHang, ct.SoLuongMua, ct.DonGia, ct.ThanhTien);
        ++dem;
    }
    fclose(f);
    if (ftxt) {
        fclose(ftxt);
        printf("\n[THANH CONG] Da xuat danh sach chi tiet hoa don ra DS_CTHoaDon.txt\n");
    }
    if (!dem)
        printf("[THONG BAO] Khong co chi tiet hoa don nao trong kho.\n");
}

// TÍNH TIỀN HÓA ĐƠN, HIỂN THỊ HÓA ĐƠN VÀ BÁO CÁO DOANH THU
void tinhTienThanhToan(const char *soHD) {
    ChiTietHD ct;
    HoaDon hd;
    float tongTien = 0.0f;

    FILE *fct = fopen("CTDH.BIN", "rb");
    if (!fct) {
        printf("[LOI] Khong mo duoc CTHD.BIN!\n");
        return;
    }
    
    while (fread(&ct, sizeof(ct), 1, fct)) {
        if (strcmp(ct.SoHD, soHD) == 0) tongTien += ct.ThanhTien;
    }
    fclose(fct);

    FILE *fhd = fopen("HD.BIN", "rb+");
    if (!fhd) {
        printf("[LOI] Khong mo duoc HD.BIN!\n");
        return;
    }
    
    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (strcmp(hd.SoHD, soHD) == 0) {
            hd.TongTienHang = tongTien;
            hd.ChietKhau = hd.TongTienHang * hd.TyLeChietKhau;
            hd.TongThanhToan = hd.TongTienHang - hd.ChietKhau;
            fseek(fhd, -(long)sizeof(hd), SEEK_CUR);
            fwrite(&hd, sizeof(hd), 1, fhd);
            break;
        }
    }
    fclose(fhd);
    ghiLog("INFO", "Tinh tien thanh toan %s", soHD);
}
void hienThiHoaDon(const char *soHD) {
    HoaDon hd;
    ChiTietHD ct;
    MatHang mh;
    char tenFile[100];
    int found = 0;

    printf("=== HIEN THI HOA DON ===\n");

    FILE *fhd = fopen("HD.BIN", "rb");
    if (!fhd) { 
        printf("[LOI] Chua co hoa don nao!\n"); 
        return; 
    }

    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (strcmp(hd.SoHD, soHD) == 0) {
            found = 1;
            break;
        }
    }
    fclose(fhd);

    if (!found) {
        printf("[LOI] Khong tim thay hoa don %s!\n", soHD);
        return;
    }

    // In thông tin ra màn hình
    printf("===== HOA DON BAN HANG =====\n");
    printf("So HD: %s\nNgay: %s\n", hd.SoHD, hd.NgayHD);
    printf("%-10s %-20s %5s %15s %15s\n", "MaHang", "TenHang", "SL", "DonGia", "ThanhTien");

    FILE *fct = fopen("CTDH.BIN", "rb");
    if (fct) {
        while (fread(&ct, sizeof(ct), 1, fct)) {
            if (strcmp(ct.SoHD, soHD) == 0) {
                FILE *fmh = fopen("MH.BIN", "rb");
                if (fmh) {
                    while (fread(&mh, sizeof(mh), 1, fmh)) {
                        if (strcmp(mh.MaHang, ct.MaHang) == 0) break;
                    }
                    fclose(fmh);
                } else {
                    strcpy(mh.TenHang, "[THONG BAO] Khong tim thay");
                }
                printf("%-10s %-20s %5d %15.2f %15.2f\n",
                       ct.MaHang, mh.TenHang,
                       ct.SoLuongMua, ct.DonGia, ct.ThanhTien);
            }
        }
        fclose(fct);
    }

    printf("\n-----------------------------------------------\n");
    printf("Tong tien hang     : %.2f\n", hd.TongTienHang);
    printf("Chiet khau (%.0f%%): %.2f\n", hd.TyLeChietKhau * 100, hd.ChietKhau);
    printf("Tong thanh toan    : %.2f\n", hd.TongThanhToan);

    // Xác nhận in ra file
    if (!xacNhan("Ban co muon in hoa don ra file?")) {
        printf("[THONG BAO] Khong in hoa don.\n");
        return;
    }

    // In ra file .txt riêng
    sprintf(tenFile, "HoaDon_%s.txt", soHD);
    FILE *fout = fopen(tenFile, "w");
    if (!fout) {
        printf("[LOI] Khong the tao file %s!\n", tenFile);
        return;
    }

    fprintf(fout, "===== HOA DON BAN HANG =====\n");
    fprintf(fout, "So HD: %s\nNgay: %s\n", hd.SoHD, hd.NgayHD);
    fprintf(fout, "%-10s %-20s %5s %15s %15s\n", "MaHang", "TenHang", "SL", "DonGia", "ThanhTien");

    fct = fopen("CTDH.BIN", "rb");
    if (fct) {
        while (fread(&ct, sizeof(ct), 1, fct)) {
            if (strcmp(ct.SoHD, soHD) == 0) {
                FILE *fmh = fopen("MH.BIN", "rb");
                if (fmh) {
                    while (fread(&mh, sizeof(mh), 1, fmh)) {
                        if (strcmp(mh.MaHang, ct.MaHang) == 0) break;
                    }
                    fclose(fmh);
                } else {
                    strcpy(mh.TenHang, "Khong tim thay");
                }

                fprintf(fout, "%-10s %-20s %5d %15.2f %15.2f\n",
                        ct.MaHang, mh.TenHang,
                        ct.SoLuongMua, ct.DonGia, ct.ThanhTien);
            }
        }
        fclose(fct);
    }

    fprintf(fout, "\n-----------------------------------------------\n");
    fprintf(fout, "Tong tien hang     : %.2f\n", hd.TongTienHang);
    fprintf(fout, "Chiet khau (%.0f%%): %.2f\n", hd.TyLeChietKhau * 100, hd.ChietKhau);
    fprintf(fout, "Tong thanh toan    : %.2f\n", hd.TongThanhToan);
    fclose(fout);

    printf("[THANH CONG] Da in hoa don ra file %s\n", tenFile);
    ghiLog("INFO", "Hien thi va in hoa don %s", soHD);
}
void thongKeDoanhThu() {
    // Cấu trúc lưu doanh thu
    typedef struct {
        int d, m, y;
        float tong;
    } Item;

    Item stats[MAX_GROUPS] = {0};
    HoaDon hd;
    char tenFile[100];
    int d = 0, m = 0, y = 0;
    int ch, cnt = 0, found = 0;
    char label[20];

    const char *options[] = {
        "Theo ngay",
        "Theo thang",
        "Theo nam",
        "Quay lai"
    };
    ch = menuTongQuat("THONG KE DOANH THU", options, sizeof(options)/sizeof(options[0]));

    if (ch == sizeof(options)/sizeof(options[0])-1) return; 

    FILE *fhd = fopen("HD.BIN", "rb");
    if (!fhd) {
        printf("[LOI] Chua co hoa don nao!\n");
        return;
    }

    while (fread(&hd, sizeof(hd), 1, fhd)) {
        if (sscanf(hd.NgayHD, "%d/%d/%d", &d, &m, &y) != 3) continue; 
        found = 0;
        for (int i = 0; i < cnt; i++) {
            if (
                (ch == 0 && stats[i].d == d && stats[i].m == m && stats[i].y == y) || 
                (ch == 1 && stats[i].m == m && stats[i].y == y) ||                   
                (ch == 2 && stats[i].y == y)                                         
            ) {
                stats[i].tong += hd.TongThanhToan;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (cnt >= MAX_GROUPS) {
                printf("[LOI] So lieu thong ke vuot qua gioi han cho phep!\n");
                break;
            }
            stats[cnt].d = d;
            stats[cnt].m = m;
            stats[cnt].y = y;
            stats[cnt].tong = hd.TongThanhToan;
            cnt++;
        }
    }
    fclose(fhd);

    // In kết quả thống kê ra màn hình và ghi log
    printf("\n===== THONG KE DOANH THU =====\n");
    if (ch == 0) printf("%-12s %10s\n", "Ngay", "DoanhThu");
    else if (ch == 1) printf("%-12s %10s\n", "Thang", "DoanhThu");
    else printf("%-8s %10s\n", "Nam", "DoanhThu");

    for (int i = 0; i < cnt; i++) {
        if (ch == 0)
            sprintf(label, "%02d/%02d/%04d", stats[i].d, stats[i].m, stats[i].y);
        else if (ch == 1)
            sprintf(label, "%02d/%04d", stats[i].m, stats[i].y);
        else
            sprintf(label, "%04d", stats[i].y);

        printf("%-12s %10.2f\n", label, stats[i].tong);
        ghiLog("INFO", "Thong ke %s = %.2f", label, stats[i].tong);
    }

    printf("\nNhan phim bat ky de tiep tuc...");
    getch();
}