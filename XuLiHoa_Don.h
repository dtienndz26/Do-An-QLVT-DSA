#pragma once

#include <iostream>
#include <string.h>
#include <iomanip>
#include <conio.h> 
#include "khaibao.h" 
#include "XuLiNhap.h"
#include "XuLiNhan_Vien.h"
#include "XuLiVat_Tu.h"
#include "Data.h"
#include <string>


//bool LaNamNhuan(int nam){
//    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
//}
//
//int SoNgayTrongThang(int thang, int nam){
//    switch(thang){
//        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
//            return 31;
//        case 4: case 6: case 9: case 11:
//            return 30;
//        case 2:
//            return LaNamNhuan(nam) ? 29 : 28;
//        default:
//            return 0;
//    }
//}
//
//bool KiemTraNgay(int day, int month, int year){
//	if(year < 0 || year > 2026) return false;
//	if(month < 1 || month > 12) return false;
//	
//	int maxDay = SoNgayTrongThang(month, year);
//	if(day < 1 || day > maxDay) return false;
//	
//	return true;
//}


bool KiemTraTrungHD(DS_NHANVIEN dsnv, char sohd[]){
    for(int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;

        while(p != NULL){
            if(strcmp(p->data.SOHD, sohd) == 0){
                return true;
            }
            p = p->next;
        }
    }
    return false;
}

//
//int ChonNhanVienDong(DS_NHANVIEN &dsnv) {
//    if (dsnv.soluong == 0) return -1; 
//    
//    int chon = 0; 
//    
//    while (true) {
//        system("cls");
//        cout << "============= CHON NHAN VIEN LAP HOA DON =============" << endl;
//        cout << "=> Dung mui ten [LEN]/[XUONG] de di chuyen." << endl;
//        cout << "=> Nhan [ENTER] de chon, [ESC] de quay lai." << endl;
//        cout << "------------------------------------------------------" << endl;
//        
//        for (int i = 0; i < dsnv.soluong; i++) {
//            if (i == chon) {
//                // Dong duoc highlight
//                cout << "   >> [ " << setw(10) << left << dsnv.ds[i]->MANV 
//                     << " | " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << " ] <<" << endl;
//            } else {
//                // Dong binh thuong
//                cout << "      " << setw(10) << left << dsnv.ds[i]->MANV 
//                     << " | " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << endl;
//            }
//        }
//        cout << "======================================================" << endl;
//
//        char key = _getch();
//        if (key == -32 || key == 224) { 
//            key = _getch(); 
//            if (key == 72) { // Mui ten LEN
//                if (chon > 0) chon--;
//                else chon = dsnv.soluong - 1; 
//            } else if (key == 80) { // Mui ten XUONG
//                if (chon < dsnv.soluong - 1) chon++;
//                else chon = 0; 
//            }
//        } else if (key == 13) { // ENTER
//            return chon; 
//        } else if (key == 27) { // ESC
//            return -1; 
//        }
//    }
//}

////////
////Chuyen cay sang mang tam
//void DoCayVaoMang(PTRVATTU root, VATTU* arr[], int &n) {
//    if (root != NULL) {
//        DoCayVaoMang(root->left, arr, n);
//        arr[n++] = &(root->data);
//        DoCayVaoMang(root->right, arr, n);
//    }
//}
//
//VATTU* ChonVatTuDong(PTRVATTU root) {
//    if (root == NULL) return NULL;
//
//    VATTU* arrVT[1000]; 
//    int n = 0;
//    DoCayVaoMang(root, arrVT, n);
//
//    int chon = 0;
//    while (true) {
//        system("cls");
//        cout << "============= CHON VAT TU MUA/BAN =============" << endl;
//        cout << "=> Dung mui ten [LEN] | [XUONG] de di chuyen." << endl;
//        cout << "=> 	 [ENTER]: Chon | [ESC]: Quay lai" << endl;
//        cout << "-----------------------------------------------" << endl;
//        
//        for (int i = 0; i < n; i++) {
//            if(i == chon){
//                cout << "   >> [ " << setw(10) << left << arrVT[i]->MAVT 
//                     << " | " << setw(20) << left << arrVT[i]->TENVT 
//                     << " | Ton: " << arrVT[i]->SLTON << " ] <<" << endl;
//            } else { 
//                cout << "      " << setw(10) << left << arrVT[i]->MAVT 
//                     << " | " << setw(20) << left << arrVT[i]->TENVT 
//                     << " | Ton: " << arrVT[i]->SLTON << endl;
//            }
//        }
//        cout << "===============================================" << endl;
//
//        char key = _getch();
//        if (key == -32 || key == 224) { 
//            key = _getch(); 
//            if (key == 72) { // Mui ten LEN
//                if (chon > 0) chon--;
//                else chon = n - 1;
//            } else if (key == 80) { // Mui ten XUONG
//                if (chon < n - 1) chon++;
//                else chon = 0; 
//            }
//        } else if (key == 13) { // ENTER
//            return arrVT[chon]; 
//        } else if (key == 27) { // ESC
//            return NULL; 
//        }
//    }
//}

