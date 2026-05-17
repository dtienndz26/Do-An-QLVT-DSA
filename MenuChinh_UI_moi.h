// =====================================================================
// FILE: MenuChinh_UI_moi.h  (DA SUA LOI)
// Cac sua:
//  1. C_YELLOW (14) tren nen trang (15) = vo hinh -> doi card TONG HOA DON
//     dung nen mau (C_BG_HD=6=olive/teal dam) cho value, hoac doi value color
//     thanh C_FG (den) de dam bao nhin thay.
//     Giu nguyen cau truc, chi doi mau value cua tung card cho hop le tren nen trang.
//  2. Them ham ResetConsole() tra ve color F9 + cls sau khi thoat menu.
//  3. Sua mc_stat: neu vc=C_YELLOW tren C_BG=trang thi in bang mau dam hon.
// =====================================================================

#ifndef MENUCHINHMOI_H
#define MENUCHINHMOI_H

#pragma once
#include "khaibao.h"
#include "XuLiVat_Tu.h"
#include <time.h>
#include <ctime>   // Thý vi?n ð? l?y th?i gian th?c

// ============================================================
//  HAM TINH TOAN DASHBOARD
// ============================================================

void TinhDashboard(DS_NHANVIEN &dsnv, PTRVATTU root,
                   int &tongHD, float &tongTonKho,
                   int &soHDNhap, int &soHDXuat) {
    tongHD = 0; soHDNhap = 0; soHDXuat = 0; tongTonKho = 0;
    for (int i = 0; i < dsnv.soluong; i++) {
        PTRHOADON p = dsnv.ds[i]->dshd;
        while (p != NULL) {
            tongHD++;
            if (p->data.loai == 'N') soHDNhap++;
            else                     soHDXuat++;
            p = p->next;
        }
    }
    int n = 0, soVT = DemSoVatTu(root);
    if (soVT > 0) {
        PTRVATTU* arr = new PTRVATTU[soVT];
        ChuyenCaySangMang(root, arr, n);
        for (int i = 0; i < n; i++) tongTonKho += arr[i]->data.SLTON;
        delete[] arr;
    }
}

// ============================================================
//  FORMAT SO CO DAU PHAY  vd: 26950000 -> "26,950,000"
// ============================================================
void FormatSoCoPhay(long long so, char* out) {
    char tmp[30];
    sprintf(tmp, "%lld", so);
    int len    = (int)strlen(tmp);
    int outIdx = 0;
    int dem    = len % 3;
    if (dem == 0) dem = 3;
    for (int i = 0; i < len; i++) {
        if (i == dem && i > 0) { out[outIdx++] = '.'; dem += 3; }
        out[outIdx++] = tmp[i];
    }
    out[outIdx] = '\0';
}

// ============================================================
//  HOA DON GAN NHAT
// ============================================================
struct HoaDonGanNhat {
    char SOHD[21];
    date ngaylap;
    char loai;
    float trigia;
    char hoTenNV[75];
};

void LayHoaDonGanNhat(DS_NHANVIEN &dsnv, HoaDonGanNhat result[], int &soLuong) {
    soLuong = 0;
    const int MAX_LAY = 50;
    HoaDonGanNhat tam[MAX_LAY];
    int nTam = 0;
    for (int i = 0; i < dsnv.soluong && nTam < MAX_LAY; i++) {
        PTRHOADON p = dsnv.ds[i]->dshd;
        while (p != NULL && nTam < MAX_LAY) {
            strcpy(tam[nTam].SOHD, p->data.SOHD);
            tam[nTam].ngaylap = p->data.ngaylap;
            tam[nTam].loai    = p->data.loai;
            tam[nTam].trigia  = p->data.trigiaHD;
            strcpy(tam[nTam].hoTenNV, dsnv.ds[i]->HO);
            strcat(tam[nTam].hoTenNV, " ");
            strcat(tam[nTam].hoTenNV, dsnv.ds[i]->TEN);
            nTam++; p = p->next;
        }
    }
    for (int i = 0; i < nTam - 1; i++) {
        for (int j = i + 1; j < nTam; j++) {
            bool doiCho = false;
            if      (tam[i].ngaylap.year  < tam[j].ngaylap.year)  doiCho = true;
            else if (tam[i].ngaylap.year == tam[j].ngaylap.year) {
                if      (tam[i].ngaylap.month  < tam[j].ngaylap.month)  doiCho = true;
                else if (tam[i].ngaylap.month == tam[j].ngaylap.month)
                    if  (tam[i].ngaylap.day    < tam[j].ngaylap.day)    doiCho = true;
            }
            if (doiCho) { HoaDonGanNhat tmp = tam[i]; tam[i] = tam[j]; tam[j] = tmp; }
        }
    }
    soLuong = (nTam > 5) ? 5 : nTam;
    for (int i = 0; i < soLuong; i++) result[i] = tam[i];
}

