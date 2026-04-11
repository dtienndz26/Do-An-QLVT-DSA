#pragma once

#include <iostream>
#include <string.h>
#include <iomanip>
#include <conio.h> 
#include "khaibao.h" 
#include "XuLiNhap.h"
#include "XuLiNhan_Vien.h"
#include "XuLiVat_Tu.h"


bool LaNamNhuan(int nam){
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

int SoNgayTrongThang(int thang, int nam){
    switch(thang){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return LaNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}

bool KiemTraNgay(int day, int month, int year){
	if(year < 0 || year > 2026) return false;
	if(month < 1 || month > 12) return false;
	
	int maxDay = SoNgayTrongThang(month, year);
	if(day < 1 || day > maxDay) return false;
	
	return true;
}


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


int ChonNhanVienDong(DS_NHANVIEN &dsnv) {
    if (dsnv.soluong == 0) return -1; 
    
    int chon = 0; 
    
    while (true) {
        system("cls");
        cout << "============= CHON NHAN VIEN LAP HOA DON =============" << endl;
        cout << "=> Dung mui ten [LEN]/[XUONG] de di chuyen." << endl;
        cout << "=> Nhan [ENTER] de chon, [ESC] de quay lai." << endl;
        cout << "------------------------------------------------------" << endl;
        
        for (int i = 0; i < dsnv.soluong; i++) {
            if (i == chon) {
                // Dong duoc highlight
                cout << "   >> [ " << setw(10) << left << dsnv.ds[i]->MANV 
                     << " | " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << " ] <<" << endl;
            } else {
                // Dong binh thuong
                cout << "      " << setw(10) << left << dsnv.ds[i]->MANV 
                     << " | " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << endl;
            }
        }
        cout << "======================================================" << endl;

        char key = _getch();
        if (key == -32 || key == 224) { 
            key = _getch(); 
            if (key == 72) { // Mui ten LEN
                if (chon > 0) chon--;
                else chon = dsnv.soluong - 1; 
            } else if (key == 80) { // Mui ten XUONG
                if (chon < dsnv.soluong - 1) chon++;
                else chon = 0; 
            }
        } else if (key == 13) { // ENTER
            return chon; 
        } else if (key == 27) { // ESC
            return -1; 
        }
    }
}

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

void NhapChiTietHoaDon(DS_CT_HOADON &dsct, char loai, PTRVATTU &root){
	dsct.soluong = 0;
	
	while(true){
		if(dsct.soluong >= 20){
			cout << "\n=> Loi: Danh sach chi tiet hoa don da day (20/20)\n";
			system("pause");
            break;
		}
        VATTU* vtSelected = ChonVatTuDong(root);
        
        if (vtSelected == NULL) {
            break; 
        }
        CT_HOADON ct;
        strcpy(ct.MAVT, vtSelected->MAVT); 
		
        //Trung
        bool trung = false;
        for(int i = 0; i < dsct.soluong; i++){
            if(strcmp(dsct.ds[i].MAVT, ct.MAVT) == 0){
                trung = true;
                break;
            }
        }
        if(trung){
            cout << "\n=> Loi: Vat tu [" << ct.MAVT << "] da co trong hoa don nay. Vui long chon mon khac!\n";
            system("pause");
            continue;
        }
		system("cls");
	    cout << "--- NHAP CHI TIET THU " << dsct.soluong + 1 << " ---" << endl;
        cout << "=> Vat tu dang chon: " << vtSelected->TENVT << " (Ma: " << vtSelected->MAVT << ")" << endl;
        cout << "=> So luong ton kho hien co: " << vtSelected->SLTON << endl;
        cout << "-----------------------------------" << endl;
		
		while(true){
			cout << "Nhap so luong can " << (loai == 'X' ? "XUAT" : "NHAP") << ": ";
			ct.SOLUONG = NhapSoNguyen();
			
			if(ct.SOLUONG <= 0){
				cout << "=> Loi: So luong phai > 0\n";
				continue;
			}
			if(loai == 'X'){
				if(ct.SOLUONG > vtSelected->SLTON){
					cout << "=> Loi: Trong kho chi con " << vtSelected->SLTON << " san pham!\n";
					continue;
				}
			}
			break;
		}	
		while(true){
            cout << "Nhap Don Gia (VND): ";
            cin >> ct.DONGIA;

            if(cin.fail() || ct.DONGIA < 0){
                cin.clear(); cin.ignore(1000, '\n');
                cout << "=> Loi: Don gia khong hop le\n";
                continue;
            }
            break;
        }
		
		while(true){
            cout << "Nhap VAT (%): ";
            cin >> ct.VAT;
            if(cin.fail() || ct.VAT < 0){
                cin.clear(); cin.ignore(1000, '\n');
                cout << "=> Loi: VAT khong hop le\n";
                continue;
            }
            break;
        }
        if(loai == 'X'){
        	vtSelected->SLTON -= ct.SOLUONG;
		}
		else if(loai == 'N'){
			vtSelected->SLTON += ct.SOLUONG;
		}
		if(dsct.soluong < 20){
			dsct.ds[dsct.soluong++] = ct;
			cout << "\n >> Them thanh cong chi tiet vat tu!\n";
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

        
        system("cls");
        cout << "--- NHAP THONG TIN HOA DON ---" << endl;
        cout << "=> Nhan vien thuc hien: " << dsnv.ds[vitriNV]->HO << " " << dsnv.ds[vitriNV]->TEN << endl;
        cout << "------------------------------" << endl;

        char sohd[21]; 
        sohd[0] = '\0';
        while(true){
		    cout << "Nhap So Hoa Don: ";
		    NhapMa(sohd, 20);
		
		    if(strlen(sohd) == 0){
		        cout << "=> Loi: So hoa don khong duoc de trong\n";
		        continue;
		    }

			if(KiemTraTrungHD(dsnv, sohd)){
			    cout << "=> Hoa don da ton tai!\n";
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
		cin >> loai;
        loai = toupper(loai);
		while(loai != 'N' && loai != 'X'){
			cout << "=> Loi: Nhap sai loai (Chi N hoac X): ";
			cin >> loai;
            loai = toupper(loai);
		}
		
		//Nhap ct vat tu
		DS_CT_HOADON dsct;
		NhapChiTietHoaDon(dsct, loai, root);
		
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


void InHoaDon(DS_NHANVIEN &dsnv){
	char sohd[21]; 
    sohd[0] = '\0';
    cout << "\nNhap So Hoa Don: ";
    NhapMa(sohd, 20);
    while(strlen(sohd) == 0){
    	cout << "\n=> Loi: So hoa don khong duoc de trong\n";
    	cout << "\nNhap So Hoa Don: ";
    	NhapMa(sohd, 20);
	}
    
    for(int i = 0; i < dsnv.soluong; i++){
    	PTRHOADON p = dsnv.ds[i]->dshd;
    	while(p != NULL){
    		if(strcmp(p->data.SOHD, sohd) == 0){
    			// in thong tin hoa don
    			cout << "\n===== HOA DON =====\n";
    			cout << "So hoa don: " << p->data.SOHD << endl;
    			cout << "Ngay/Thang/Nam : " << p->data.ngaylap.day << "/"
    										<< p->data.ngaylap.month << "/"
    										<< p->data.ngaylap.year << endl;
    			cout << "Nhan vien: " << dsnv.ds[i]->HO << " " << dsnv.ds[i]->TEN << endl;
				cout << "Loai: " << p->data.loai << endl;
				
				// bang chi tiet
				cout << "\n--------------------------------------------------------------\n";
				cout << setw(10) << left << "MaVT"
					 << setw(10) << left << "SL" 
					 << setw(15) << left << "Don Gia"
					 << setw(15) << left << "Tri gia" << endl;
					 
				float tongTrigia = 0;
				
				for(int j = 0; j < p->data.dscthd.soluong; j++){
					CT_HOADON ct = p->data.dscthd.ds[j];
					
					float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
					tongTrigia += trigia;
					
					cout << setw(10) << left << ct.MAVT
						 << setw(10) << left << ct.SOLUONG 
						 << setw(15) << left << fixed << setprecision(2) << ct.DONGIA
						 << setw(15) << left << trigia << endl;
				}
				
				cout << "--------------------------------------------------------------\n";	
				cout << "Tong tri gia cua hoa don: " << tongTrigia << " VND" << endl;
				system("pause");
				return;			
			}
			p = p->next;
		}
	}
	cout << "\n=> Loi: Khong tim thay hoa don nao\n";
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
                InHoaDon(dsnv);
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