void InDanhSachCT(DS_CT_HOADON &dsct, PTRVATTU root, char loai){
    if(dsct.soluong == 0){
        cout << "  (Chua co vat tu nao)\n";
        return;
    }
    cout << left << setw(5) << "STT"
         << setw(12) << "Ma VT"
         << setw(25) << "Ten VT"
         << setw(8)  << "SL"
         << setw(14) << "Don Gia"
         << setw(8)  << "VAT(%)"
         << setw(14) << "Thanh Tien" << endl;
    cout << string(86, '-') << endl;

    float tongTam = 0;
    for(int i = 0; i < dsct.soluong; i++){
        CT_HOADON &ct = dsct.ds[i];
        float tt = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
        tongTam += tt;

        PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
        char tenTam[50] = "???";
        if(node != NULL) strcpy(tenTam, node->data.TENVT);

        cout << left << setw(5)  << i + 1
             << setw(12) << ct.MAVT
             << setw(25) << tenTam
             << setw(8)  << ct.SOLUONG
             << setw(14) << fixed << setprecision(0) << ct.DONGIA
             << setw(8)  << fixed << setprecision(1) << ct.VAT
             << setw(14) << fixed << setprecision(0) << tt << endl;
    }
    cout << string(86, '-') << endl;
    cout << "  Loai: " << (loai == 'X' ? "Phieu XUAT" : "Phieu NHAP")
         << "   |   Tam tinh: " << fixed << setprecision(0) << tongTam << " VND\n";
}

// Xoa 1 CT khoi dsct (dong thoi rollback SLTON)
void XoaCTTrongHD(DS_CT_HOADON &dsct, char loai, PTRVATTU root, float &trigiaHD){
    if(dsct.soluong == 0){
        cout << "\n=> Chua co chi tiet nao de xoa!\n";
        system("pause");
        return;
    }

    int chon = 0;
    while(true){
        system("cls");
        cout << "======= XOA VAT TU KHOI HOA DON =======\n";
        cout << "=> Dung [LEN]/[XUONG] de chon, [ENTER] de xoa, [ESC] de quay lai.\n";
        cout << string(45, '-') << endl;

        for(int i = 0; i < dsct.soluong; i++){
            PTRVATTU node = TimKiemVatTu(root, dsct.ds[i].MAVT);
            char tenTam[50] = "???";
            if(node != NULL) strcpy(tenTam, node->data.TENVT);

            if(i == chon){
                cout << " >> [" << setw(3) << i+1 << "] "
                     << setw(12) << left << dsct.ds[i].MAVT
                     << setw(22) << left << tenTam
                     << "SL: " << dsct.ds[i].SOLUONG << " <<\n";
            } else {
                cout << "    [" << setw(3) << i+1 << "] "
                     << setw(12) << left << dsct.ds[i].MAVT
                     << setw(22) << left << tenTam
                     << "SL: " << dsct.ds[i].SOLUONG << "\n";
            }
        }
        cout << string(45, '-') << endl;

        char key = _getch();
        if(key == -32 || key == 224){
            key = _getch();
            if(key == 72){ // LEN
                chon = (chon > 0) ? chon - 1 : dsct.soluong - 1;
            } else if(key == 80){ // XUONG
                chon = (chon < dsct.soluong - 1) ? chon + 1 : 0;
            }
        } else if(key == 13){ // Enter -> xoa
            CT_HOADON &ct = dsct.ds[chon];

            // qlai slton
            PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
            if(node != NULL){
                if(loai == 'X') node->data.SLTON += ct.SOLUONG; // Xuat: cong
                else            node->data.SLTON -= ct.SOLUONG; //Nhap: tru
            }

            // Rollback trigia
            float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
            trigiaHD -= trigia;

            // Xoa khoi mang
            for(int i = chon; i < dsct.soluong - 1; i++){
                dsct.ds[i] = dsct.ds[i + 1];
            }
            dsct.soluong--;

            cout << "\n=> Da xoa chi tiet vat tu thanh cong!\n";
            system("pause");
            return;
        } else if(key == 27){ // ESC
            return;
        }
    }
}