// ============================================================
//  STAT CARD
//  w  = tong rong (tính c? 2 c?t biên)
//  Cao co dinh 5 dong: border-top, label, value, desc, border-bot
// ============================================================
void VeStatCard(int x, int y, int w,
                const char* label, const char* value, const char* desc) {
    int inner = w - 2; // chieu rong noi dung (khong tinh 2 bien)

    SetColor(15, 8);
    // Dong tren
    gotoxy(x, y);
    cout << (char)218;
    for (int i = 0; i < inner; i++) cout << (char)196;
    cout << (char)191;
    // 3 dong noi dung
    for (int r = 1; r <= 3; r++) {
        gotoxy(x, y + r);
        cout << (char)179;
        for (int i = 0; i < inner; i++) cout << ' ';
        cout << (char)179;
    }
    // Dong duoi
    gotoxy(x, y + 4);
    cout << (char)192;
    for (int i = 0; i < inner; i++) cout << (char)196;
    cout << (char)217;

    // In noi dung — dung printf format chieu rong chinh xac bang inner
    SetColor(15, 8);
    gotoxy(x + 1, y + 1);
    printf("%-*.*s", inner, inner, label);

    SetColor(15, 9);
    gotoxy(x + 1, y + 2);
    printf("%-*.*s", inner, inner, value);

    SetColor(15, 8);
    gotoxy(x + 1, y + 3);
    printf("%-*.*s", inner, inner, desc);

    SetColor(15, 0);
}

