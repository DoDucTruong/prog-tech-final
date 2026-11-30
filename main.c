#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "functions.h"

const char *mainMenu[] = {
    "Quan ly Mat hang",
    "Quan ly Hoa don",
    "Quan ly Chi tiet hoa don",
    "Hien thi hoa don",
    "Thong ke doanh thu",
    "Thoat"
};
const char *subMenuMH[] = {
    "Them mat hang",
    "Cap nhat mat hang",
    "Xoa mat hang",
    "Danh sach Mat hang",
    "Tim kiem mat hang",
    "Quay lai"
};
const char *subMenuHD[] = {
    "Them hoa don",
    "Cap nhat hoa don",
    "Xoa hoa don",
    "Danh sach Hoa don",
    "Tim kiem hoa don",
    "Quay lai"
};
const char *subMenuCTHD[] = {
    "Them chi tiet hoa don",
    "Cap nhat chi tiet hoa don",
    "Xoa chi tiet hoa don",
    "Danh sach Chi tiet hoa don",
    "Quay lai"
};

#define MAIN_MENU_SIZE (sizeof(mainMenu)/sizeof(mainMenu[0]))
#define MH_MENU_SIZE (sizeof(subMenuMH)/sizeof(subMenuMH[0]))
#define HD_MENU_SIZE (sizeof(subMenuHD)/sizeof(subMenuHD[0]))
#define CTHD_MENU_SIZE (sizeof(subMenuCTHD)/sizeof(subMenuCTHD[0]))

void menuMatHang();
void menuHoaDon();
void menuChiTietHD();

int main() {
    int choice;
    char so[MAX_MAHD];

    while (1) {
        choice = menuTongQuat("CHUONG TRINH QUAN LY BAN HANG", mainMenu, MAIN_MENU_SIZE);
        switch (choice) {
            case 0:
                system("cls"); 
                menuMatHang(); 
                break;
            case 1:
                system("cls");
                menuHoaDon(); 
                break;
            case 2:
                system("cls"); 
                menuChiTietHD(); 
                break;
            case 3:                 
                system("cls");
                    docChuoi("Nhap So Hoa Don: ", so, MAX_MAHD);
                    tinhTienThanhToan(so);
                    hienThiHoaDon(so);
                getch(); 
                break;
            case 4:
                system("cls"); 
                thongKeDoanhThu(); 
                break; 
            case 5: 
                printf("Cam on ban da su dung chuong trinh!");
                return 0;
        }
    }
    return 0;
}

void menuMatHang() {
    int ch;
    while(1) {
        ch = menuTongQuat("QUAN LY MAT HANG", subMenuMH, MH_MENU_SIZE);
        if (ch == MH_MENU_SIZE-1) break;
        switch (ch) {
            case 0: 
                system("cls");
                themMatHang(); 
                break;
            case 1: 
                system("cls");
                capNhatMatHang(); 
                break;
            case 2: 
                system("cls");
                xoaMatHang(); 
                break;
            case 3: 
                system("cls");
                danhSachMatHang(); 
                break;
            case 4: 
                system("cls");
                timKiemMatHang(); 
                break;
        }
        printf("\nNhan phim bat ki de tiep tuc...");
        getch();
    }
}
void menuHoaDon() {
    int ch;
    while(1) {
        ch = menuTongQuat("QUAN LY HOA DON", subMenuHD, HD_MENU_SIZE);
        if (ch == HD_MENU_SIZE-1) break;
        switch (ch) {
            case 0: 
                system("cls");
                themHoaDon(); 
                break;
            case 1: 
                system("cls"); 
                capNhatHoaDon(); 
                break;
            case 2: 
                system("cls"); 
                xoaHoaDon(); 
                break;
            case 3: 
                system("cls");
                danhSachHoaDon(); 
                break;
            case 4: 
                system("cls");
                timKiemHoaDon(); 
                break;
        }
        printf("\nNhan phim bat ki de tiep tuc...");
        getch();
    }
}
void menuChiTietHD() {
    int ch;
    while(1) {
        ch = menuTongQuat("QUAN LY CHI TIET HOA DON", subMenuCTHD, CTHD_MENU_SIZE);
        if (ch == CTHD_MENU_SIZE-1) break;
        switch (ch) {
            case 0: 
                system("cls");
                themChiTietHD(); 
                break;
            case 1:
                system("cls"); 
                capNhatChiTietHD(); 
                break;
            case 2:
                system("cls"); 
                xoaChiTietHD(); 
                break;
            case 3:
                system("cls"); 
                danhSachChiTietHD(); 
                break;
        }
        printf("\nNhan phim bat ki de tiep tuc...");
        getch();
    }    
}