void NhapChiTietHoaDon(DS_CT_HOADON &dsct, char loai, PTRVATTU &root, float &trigiaHD){
    dsct.soluong = 0;
    trigiaHD = 0;

    while(true){
        // Hien thi menu con
        system("cls");
        cout << "============ CHI TIET HOA DON (" << dsct.soluong << "/20) ============\n";
        InDanhSachCT(dsct, root, loai);
        cout << "\n-----------------------------------------------\n";
        if(dsct.soluong < 20)
            cout << "  [1] Them vat tu\n";
        if(dsct.soluong > 0)
            cout << "  [2] Xoa vat tu da nhap\n";
        cout << "  [0] Luu va thoat\n";
        cout << "-----------------------------------------------\n";
        cout << "Chon: ";
        int chon = NhapSoNguyen();

        if(chon == 0){
            break; // thoat, de TaoHoaDon kiem tra soluong
        }
        else if(chon == 1){
            if(dsct.soluong >= 20){
                cout << "\n=> Da day 20 vat tu, khong the them!\n";
                system("pause");
                continue;
            }
            // Chon vat tu
            VATTU* vtSelected = ChonVatTuDong(root);
            if(vtSelected == NULL) continue; // ESC -> quay lai menu

            // Kiem tra trung
            bool trung = false;
            for(int i = 0; i < dsct.soluong; i++){
                if(strcmp(dsct.ds[i].MAVT, vtSelected->MAVT) == 0){
                    trung = true; break;
                }
            }
            if(trung){
                cout << "\n=> Loi: Vat tu [" << vtSelected->MAVT << "] da co trong hoa don!\n";
                system("pause");
                continue;
            }

            // Nhap so luong, don gia, VAT
            system("cls");
            cout << "--- NHAP CHI TIET THU " << dsct.soluong + 1 << " ---\n";
            cout << "=> Vat tu: " << vtSelected->TENVT << " (Ma: " << vtSelected->MAVT << ")\n";
            cout << "=> SL ton kho hien co: " << vtSelected->SLTON << "\n";
            cout << "-----------------------------------\n";

            CT_HOADON ct;
            strcpy(ct.MAVT, vtSelected->MAVT);

            while(true){
                cout << "Nhap so luong can " << (loai == 'X' ? "XUAT" : "NHAP") << ": ";
                ct.SOLUONG = NhapSoNguyen();
                if(ct.SOLUONG <= 0){
                    cout << "=> Loi: So luong phai > 0\n"; continue;
                }
                if(loai == 'X' && ct.SOLUONG > vtSelected->SLTON){
                    cout << "=> Loi: Trong kho chi con " << vtSelected->SLTON << " san pham!\n"; continue;
                }
                break;
            }
            while(true){
                cout << "\nNhap Don Gia (VND): ";
                cin >> ct.DONGIA;
                if(cin.fail() || ct.DONGIA < 0){
                    cin.clear(); cin.ignore(1000, '\n');
                    cout << "=> Loi: Don gia khong hop le\n"; continue;
                }
                cin.ignore(1000, '\n');
                break;
            }
            while(true){
                cout << "\nNhap VAT (%): ";
                cin >> ct.VAT;
                if(cin.fail() || ct.VAT < 0){
                    cin.clear(); cin.ignore(1000, '\n');
                    cout << "=> Loi: VAT khong hop le\n"; continue;
                }
                cin.ignore(1000, '\n');
                break;
            }

            // Cap nhat SLTON va trigia
            float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
            trigiaHD += trigia;
            if(loai == 'X') vtSelected->SLTON -= ct.SOLUONG;
            else            vtSelected->SLTON += ct.SOLUONG;

            dsct.ds[dsct.soluong++] = ct;
            cout << "\n=> Them thanh cong! Thanh tien: " << fixed << setprecision(0) << trigia << " VND\n";
            system("pause");
        }
        else if(chon == 2){
            if(dsct.soluong == 0){
                cout << "\n=> Chua co chi tiet nao!\n";
                system("pause");
            } else {
                XoaCTTrongHD(dsct, loai, root, trigiaHD);
            }
        }
        else {
            cout << "\n=> Lua chon khong hop le!\n";
            system("pause");
        }
    }
}