// ============================================================
//  VE DASHBOARD BEN PHAI
//  Console rong 140. Sidebar chiem cot 0..29 (30 ky tu).
//  Dashboard: cot 30..139, DW = 110.
// ============================================================
void VeDashboard(DS_NHANVIEN &dsnv, PTRVATTU root, int soVatTu) {
    const int DX = 40;  
    const int DY = 1;
    const int DW = 80;  
    const int MAX_ROW = 26;

    // --- [S?A] Xóa vùng Dashboard và v? thêm thanh d?c ngãn cách bên trái ---
    SetColor(15, 0);
    for (int row = 0; row < MAX_ROW; row++) {
        gotoxy(DX, DY + row);
        printf("%-*s", DW + 5, ""); 
        // V? thanh d?c ngãn v?i Sidebar (t?a ð? DX - 1)
//        SetColor(15, 8);
//        gotoxy(DX - 1, DY + row); cout << (char)179;
    }

    // --- [THÊM] L?y và x? l? ngày tháng hi?n t?i ---
    time_t t = time(NULL);
    struct tm now = *localtime(&t);
    char sNgay[25];
    sprintf(sNgay, "Ngay %02d/%02d/%04d", now.tm_mday, now.tm_mon + 1, now.tm_year + 1900);

    // --- [S?A] In T?NG K?T và NGÀY THÁNG ---
    SetColor(15, 9);
    gotoxy(DX + 2, DY); cout << "TONG KET"; 
    SetColor(15, 0);
    int lenNgay = (int)strlen(sNgay);
    gotoxy(DX + DW - lenNgay - 2, DY); // Cãn l? ph?i cho ngày
    cout << sNgay;

    // (Ph?n tính toán Dashboard gi? nguyên nhý c?)
    int tongHD = 0, soHDNhap = 0, soHDXuat = 0;
    float tongTonKho = 0;
    TinhDashboard(dsnv, root, tongHD, tongTonKho, soHDNhap, soHDXuat);

    // (Ph?n v? 4 Card Stat gi? nguyên t?a ð?)
    const int CARD_W = (DW - 6) / 2; 
    const int CARD_Y1 = DY + 2;
    const int CARD_Y2 = CARD_Y1 + 5;
    const int COL1 = DX + 2;
    const int COL2 = COL1 + CARD_W + 2;
    char buf[30];
    sprintf(buf, "%d", soVatTu); VeStatCard(COL1, CARD_Y1, CARD_W, "VAT TU", buf, "san pham");
    sprintf(buf, "%d", dsnv.soluong); VeStatCard(COL2, CARD_Y1, CARD_W, "NHAN VIEN", buf, "nhan su");
    sprintf(buf, "%d", tongHD); VeStatCard(COL1, CARD_Y2, CARD_W, "HOA DON", buf, "tong cong");
    FormatSoCoPhay((long long)tongTonKho, buf); VeStatCard(COL2, CARD_Y2, CARD_W, "TON KHO", buf, "luong ton");

    // --- [S?A CHI TI?T] Ph?n 3 hóa ðõn ð? hi?n FULL NAME ---
    const int HD_Y = DY + 12;
    SetColor(15, 0);
    gotoxy(DX + 25, HD_Y+1); cout << " *** 5 HOA DON MOI NHAT ***";

    HoaDonGanNhat gn[5];
    int soGN = 0;
    LayHoaDonGanNhat(dsnv, gn, soGN);

    const int ROW_W = DW - 4; 
    for (int i = 0; i < soGN; i++) {
        int ry = HD_Y + 2 + i * 2; 
        SetColor(15, 8);
        gotoxy(DX + 2, ry); for(int c=0; c < ROW_W; c++) cout << (char)196; 

        if (gn[i].loai == 'N') SetColor(15, 9); else SetColor(15, 12);
        gotoxy(DX + 2, ry + 1); printf("[%c]", gn[i].loai);
        
        SetColor(15, 0);
        // T?i ýu l?i các c?t X ð? dành ch? cho Tên
        gotoxy(DX + 6, ry + 1);  printf("%-8.8s", gn[i].SOHD);   // S? HD
        gotoxy(DX + 15, ry + 1); printf("%02d/%02d/%04d", gn[i].ngaylap.day, gn[i].ngaylap.month, gn[i].ngaylap.year); // Ngày
        
        // C?T TÊN: Tãng t? 15 lên 25 k? t?, lùi t?a ð? X v? 22
        gotoxy(DX + 28, ry + 1); 
        printf("%-25.25s", gn[i].hoTenNV); 
        
        // C?T TR? GIÁ: Cãn l? ph?i linh ho?t theo ROW_W
        char strTG[20];
        FormatSoCoPhay((long long)gn[i].trigia, strTG);
        int tgLen = (int)strlen(strTG);
        gotoxy(DX + 2 + ROW_W - tgLen, ry + 1); 
        printf("%s", strTG);
    }
}

