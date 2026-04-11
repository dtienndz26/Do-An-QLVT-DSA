#pragma once

#include <iostream>
#include <string.h>
#include <iomanip>
#include "khaibao.h" 
#include "XuLiNhap.h" 


void InDanhSachNhanVien(DS_NHANVIEN dsnv);
//Tim nhan vien theo MANV

int TimKiemNhanVien(DS_NHANVIEN dsnv, char* maNV){
    for(int i = 0; i < dsnv.soluong; i++){
        if (_stricmp(dsnv.ds[i]->MANV, maNV) == 0){
            return i; 
        }
    }
    return -1; 
}

//Ham so sanh theo ten -> ho
int SoSanhTenHo(NHANVIEN* nv1, NHANVIEN* nv2){

    int cmpTen = _stricmp(nv1->TEN, nv2->TEN);

    if (cmpTen != 0) {
        return cmpTen;
    }

    return _stricmp(nv1->HO, nv2->HO);

}
// sap xep chen(insertion sort)
int TimViTriChen(DS_NHANVIEN &dsnv, NHANVIEN* nvMoi){
    for (int i = 0; i < dsnv.soluong; i++) {
        if (SoSanhTenHo(dsnv.ds[i], nvMoi) > 0) {
            return i; 
        }
    }
    return dsnv.soluong; 
}

void ThemNhanVien(DS_NHANVIEN &dsnv, NHANVIEN* nvMoi){
    int viTri = TimViTriChen(dsnv, nvMoi); //goi ham tim vt can chen
    for (int i = dsnv.soluong; i > viTri; i--) {
        dsnv.ds[i] = dsnv.ds[i - 1];
    }
    dsnv.ds[viTri] = nvMoi;

    dsnv.soluong++; 
}
void NhapDSNhanVien(DS_NHANVIEN &dsnv){
    while(true){
        if (dsnv.soluong >= MAX_NV){
            cout << "\n=> Loi: Danh sach nhan vien da day(500/500)\n";
            system("pause");
            break;
        }
        system("cls");
        cout << "--- NHAP THONG TIN NHAN VIEN (" << dsnv.soluong << "/" << MAX_NV << ") ---" << endl;
        cout << "=> Nhan phim [ESC] de dung nhap hoac nhan phim bat ky de tiep tuc" << endl;
        char key = _getch(); 
        if(key == 27){
            break;       
        }
        char ma[11]; 
        ma[0] = '\0';
        cout << "\nNhap Ma Nhan Vien: ";
        NhapMa(ma, 10);
        if (strlen(ma) == 0) {
            cout << "\n=> Loi: Ma nhan vien khong duoc de trong\n";
            system("pause");
            continue;
        }
        if(TimKiemNhanVien(dsnv, ma) != -1){
            cout << "\n=> Loi: Ma nhan vien [" << ma << "] da ton tai\n";
            system("pause");
            continue;
        }
		//kh de rong
        char ho[50]; 
        ho[0] = '\0';
        do{
            cout << "\nNhap ho cua nhan vien: ";
            NhapChuoi(ho, 49);
        }while(strlen(ho) == 0);
		//kh de rong
        char ten[20]; 
        ten[0] = '\0';
        do{
            cout << "\nNhap ten nhan vien: ";
            NhapChuoi(ten, 19);
        }while (strlen(ten) == 0);

        char phai[5]; 
        phai[0] = '\0';
        cout << "\nNhap Phai (Nam/Nu): ";
        NhapChuoi(phai, 4);

        NHANVIEN* nvMoi = new NHANVIEN;
        strcpy(nvMoi->MANV, ma);
        strcpy(nvMoi->HO, ho);
        strcpy(nvMoi->TEN, ten);
        strcpy(nvMoi->PHAI, phai);
        
        nvMoi->dshd = NULL; 

        ThemNhanVien(dsnv, nvMoi);
        cout << "\n=> Them nhan vien thanh cong." << endl;
        system("pause");
    }
}


//In DANH SACH
void InDanhSachNhanVien(DS_NHANVIEN dsnv){
    if (dsnv.soluong == 0) {
        cout << "\nDanh sach nhan vien hien dang trong" << endl;
        return;
    }
    cout << "\n======================== DANH SACH NHAN VIEN ========================\n";
    cout << left << setw(15) << "MA NV" << setw(40) << "HO TEN" << setw(10) << "PHAI" << endl;
	cout << "---------------------------------------------------------------------\n";

    for(int i = 0; i < dsnv.soluong; i++){
        char HoTen[75];
        strcpy(HoTen, dsnv.ds[i]->HO);
        strcat(HoTen, " ");

        strcat(HoTen, dsnv.ds[i]->TEN);
        cout << left << setw(15) << dsnv.ds[i]->MANV << setw(40) << HoTen << setw(10) << dsnv.ds[i]->PHAI << endl;
    }
    cout << "=====================================================================\n";
    cout << "Tong cong: " << dsnv.soluong << " nhan vien.\n";
}