void TaoHoaDon(DS_NHANVIEN &dsnv, PTRVATTU &root){
	while(true){
        system("cls");
        cout << "--- NHAP THONG TIN HOA DON ---" << endl;
        cout << "=> Nhan phim [ESC] de dung nhap hoac nhan phim bat ky de tiep tuc" << endl;
        char key = _getch(); 
        if(key == 27){
            break;       
        }
        
        int vitriNV = ChonNhanVienDong(dsnv);
        if (vitriNV == -1) {
            cout << "\n=> Da huy thao tac lap hoa don!\n";
            system("pause");
            continue; 
        }
        char sohd[21]; 
        sohd[0] = '\0';
        
        while(true){
            system("cls"); 
            cout << "--- NHAP THONG TIN HOA DON ---" << endl;
            cout << "=> Nhan vien thuc hien: " << dsnv.ds[vitriNV]->HO << " " << dsnv.ds[vitriNV]->TEN << endl;
            cout << "------------------------------" << endl;

            cout << "Nhap So Hoa Don(Nhan 0 de thoat): ";
            NhapMa(sohd, 20);
        	if (strcmp(sohd, "0") == 0) {
        		return; 
    		}
            if(strlen(sohd) == 0){
                cout << "=> Loi: So hoa don khong duoc de trong(Nhan bat ki de tiep tuc)";
                _getch(); 
                continue; 
            }

            if(KiemTraTrungHD(dsnv, sohd)){
                cout << "\n=> Hoa don da ton tai. Nhan bat ki de tiep tuc.";
                _getch(); 
                continue; 
            }
            break;
        }
        
        int day, month, year;
        cout << "\nNhap ngay lap (dd/mm/yyyy): ";
        day = NhapSoNguyen(); cout << "/";		
		month = NhapSoNguyen(); cout << "/";		
		year = NhapSoNguyen();
		while(!KiemTraNgay(day, month, year)){
			cout << "Nhap ngay lap vui long nhap lai (dd/mm/yyyy): ";
	        day = NhapSoNguyen(); cout << "/";		
			month = NhapSoNguyen(); cout << "/";		
			year = NhapSoNguyen();
		}
		char loai;
		cout << "\nNhap loai (N: Nhap, X: Xuat): ";
		loai = NhapLoaiHoaDon(); 
    
		
		//Nhap ct vat tu
		DS_CT_HOADON dsct;
		float trigiaHD = 0; 
		NhapChiTietHoaDon(dsct, loai, root, trigiaHD); 
		
        // Huy neu hoa don khong co chi tiet nao
        if (dsct.soluong == 0) {
            cout << "\n=> Hoa don rong, da huy thao tac!\n";
            system("pause");
            continue; 
        }

		PTRHOADON hd = new NodeHOADON;
		strcpy(hd->data.SOHD, sohd);
		hd->data.ngaylap.day = day;
		hd->data.ngaylap.month = month;
		hd->data.ngaylap.year = year;
		hd->data.loai = loai;
		hd->data.trigiaHD = trigiaHD;
		hd->data.dscthd = dsct;
		hd->next = NULL;
		
		// cap nhat cho nhan vien (Them vao cuoi)
		if(dsnv.ds[vitriNV]->dshd == NULL){
			dsnv.ds[vitriNV]->dshd = hd;
		}
		else{ 
            PTRHOADON tail = dsnv.ds[vitriNV]->dshd;
            while(tail->next != NULL){
                tail = tail->next;
            }
            tail->next = hd;
		}
        cout << "\n=> LAP HOA DON THANH CONG!\n";
        system("pause");
    }
}

