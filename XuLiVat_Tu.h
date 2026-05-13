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

int DemSoVatTu(PTRVATTU root){
    if (root == NULL) return 0;
    return 1 + DemSoVatTu(root->left) + DemSoVatTu(root->right);
}

PTRVATTU TaoNodeVatTu(VATTU vt) {
    PTRVATTU p = new NodeVATTU;
    p->data = vt;
    p->left = NULL;
    p->right = NULL;
    return p;
}

void ThemNodeVaoCay(PTRVATTU &root, VATTU vt){
    if(root == NULL){
        root = TaoNodeVatTu(vt);
    }
    else{
        if(strcmp(vt.MAVT, root->data.MAVT) < 0){
            ThemNodeVaoCay(root->left, vt);
        }
        else if(strcmp(vt.MAVT, root->data.MAVT) > 0){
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

//in ds vattu tang dan theo ten quick srt
// tao mang phu
void ChuyenCaySangMang(PTRVATTU root, PTRVATTU mangPhu[], int &soLuong){
    if (root != NULL) {
        ChuyenCaySangMang(root->left, mangPhu, soLuong);
        mangPhu[soLuong] = root;
        soLuong++;
        ChuyenCaySangMang(root->right, mangPhu, soLuong);
    }
}

void Sort(PTRVATTU A[], int q, int r){
    PTRVATTU temp;
    int i = q;
    int j = r;
    
    char x[50];
    strcpy(x, A[(q + r) / 2]->data.TENVT); 

    do{
        while (strcmp(A[i]->data.TENVT, x) < 0) i++; 
        while (strcmp(A[j]->data.TENVT, x) > 0) j--; 
        
        if(i <= j){
            temp = A[i];
            A[i] = A[j];
            A[j] = temp;
            i++; 
            j--;
        }
    }while(i <= j);
    if(q < j) 
        Sort(A, q, j);
    if(i < r)
        Sort(A, i, r);
}
void SapXepMangTheoTen(PTRVATTU mangPhu[], int soLuong){
    if(soLuong > 1){
        Sort(mangPhu, 0, soLuong - 1); 
    }
}

bool CheckVatTuDaLapHD(DS_NHANVIEN &dsnv, char* maVT){
    for (int i = 0; i < dsnv.soluong; i++) {
        PTRHOADON p = dsnv.ds[i]->dshd;
        while (p != NULL) {
            for (int j = 0; j < p->data.dscthd.soluong; j++){ //duyet qua dscthd
                if (strcmp(p->data.dscthd.ds[j].MAVT, maVT) == 0) {
                    return true; //tim thay vattu da lap hd
                }
            }
            p = p->next;
        }
    }
    return false;
}

void XuatDanhSachVatTu(PTRVATTU root){
    if (root == NULL) {
        cout << "\n=> Kho vat tu dang rong!\n";
        return;
    }
    
    int soLuong = 0;
	PTRVATTU* mangPhu = new PTRVATTU[DemSoVatTu(root)];
    
    ChuyenCaySangMang(root, mangPhu, soLuong);
    SapXepMangTheoTen(mangPhu, soLuong);

    cout << left << setw(15) << "Ma VT" << setw(50) << "Ten Vat Tu" << setw(15) << "DVT" << setw(15) << "SL Ton" << endl;
    cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;

    for(int i = 0; i < soLuong; i++){
        cout << left << setw(15) << mangPhu[i]->data.MAVT 
             << setw(50) << mangPhu[i]->data.TENVT 
             << setw(15) << mangPhu[i]->data.DVT 
             << setw(15) << mangPhu[i]->data.SLTON << endl;
    }
    delete[] mangPhu;
}

void DoCayVaoMang(PTRVATTU root, VATTU* arr[], int &n){
    if (root != NULL) {
        DoCayVaoMang(root->left, arr, n);
        arr[n++] = &(root->data);
        DoCayVaoMang(root->right, arr, n);
    }
}

VATTU* ChonVatTuDong(PTRVATTU root) {
    if (root == NULL) return NULL;

    int n = 0;
	VATTU** arrVT = new VATTU*[DemSoVatTu(root)];
    DoCayVaoMang(root, arrVT, n);

    int chon = 0;
    while (true) {
        system("cls");
        cout << "============= CHON VAT TU MUA/BAN =============" << endl;
        cout << "=> Dung mui ten [LEN] | [XUONG] de di chuyen." << endl;
        cout << "=> 	 [ENTER]: Chon | [ESC]: Quay lai" << endl;
        cout << "-----------------------------------------------" << endl;
        
        for (int i = 0; i < n; i++) {
            if(i == chon){
                cout << "   >> [ " << setw(10) << left << arrVT[i]->MAVT 
                     << " | " << setw(20) << left << arrVT[i]->TENVT 
                     << " | Ton: " << arrVT[i]->SLTON << " ] <<" << endl;
            } else { 
                cout << "      " << setw(10) << left << arrVT[i]->MAVT 
                     << " | " << setw(20) << left << arrVT[i]->TENVT 
                     << " | Ton: " << arrVT[i]->SLTON << endl;
            }
        }
        cout << "===============================================" << endl;

        char key = _getch();
        if (key == -32 || key == 224){ 
            key = _getch(); 
            if (key == 72) { // Mui ten LEN
                if (chon > 0) chon--;
                else chon = n - 1;
            } else if (key == 80) { // Mui ten XUONG
                if (chon < n - 1) chon++;
                else chon = 0; 
            }
        }else if (key == 13){ // ENTER
    		VATTU* ketQua = arrVT[chon];
    		delete[] arrVT;
    		return ketQua; 
		}else if (key == 27){ // ESC
    		delete[] arrVT;
    		return NULL; 
		}
    }
}
// Hieu chinh vattu
void HieuChinhVatTu(PTRVATTU &root){
    VATTU* vtSelected = ChonVatTuDong(root);
    if (vtSelected == NULL) {
        cout << "\n=> Da huy thao tac hieu chinh.\n";
        return;
    }
    system("cls");
    cout << "--- HIEU CHINH VAT TU ---" << endl;
    cout << "Ma VT: " << vtSelected->MAVT << " (Khong duoc sua ma)" << endl;
    cout << "Ten VT cu: " << vtSelected->TENVT << endl;
    cout << "Don vi tinh cu: " << vtSelected->DVT << endl;
    cout << "-------------------------" << endl;

    cout << "Nhap Ten VT moi: ";
    char tenMoi[31] = "";
    NhapChuoi(tenMoi, 30);
    if (strlen(tenMoi) > 0) 
		strcpy(vtSelected->TENVT, tenMoi);

    cout << "\nNhap Don vi tinh moi: ";
    char dvtMoi[11] = "";
    NhapChuoi(dvtMoi, 10);
    if (strlen(dvtMoi) > 0) 
		strcpy(vtSelected->DVT, dvtMoi);

    cout << "\n=> Da hieu chinh vat tu thanh cong!\n";
    system("pause");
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
        if (root->left == NULL) 
			root = root->right;
        else if (root->right == NULL) 
			root = root->left;
        else 
			TimNodeTheMang(root->right, q);
        delete q;
    }
}

void XoaVatTuVoiMenu(PTRVATTU &root, DS_NHANVIEN &dsnv){
    VATTU* vtSelected = ChonVatTuDong(root); 

    if (vtSelected == NULL) {
        cout << "\n=> Da huy thao tac xoa.\n";
        return;
    }
    if (CheckVatTuDaLapHD(dsnv, vtSelected->MAVT)) {
        cout << "\n[!] KHONG THE XOA, VAT TU DA LAP HOA DON.\n";
        system("pause");
        return;
    }

    char maXoa[11];
    strcpy(maXoa, vtSelected->MAVT);
    
    cout << "\nBan co chac chan muon xoa vat tu [" << vtSelected->TENVT << "]? (Y/N): ";
    char c = _getch();
    if (toupper(c) == 'Y') {
        bool thanhCong = false;
        XoaVatTu(root, maXoa, thanhCong);
        if (thanhCong) cout << "\n=> Da xoa vat tu thanh cong!\n";
    } else {
        cout << "\n=> Huy xoa.\n";
    }
    system("pause");
}

// ==================== MENU VAT TU ====================
void MenuVatTu(PTRVATTU &root, DS_NHANVIEN &dsnv) {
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
                HieuChinhVatTu(root);
            	break;
            case 4:{
                XoaVatTuVoiMenu(root, dsnv);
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
