#pragma once

#include <iostream>
#include <string.h>
#include <iomanip>
#include "khaibao.h" 
#include "XuLiNhap.h" 

using namespace std;

void KhoiTaoCay(PTRVATTU &root) {
    root = NULL;
}

bool KiemTraRong(PTRVATTU root) {
    return root == NULL;
}

PTRVATTU TaoNodeVatTu(VATTU vt) {
    PTRVATTU p = new NodeVATTU;
    p->data = vt;
    p->left = NULL;
    p->right = NULL;
    return p;
}

void ThemNodeVaoCay(PTRVATTU &root, VATTU vt) {
    if (root == NULL) {
        root = TaoNodeVatTu(vt);
    }
    else {
        if (strcmp(vt.MAVT, root->data.MAVT) < 0) {
            ThemNodeVaoCay(root->left, vt);
        }
        else if (strcmp(vt.MAVT, root->data.MAVT) > 0) {
            ThemNodeVaoCay(root->right, vt);
        }
    }
}

PTRVATTU TimKiemVatTu(PTRVATTU root, char* maCachTim) {
    if (root == NULL) return NULL;
    int res = strcmp(maCachTim, root->data.MAVT);
    if (res == 0) return root; 
    if (res < 0) return TimKiemVatTu(root->left, maCachTim);
    return TimKiemVatTu(root->right, maCachTim);
}

//Them vattu
void NhapVatTu(PTRVATTU &root) {
    VATTU vt;
    while (true) {
        system("cls");
        cout << "--- NHAP THONG TIN VAT TU ---" << endl;
        cout << "Nhan Enter ngay tai o Ma VT de ket thuc nhap." << endl;
        
        vt.MAVT[0] = '\0';
        cout << "Nhap Ma Vat Tu (toi da 10 ky tu): ";
        NhapMa(vt.MAVT, 10);
        
        if (strlen(vt.MAVT) == 0) {
            break; 
        }

        if (TimKiemVatTu(root, vt.MAVT) != NULL) {
            cout << "\n=> Loi: Ma Vat Tu [" << vt.MAVT << "] da ton tai. Vui long nhap ma khac!\n";
            system("pause");
            continue;
        }

        vt.TENVT[0] = '\0';
        cout << "\nNhap Ten Vat Tu: ";
        NhapChuoi(vt.TENVT, 49);

        vt.DVT[0] = '\0';
        cout << "\nNhap Don Vi Tinh: ";
        NhapChuoi(vt.DVT, 19);

        cout << "\nNhap So Luong Ton: ";
        vt.SLTON = NhapSoNguyen();

        ThemNodeVaoCay(root, vt);
        cout << "\n\n=> Them vat tu thanh cong!" << endl;
        system("pause");
    }
}

//in ds vattu tang dan theo ten
// tao mang phu
void ChuyenCaySangMang(PTRVATTU root, PTRVATTU mangPhu[], int &soLuong) {
    if (root != NULL) {
        ChuyenCaySangMang(root->left, mangPhu, soLuong);
        mangPhu[soLuong] = root;
        soLuong++;
        ChuyenCaySangMang(root->right, mangPhu, soLuong);
    }
}

void SapXepMangTheoTen(PTRVATTU mangPhu[], int soLuong) {
    for (int i = 0; i < soLuong - 1; i++) {
        for (int j = i + 1; j < soLuong; j++) {
            if (strcmp(mangPhu[i]->data.TENVT, mangPhu[j]->data.TENVT) > 0) {
                PTRVATTU temp = mangPhu[i];
                mangPhu[i] = mangPhu[j];
                mangPhu[j] = temp;
            }
        }
    }
}

void XuatDanhSachVatTu(PTRVATTU root) {
    if (root == NULL) {
        cout << "\n=> Kho vat tu dang rong!\n";
        return;
    }
    
    PTRVATTU mangPhu[1000]; 
    int soLuong = 0;
    
    ChuyenCaySangMang(root, mangPhu, soLuong);
    SapXepMangTheoTen(mangPhu, soLuong);

    cout << left << setw(15) << "Ma VT" << setw(35) << "Ten Vat Tu" << setw(15) << "DVT" << setw(15) << "SL Ton" << endl;
    cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;

    for (int i = 0; i < soLuong; i++) {
        cout << left << setw(15) << mangPhu[i]->data.MAVT 
             << setw(35) << mangPhu[i]->data.TENVT 
             << setw(15) << mangPhu[i]->data.DVT 
             << setw(15) << mangPhu[i]->data.SLTON << endl;
    }
}