void InHoaDon(DS_NHANVIEN &dsnv, PTRVATTU dsvt){
    system("cls");
    cout << "============= DANH SACH MA HOA DON DA LAP =============\n";
    int dem = 0;
    for (int i = 0; i < dsnv.soluong; i++) {
        PTRHOADON p = dsnv.ds[i]->dshd;
        while (p != NULL) {
            cout << left << "- " << setw(13) << p->data.SOHD;
            dem++;
            if (dem % 5 == 0) cout << endl; // in theo 5 ma tren 1 dong
            p = p->next;
        }
    }
    if (dem == 0) {
        cout << "He thong hien chua co hoa don nao!\n";
        cout << "========================================================\n";
        system("pause");
        return; 
    }
    if (dem % 5 != 0) cout << endl;
    cout << "========================================================\n\n";
    
    char sohd[21]; 
    sohd[0] = '\0';
    cout << "Nhap So Hoa Don (Nhap 0 de thoat): ";
    NhapMa(sohd, 20);
    if (strcmp(sohd, "0") == 0) {
        return; 
    }

    while(strlen(sohd) == 0){
        cout << "\n=> Loi: So hoa don khong duoc de trong\n";
        cout << "Nhap So Hoa Don: ";
        NhapMa(sohd, 20);
    }
    
    for(int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;
        while(p != NULL){
            if(strcmp(p->data.SOHD, sohd) == 0){
                system("cls"); 
                // in tt hoa don
                cout << "\n==================== HOA DON ====================\n";
                cout << "So hoa don: " << p->data.SOHD << endl;
                cout << "Ngay/Thang/Nam : " << p->data.ngaylap.day << "/"
                                            << p->data.ngaylap.month << "/"
                                            << p->data.ngaylap.year << endl;
                cout << "Nhan vien: " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << endl;
                cout << "Loai: " << (p->data.loai == 'N' ? "Nhap" : "Xuat") << endl;
                
                cout << "\n-----------------------------------------------------------------------\n";
                cout << setw(25) << left << "Ten VT"
                     << setw(10) << left << "SL" 
                     << setw(15) << left << "Don Gia"
                     << setw(15) << left << "Tri gia" << endl;
                    
                float tongTrigia = 0;
                
                for(int j = 0; j < p->data.dscthd.soluong; j++){
                    CT_HOADON ct = p->data.dscthd.ds[j];
                    
                    float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
                    tongTrigia += trigia;
                    
                    //tim ten vt
					PTRVATTU vtNode = TimKiemVatTu(dsvt, ct.MAVT);
                    char tenVTTam[50] = "Loi: Khong ton tai";
                    if (vtNode != NULL) {
                        strcpy(tenVTTam, vtNode->data.TENVT);
                    }
                    
                    cout << setw(25) << left << tenVTTam  // In ra Ten VT thay vi Ma VT
                         << setw(10) << left << ct.SOLUONG 
                         << setw(15) << left << fixed << setprecision(0) << ct.DONGIA
                         << setw(15) << left << fixed << setprecision(0) << trigia << endl;
                }
                
                cout << "-----------------------------------------------------------------------\n";  
                cout << "Tong tri gia cua hoa don: " << fixed << setprecision(0) << tongTrigia << " VND" << endl;
                system("pause");
                return;         
            }
            p = p->next;
        }
    }
    
    cout << "\n=> Loi: Khong tim thay hoa don mang ma '" << sohd << "'.\n";
    system("pause");
}

// ngay nao truoc se tru ngay sau ra duong, nguoc lai ra am
int SoSanhNgay(date a, date b){
	if(a.year != b.year) return a.year - b.year;
	if(a.month != b.month) return a.month - b.month;
	return a.day - b.day;
}

// ngayBatDau <= ngayXet <= ngayKetThuc
bool TrongKhoang(date ngayXet, date ngayBatDau, date ngayKetThuc){
	return SoSanhNgay(ngayXet, ngayBatDau) >= 0 && SoSanhNgay(ngayXet, ngayKetThuc) <= 0;
}