// ============================================================
//  VE SIDEBAR MENU (cot 0..29)
// ============================================================
void VeKhungSidebar() {
    const int SBW = 38;      
    const int OFFSET_X = 4;  
    const int OFFSET_Y = 1;  
    const int MAX_ROW = 26; 
    
    SetColor(15, 0);
    for (int row = 0; row < MAX_ROW; row++) {
        gotoxy(OFFSET_X, OFFSET_Y + row);
        for (int col = 0; col < SBW; col++) cout << ' ';
    }

    // --- V? THANH NGÃN CÁCH D?C ---
    SetColor(15, 8);
    for (int row = 0; row < MAX_ROW; row++) {
        gotoxy(OFFSET_X + SBW, OFFSET_Y + row); cout << (char)179; // Thanh chính
        gotoxy(OFFSET_X + SBW + 2, OFFSET_Y + row); cout << (char)179; // Thanh ph? t?o kho?ng cách ngãn gi?a
    }

    SetColor(15, 9);
    gotoxy(OFFSET_X + 2, OFFSET_Y + 1);  cout << "HE THONG";
    SetColor(15, 0);
    gotoxy(OFFSET_X + 2, OFFSET_Y + 2);  cout << "QUAN LY VAT TU";

    SetColor(15, 8);
    gotoxy(OFFSET_X + 1, OFFSET_Y + 4); 
    for (int i = 0; i < SBW - 2; i++) cout << (char)196;

    // --- S?A L?I THI?U CH? ? D?NG CHÚ THÍCH ---
    gotoxy(OFFSET_X + 1, OFFSET_Y + 23);
    for (int i = 0; i < SBW - 2; i++) cout << (char)196;
    
    gotoxy(OFFSET_X + 1, OFFSET_Y + 24);
    SetColor(15, 0);
    // Tãng ð? r?ng in ra ð? không b? c?t ch?
    printf(" <%c%c>: Di chuyen | Enter: Chon", 24, 25); 
}
void InCacItemMenu(int chon) {
    const int SBW = 38; 
    const int OFFSET_X = 4;
    const int OFFSET_Y = 1;
    const char* ICONS[] = {"VT", "NV", "HD", "TK"};
    const int ITEM_Y0   = OFFSET_Y + 6;
    const int ITEM_STEP = 4; // Tãng bý?c nh?y lên 4 ð? các ô có kho?ng cách ð?u
    
    for (int i = 0; i < MENU_COUNT; i++) {
        int iy = ITEM_Y0 + i * ITEM_STEP;
        if (i == chon) {
            SetColor(9, 15); 
            // V? ô màu cao 3 d?ng ð? ch? n?m gi?a
            for (int r = 0; r < 3; r++) {
                gotoxy(OFFSET_X + 1, iy + r);
                for(int c=0; c < SBW - 5; c++) cout << ' ';
            }
            // Cãn ch? vào d?ng th? 2 c?a ô màu (iy + 1)
            gotoxy(OFFSET_X + 3, iy + 1); printf("[%s]", ICONS[i]);
            gotoxy(OFFSET_X + 9, iy + 1); printf("%-s", MENU_ITEMS[i]);
        } else {
            SetColor(15, 8); 
            for (int r = 0; r < 3; r++) {
                gotoxy(OFFSET_X + 1, iy + r);
                for(int c=0; c < SBW - 2; c++) cout << ' ';
            }
            // Cãn ch? vào d?ng th? 2 (iy + 1)
            gotoxy(OFFSET_X + 3, iy + 1); printf("[%s]", ICONS[i]);
            SetColor(15, 0);
            gotoxy(OFFSET_X + 9, iy + 1); printf("%-s", MENU_ITEMS[i]);
        }
    }
}

// ============================================================
//  HAM CHINH
// ============================================================
int MenuChinh_UI(DS_NHANVIEN &dsnv, PTRVATTU root) {
    int chon = 0;
    int cu = -1; // Bi?n lýu v? trí c?
    int soVatTu = DemSoVatTu(root);

    system("cls");
    VeKhungSidebar(); // Ch? v? logo, ðý?ng k? 1 l?n duy nh?t
    VeDashboard(dsnv, root, soVatTu);

    while (true) {
        // Ch? v? l?i Menu khi có s? thay ð?i 'chon'
        if (chon != cu) {
            InCacItemMenu(chon); 
            cu = chon;
        }

        char nut = _getch();
        if (nut == 224 || nut == 0 || nut == -32) {
            nut = _getch();
            if (nut == 72) chon = (chon > 0) ? chon - 1 : MENU_COUNT - 1;
            if (nut == 80) chon = (chon < MENU_COUNT - 1) ? chon + 1 : 0;
        } else if (nut == 13) return chon;
    }
}

#endif // MENUCHINHMOI_H