//Xoa Nhan Vien
void XoaNhanVien(DS_NHANVIEN &dsnv) {
    if (dsnv.soluong == 0) {
        cout << "\n=> Danh sach hien dang trong\n";
        system("pause");
        return;
    }

    system("cls");
    InDanhSachNhanVien(dsnv);

    cout << "\n=> Nhan phim [ESC] de HUY, hoac phim bat ky de tiep tuc xoa";
    char key = _getch(); 
    if (key == 27) { 
        return; 
    }

    char maXoa[11]; maXoa[0] = '\0';
    cout << "\n=> Nhap Ma NV can xoa: ";
    NhapMa(maXoa, 10);
    
    if (strlen(maXoa) == 0) {
        cout << "\n=> Loi: Ma nhan vien khong duoc de trong\n";
        system("pause");
        return;
    }

    int viTri = TimKiemNhanVien(dsnv, maXoa);
    if (viTri == -1) {
        cout << "\n=> Loi: Khong tim thay nhan vien co ma [" << maXoa << "]\n";
        system("pause");
        return;
    }

    if (dsnv.ds[viTri]->dshd != NULL) {
        cout << "\n=> Loi: Nhan vien nay da lap hoa don, KHONG THE XOA.\n";
        system("pause");
        return;
    }

    cout << "\nBan co chac chan muon xoa nhan vien [" << dsnv.ds[viTri]->HO << " " << dsnv.ds[viTri]->TEN << "](Y/N): ";
    char xacNhan;
    cin >> xacNhan;
    cin.ignore(); 

    if (xacNhan == 'Y' || xacNhan == 'y') {
        delete dsnv.ds[viTri]; 
        for (int i = viTri; i < dsnv.soluong - 1; i++) {
            dsnv.ds[i] = dsnv.ds[i + 1];
        }
        dsnv.soluong--;
        cout << "\n=> Xoa nhan vien thanh cong\n";
    } else {
        cout << "\n=> Da huy thao tac xoa\n";
    }
    system("pause");
}

//Sua nhan vien
void HieuChinhNhanVien(DS_NHANVIEN &dsnv){
    if(dsnv.soluong == 0){
        cout << "\n=> Danh sach hien dang trong\n";
        system("pause");
        return;
    }
    
    system("cls");
    InDanhSachNhanVien(dsnv);
    cout << "\n=> Nhan phim [ESC] de HUY, hoac phim bat ky de tiep tuc hieu chinh";
    char key = _getch(); 
    if (key == 27) { 
        return; 
    }
    char maSua[11]; 
    maSua[0] = '\0';
    cout << "\n=> Nhap Ma NV muon sua: "; 
    NhapMa(maSua, 10);
    
    if(strlen(maSua) == 0){
        cout << "\n=> Loi: Ma nhan vien khong duoc de trong!\n";
        system("pause");
        return;
    }

    int viTri = TimKiemNhanVien(dsnv, maSua);
    if (viTri == -1) {
        cout << "\n=> Loi: Khong tim thay nhan vien co ma [" << maSua << "]\n";
        system("pause");
        return;
    }
    
    cout << "\n----- THONG TIN HIEN TAI -----\n";
    cout << "Ho: " << dsnv.ds[viTri]->HO << "\nTen: " << dsnv.ds[viTri]->TEN << "\nPhai: " << dsnv.ds[viTri]->PHAI << endl;
    cout << "--------------------------\n";
    
    NHANVIEN* nvSua = dsnv.ds[viTri];
    
    for(int i = viTri; i < dsnv.soluong - 1; i++){
        dsnv.ds[i] = dsnv.ds[i + 1];
    }
    dsnv.soluong--; 
    // Khong de rong
    cout << "Nhap Ho moi (Khong duoc rong): ";
    do { 
        NhapChuoi(nvSua->HO, 49); 
    } while (strlen(nvSua->HO) == 0);
    
    // Khong de rong
    cout << "\nNhap Ten moi: ";
    do{ 
        NhapChuoi(nvSua->TEN, 19); 
    }while(strlen(nvSua->TEN) == 0);
    
    cout << "\nNhap Phai moi (Nam/Nu): ";
    NhapChuoi(nvSua->PHAI, 4);
    
    ThemNhanVien(dsnv, nvSua);
    
    cout << "\n=> Hieu chinh thanh cong.\n";
    system("pause");
}

void MenuNhanVien(DS_NHANVIEN &dsnv){
    int choice;
    while (true) {
        system("cls");
        cout << "========== QUAN LY NHAN VIEN ==========" << endl;
        cout << "1. Them Nhan Vien" << endl;
        cout << "2. In Danh Sach Nhan Vien" << endl;
        cout << "3. Hieu Chinh (Sua) Thong Tin Nhan Vien" << endl;
        cout << "4. Xoa Nhan Vien" << endl;
        cout << "0. Thoat" << endl;
        cout << "=======================================" << endl;
        cout << "Nhap lua chon: ";
        
        choice = NhapSoNguyen(); 
        switch(choice){
            case 1:
                NhapDSNhanVien(dsnv);
                break;
            case 2:
                system("cls");
                InDanhSachNhanVien(dsnv);
                cout << endl;
                system("pause");
                break;
            case 3:
                HieuChinhNhanVien(dsnv);
                break;
            case 4:
                XoaNhanVien(dsnv);
                break;
            case 0:
                return; 
            default:
                cout << "\n=> Lua chon khong hop le. Vui long thu lai!" << endl;
                system("pause");
                break;
        }
    }
}