void ThongKeHoaDon(DS_NHANVIEN &dsnv) {
    while (true){
        system("cls");
        date ngayBatDau, ngayKetThuc;

        cout << "========== THONG KE HOA DON ==========" << endl;
        while (true) {
            cout << "\nNhap ngay bat dau (dd/mm/yyyy): ";
            ngayBatDau.day = NhapSoNguyen(); cout << "/";
            ngayBatDau.month = NhapSoNguyen(); cout << "/";
            ngayBatDau.year = NhapSoNguyen();
            
            while (!KiemTraNgay(ngayBatDau.day, ngayBatDau.month, ngayBatDau.year)) {
                cout << "\n=> Loi: Nhap lai ngay bat dau (dd/mm/yyyy): ";
                ngayBatDau.day = NhapSoNguyen(); cout << "/";
                ngayBatDau.month = NhapSoNguyen(); cout << "/";
                ngayBatDau.year = NhapSoNguyen();
            }

            cout << "\nNhap ngay ket thuc (dd/mm/yyyy): ";
            ngayKetThuc.day = NhapSoNguyen(); cout << "/";
            ngayKetThuc.month = NhapSoNguyen(); cout << "/";
            ngayKetThuc.year = NhapSoNguyen();
            
            while (!KiemTraNgay(ngayKetThuc.day, ngayKetThuc.month, ngayKetThuc.year)) {
                cout << "\n=> Loi: Nhap lai ngay ket thuc (dd/mm/yyyy): ";
                ngayKetThuc.day = NhapSoNguyen(); cout << "/";
                ngayKetThuc.month = NhapSoNguyen(); cout << "/";
                ngayKetThuc.year = NhapSoNguyen();
            }

            if (SoSanhNgay(ngayBatDau, ngayKetThuc) > 0) {
                cout << "=> Loi: Ngay bat dau khong duoc lon hon Ngay ket thuc!\n";
                continue;
            }
            break;
        }
        system("cls");
        cout << "\n              BANG LIET KE CAC HOA DON TRONG KHOANG THOI GIAN\n";
        cout << "   Tu ngay: " << ngayBatDau.day << "/" << ngayBatDau.month << "/" << ngayBatDau.year
             << "   Den ngay: " << ngayKetThuc.day << "/" << ngayKetThuc.month << "/" << ngayKetThuc.year << endl;

        cout << left << setw(15) << "So HD"
             << left << setw(15) << "Ngay lap"
             << left << setw(10) << "Loai HD"
             << left << setw(25) << "Ho ten NV lap"
             << left << setw(20) << "Tri gia hoa don" << endl;
        cout << "------------------------------------------------------------------------------------\n";
        bool timThay = false;
        for(int i = 0; i < dsnv.soluong; i++){
            PTRHOADON p = dsnv.ds[i]->dshd;
            while(p != NULL){
                if(TrongKhoang(p->data.ngaylap, ngayBatDau, ngayKetThuc)){
                    timThay = true;
                    string strNgayLap = to_string(p->data.ngaylap.day) + "/" + to_string(p->data.ngaylap.month) + "/" + to_string(p->data.ngaylap.year);
                    string strHoTen = string(dsnv.ds[i]->HO) + " " + string(dsnv.ds[i]->TEN);

                    cout << left << setw(15) << p->data.SOHD
                         << left << setw(15) << strNgayLap
                         << left << setw(10) << p->data.loai
                         << left << setw(25) << strHoTen
                         << left << setw(20) << fixed << setprecision(2) << p->data.trigiaHD << endl;
                }
                p = p->next;
            }
        }
        if(!timThay) cout << "\n=> Khong co hoa don nao trong khoang thoi gian nay!\n";

        cout << "\n------------------------------------------------------------------------------------\n";
        cout << "[ENTER]: Continue, [ESC]: Exit";
        
        char c;
        while(true){
            c = _getch();
            if(c == 13){ 
                break;     
            }
            if(c == 27){ 
                return;    
            }
        }
    }
}