// Hieu chinh vattu
void HieuChinhVatTu(PTRVATTU root) {
    char maSua[11];
    maSua[0] = '\0';
    cout << "Nhap ma Vat Tu can chinh sua: ";
    NhapMa(maSua, 10);
    
    PTRVATTU p = TimKiemVatTu(root, maSua);
    if (p == NULL) {
        cout << "\n=> Loi: Khong tim thay ma Vat Tu " << maSua << "!\n";
        return;
    }
    
    cout << "\n--- THONG TIN CU ---";
    cout << "\nTen hien tai: " << p->data.TENVT;
    cout << "\nDVT hien tai: " << p->data.DVT;
    cout << "\nSL Ton (Khong duoc phep sua): " << p->data.SLTON;
    
    cout << "\n\n--- NHAP THONG TIN MOI ---";
    cout << "\nSua Ten VT: ";
    NhapChuoi(p->data.TENVT, 49); 
    
    cout << "\nSua DVT: ";
    NhapChuoi(p->data.DVT, 19);
    
    cout << "\n\n=> Da cap nhat thanh cong thong tin!\n";
}

//Xoa vat tu
void TimNodeTheMang(PTRVATTU &p, PTRVATTU &q) {
    if (p->left != NULL) {
        TimNodeTheMang(p->left, q);
    } else {
        strcpy(q->data.MAVT, p->data.MAVT);
        strcpy(q->data.TENVT, p->data.TENVT);
        strcpy(q->data.DVT, p->data.DVT);
        q->data.SLTON = p->data.SLTON;
        
        q = p;
        p = p->right;
    }
}

void XoaVatTu(PTRVATTU &root, char* maXoa, bool &thanhCong) {
    if (root == NULL) return;
    
    int res = strcmp(maXoa, root->data.MAVT);
    if (res < 0) XoaVatTu(root->left, maXoa, thanhCong);
    else if (res > 0) XoaVatTu(root->right, maXoa, thanhCong);
    else {
        thanhCong = true;
        PTRVATTU q = root;
        if (root->left == NULL) root = root->right;
        else if (root->right == NULL) root = root->left;
        else TimNodeTheMang(root->right, q);
        delete q;
    }
}

// ==================== MENU VAT TU ====================
void MenuVatTu(PTRVATTU &root) {
    int choice;
    while (true) {
        system("cls");
        cout << "====== QUAN LY VAT TU ======" << endl;
        cout << "1. Them Vat Tu" << endl;
        cout << "2. In Danh Sach Vat Tu (Tang dan theo ten)" << endl;
        cout << "3. Hieu Chinh (Sua) Thong Tin Vat Tu" << endl;
        cout << "4. Xoa Vat Tu" << endl;
        cout << "0. Thoat" << endl;
        cout << "============================" << endl;
        cout << "Nhap lua chon: ";
        choice = NhapSoNguyen();

        switch (choice) {
            case 1:
                NhapVatTu(root);
                break;
            case 2:
                system("cls");
                cout << "--- DANH SACH VAT TU TON KHO ---" << endl;
                XuatDanhSachVatTu(root);
                cout << endl;
                system("pause");
                break;
            case 3:
                system("cls");
                cout << "--- HIEU CHINH VAT TU ---" << endl;
                HieuChinhVatTu(root);
                system("pause");
                break;
            case 4: {
                system("cls");
                cout << "--- XOA VAT TU ---" << endl;
                char maXoa[11];
                maXoa[0] = '\0';
                cout << "Nhap ma VT can xoa: ";
                NhapMa(maXoa, 10);
                
                if (strlen(maXoa) > 0) {
                    bool thanhCong = false;
                    XoaVatTu(root, maXoa, thanhCong);
                    if(thanhCong) cout << "\n=> Da xoa vat tu thanh cong!\n";
                    else cout << "\n=> Loi: Khong tim thay ma vat tu nay trong he thong!\n";
                }
                system("pause");
                break;
            }
            case 0:
                return;
            default:
                cout << "\n=> Lua chon khong hop le. Vui long thu lai!" << endl;
                system("pause");
                break;
        }
    }
}