void ThongKeTop10DoanhThu(DS_NHANVIEN &dsnv, PTRVATTU root){
    date ngayBD, ngayKT;
    
    cout << "\n--- THONG KE TOP 10 DOANH THU ---";
    while(true){
        cout << "\nNhap ngay bat dau (dd/mm/yyyy): ";
        ngayBD.day = NhapSoNguyen(); cout << "/"; ngayBD.month = NhapSoNguyen(); cout << "/"; ngayBD.year = NhapSoNguyen();
        cout << "\nNhap ngay ket thuc (dd/mm/yyyy): ";
        ngayKT.day = NhapSoNguyen(); cout << "/"; ngayKT.month = NhapSoNguyen(); cout << "/"; ngayKT.year = NhapSoNguyen();
        
        if(!KiemTraNgay(ngayBD.day, ngayBD.month, ngayBD.year) || !KiemTraNgay(ngayKT.day, ngayKT.month, ngayKT.year)){
            cout << "=> Loi: Ngay nhap vao khong hop le!\n";
            continue;
        }
        if(SoSanhNgay(ngayBD, ngayKT) > 0){
            cout << "=> Loi: Ngay bat dau phai nho hon ngay ket thuc!\n";
            continue;
        }
        break;
    }

    int soVT = DemSoVatTu(root);
	DoanhThuVT* dsTam = new DoanhThuVT[soVT];
	int nTam = 0;  

    //duyet qua nv
    for (int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;
    
        // duyet dslk hd cua nv
        while (p != NULL){
            if (p->data.loai == 'X' && TrongKhoang(p->data.ngaylap, ngayBD, ngayKT)){
                //duyet dscthd
                for (int j = 0; j < p->data.dscthd.soluong; j++){
                    CT_HOADON ct = p->data.dscthd.ds[j];
                    float tien = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
                    PTRVATTU node = TimKiemVatTu(root, ct.MAVT); 
                    if(node == NULL) continue;
					int k;
					for(k = 0; k < nTam; k++){
					    if(dsTam[k].nodeVT == node) break; // so sanh 2 ctro
					}
					if(k < nTam){
					    dsTam[k].doanhthu += tien;
					}else{
					    dsTam[nTam].nodeVT = node;
					    dsTam[nTam].doanhthu = tien;
					    nTam++;
					}
                }
            }
            p = p->next;
        }
    }
    //sxep mang tam giam dan theo doanh thu
    for (int i = 0; i < nTam - 1; i++){
        for (int j = i + 1; j < nTam; j++){
            if (dsTam[i].doanhthu < dsTam[j].doanhthu){
                DoanhThuVT temp = dsTam[i];
                dsTam[i] = dsTam[j];
                dsTam[j] = temp;
            }
        }
    }

    system("cls");
    cout << "\n               TOP 10 VAT TU CO DOANH THU CAO NHAT\n";
    cout << "       Tu ngay: " << ngayBD.day << "/" << ngayBD.month << "/" << ngayBD.year;
    cout << "  Den ngay: " << ngayKT.day << "/" << ngayKT.month << "/" << ngayKT.year << endl;
    cout << "------------------------------------------------------------------------\n";
    cout << left << setw(5)  << "STT" 
                 << setw(15) << "Ma Vat Tu" 
                 << setw(30) << "Ten Vat Tu" 
                 << setw(20) << "Doanh Thu (VND)" << endl;
    cout << "------------------------------------------------------------------------\n";

    if(nTam == 0){
        cout << "   => Khong co du lieu doanh thu trong khoang thoi gian nay!\n";
    }
	else
	{
        for(int i = 0; i < 10 && i < nTam; i++){
    		cout << left << setw(5)  << i + 1
         	<< setw(15) << dsTam[i].nodeVT->data.MAVT
         	<< setw(30) << dsTam[i].nodeVT->data.TENVT
         	<< setw(20) << fixed << setprecision(2) << dsTam[i].doanhthu << endl;
		}
    }
    cout << "------------------------------------------------------------------------\n";
    delete[] dsTam;
    system("pause");
}

void MenuHoaDon(DS_NHANVIEN &dsnv, PTRVATTU &dsvt){
    int choice;
    while (true) {
        system("cls");
        cout << "========== QUAN LY HOA DON ==========" << endl;
        cout << "1. Tao Hoa Don" << endl;
        cout << "2. In Hoa Don" << endl;   
		cout << "0. Thoat" << endl; 
        cout << "=====================================" << endl;
        cout << "Nhap lua chon: ";
        choice = NhapSoNguyen(); 
        switch(choice){
            case 1:
                TaoHoaDon(dsnv, dsvt);
                break;
            case 2:
                system("cls");
                InHoaDon(dsnv, dsvt);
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

void MenuThongKe(DS_NHANVIEN &dsnv, PTRVATTU &dsvt){
    int choice;
    while (true) {
        system("cls");
        cout << "========== THONG KE ==========" << endl; 
        cout << "1. Thong Ke Hoa Don" << endl;
        cout << "2. 10 Vat Tu co doanh thu cao nhat trong 1 khoang thoi gian" << endl;
		cout << "0. Thoat" << endl; 
        cout << "============================" << endl;
        cout << "Nhap lua chon: ";
        choice = NhapSoNguyen(); 
        switch(choice){
            case 1:
            	system("cls");
                ThongKeHoaDon(dsnv);
//                system("pause");
//                cout << endl;
                break;
            case 2:
                system("cls");
                ThongKeTop10DoanhThu(dsnv, dsvt);
                //system("pause");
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

