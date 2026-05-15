#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string.h>
#include <stdio.h>
#include "XuLiVat_Tu.h"
#include "XuLiNhan_Vien.h"

using namespace std;
//0 den
//8 xam
//9 xanh duong
//10 xanh la
//11 xanh nhat
//12 do
//14 vang
//15 trang

const int MX=30, MY = 0, MW = 50, MH = 26; //Menu

const int LX= 0, LY=0, LW = 80, LH=26; // Danh sach
const int TX=82, TY = 0, TW=35, TH=12; //Them moi
const int SX = 82, SY = 14, SW=35, SH=12; // Chinh sua

const int GY=29;// Huong dan

const int MSG_Y  = LY + LH; //tbao loi, nam cuoi ds
const int DATA_Y0 = LY + 7; //dong dau tien cua data
// khi lap hd, data bat dau tu LY+7
const int DATA_HD_Y0 = LY + 7;
const int PAGE_SZ = 15; 

//toa do tim kiem
const int SEARCH_X = 13;
const int SEARCH_Y = 3;

const char* MENU_ITEMS[] = {"VAT TU", "NHAN VIEN & LAP HOA DON", "THONG KE", "THOAT"};
const int MENU_COUNT = 4;


HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);

void gotoxy(int x, int y){
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hCon, c);
}

void SetColor(int backgound_color, int text_color){
    int color_code = backgound_color * 16 + text_color;
    SetConsoleTextAttribute(hCon, color_code);
}

//void hideCursor(){
//    CONSOLE_CURSOR_INFO cursorInfo;
//    cursorInfo.dwSize = 1;
//    cursorInfo.bVisible = FALSE;
//    SetConsoleCursorInfo(hCon, &cursorInfo);
//}

void drawBox(int x, int y, int w, int h){
    SetColor(15, 9);
    gotoxy(x, y); cout << (char)218;
    for(int i = 0; i < w; i++) cout << (char)196;
    cout << (char)191;
    for(int i = 1; i <= h; i++){
        gotoxy(x, y + i); cout << (char)179;
        gotoxy(x + w + 1, y + i); cout << (char)179;
    }
    gotoxy(x, y + h + 1); cout << (char)192;
    for (int i = 0; i < w; i++) cout << (char)196;
    cout << (char)217;
}
void veTitle(int x, int y, int w, const char* title){
    // Xoa dong cu
    SetColor(15, 9);
    gotoxy(x+1, y+1);
    for(int i = 0; i < w; i++) cout << ' ';
    // in title vao giua dong 
    int tx = x + (w - strlen(title)) / 2;
    gotoxy(tx, y+1);
    cout << title;
}



//int MenuChinh_UI() {
//    int chon = 0;
//    system("cls"); 
//    drawBox(MX, MY, MW, MH);
//    veTitle(MX, MY, MW, "HE THONG QUAN LY VAT TU");
//
//    while(true){
//        for(int i = 0; i < MENU_COUNT; i++){
//            gotoxy(MX + 18, MY + 8 + i * 2);
//            
//            if(i == chon){
//                SetColor(15, 12);
//                cout << " > " << MENU_ITEMS[i] << "     "; 
//            } else {
//                SetColor(15, 9); 
//                cout << "   " << MENU_ITEMS[i] << "     ";
//            }
//        }
//        char nut = _getch();
//        if (nut == 224 || nut == 0 || nut == -32){
//            nut = _getch();
//            if (nut == 72) chon = (chon > 0) ? chon - 1 : MENU_COUNT - 1; //LEN
//            if (nut == 80) chon = (chon < MENU_COUNT - 1) ? chon + 1 : 0; //xuong
//        }else if(nut == 13){ // ENTER
//            return chon;
//        }
//    }
//}
void veFormSua(){
	SetColor(15, 9);
    gotoxy(SX+2, SY+3);  
	cout << "MA VT  : ";
    gotoxy(SX+2, SY+5);  
	cout << "TEN VT : ";
    gotoxy(SX+2, SY+7);  
	cout << "DVT    : ";
    gotoxy(SX+2, SY+9);  
	cout << "SL TON : ";
}

void veFormThem(){
	SetColor(15, 9);
	gotoxy(TX + 2, TY + 3);
	cout << "MA VT  : ";
	gotoxy(TX + 2, TY + 5);
	cout << "TEN VT : ";
	gotoxy(TX + 2, TY + 7);
	cout << "DVT    : ";
	gotoxy(TX + 2, TY + 9);
	cout << "SL TON : ";
}

void veLayOutVT(){
    system("cls");
    drawBox(LX, LY, LW, LH); 
    drawBox(TX, TY, TW, TH); 
    drawBox(SX, SY, SW, SH); 
    veTitle(LX, LY, LW, "DANH SACH VAT TU"); 
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3); cout << "TIM KIEM: ";
    drawBox(LX + 12, LY + 2, 40, 1); 
    gotoxy(LX + 1, LY + 5);
    printf(" %-4s%c %-11s%c %-40s%c %-8s%c %-5s",
           "STT",(char)179,"MA VT",(char)179,
           "TEN VAT TU",(char)179,"DVT",(char)179,"SL TON");
    gotoxy(LX, LY + 6); 
    cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    veTitle(TX, TY, TW, "THEM MOI");
    veFormThem();
    veTitle(SX, SY, SW, "CHINH SUA");
    veFormSua();
    SetColor(15, 0);
    gotoxy(1, GY); 
    cout <<"F2: THEM | F3: SUA | DEL: XOA | F4: IN DS | ESC: THOAT | MUI TEN: DI CHUYEN";
}

void veDongVatTu(int row, VATTU &vt, bool highlight, int stt){
    if(highlight) SetColor(15, 11);
    else SetColor(15, 9);
    gotoxy(LX + 1, DATA_Y0 + row);
    printf(" %-4d%c %-11s%c %-40s%c %-8s%c %-5d",
           stt, (char)179, vt.MAVT, (char)179,
           vt.TENVT, (char)179, vt.DVT, (char)179, vt.SLTON);
}

bool chuaKyTu(const char* chuoi, const char* keyword){
    if(strlen(keyword) == 0) return true; // keyword rong thi khop het
    
    int lenC = strlen(chuoi);
    int lenK = strlen(keyword);
    
    for(int i = 0; i <= lenC - lenK; i++){
        // So sanh khong phan biet hoa thuong
        if(_strnicmp(chuoi + i, keyword, lenK) == 0){
            return true;
        }
    }
    return false;
}

int locVaVeDanhSachVT(PTRVATTU* mangPhu, int n, char* keyword, int viTriBang, VATTU* &vtDangChon){
    vtDangChon = NULL;
    int count = 0;
    for(int i = 0; i < n; i++){
        bool khop = (strlen(keyword) == 0) || chuaKyTu(mangPhu[i]->data.TENVT, keyword) || chuaKyTu(mangPhu[i]->data.MAVT, keyword);
        if(khop){
            if(count < PAGE_SZ){
                veDongVatTu(count, mangPhu[i]->data, count == viTriBang, count + 1);
                if(count == viTriBang)
                    vtDangChon = &mangPhu[i]->data;
                count++;
            }else{
            	count++;
			}
        }
    }
    SetColor(15, 9);
    for(int i = count; i < PAGE_SZ; i++){
        gotoxy(LX + 1, DATA_Y0 + i);
        for(int j = 0; j < LW; j++) cout << " ";
    }
    if(count == 0){
        SetColor(15, 12);
        gotoxy(LX + 18, DATA_Y0 + 4); cout << "KHONG TIM THAY VAT TU PHU HOP";
    }
    return count;
}

void capNhatMang(PTRVATTU root, PTRVATTU* &mangPhu, int &n){
    if(mangPhu != NULL) {
        delete[] mangPhu;
        mangPhu = NULL;
    }
    n = 0;
    int soLuong = DemSoVatTu(root);
    if (soLuong == 0) return; 

    mangPhu = new PTRVATTU[soLuong];
    ChuyenCaySangMang(root, mangPhu, n);
    SapXepMangTheoTen(mangPhu, n);
}
void infoVT(VATTU* vt) {
    SetColor(15, 9);
    if(vt == NULL){
        gotoxy(SX + 11, SY + 3); printf("%-20s", " ");
        gotoxy(SX + 11, SY + 5); printf("%-20s", " ");
        gotoxy(SX + 11, SY + 7); printf("%-20s", " ");
        gotoxy(SX + 11, SY + 9); printf("%-20s", " ");
        return;
    }
    gotoxy(SX + 11, SY + 3); printf("%-20s", vt->MAVT);
    gotoxy(SX + 11, SY + 5); printf("%-21.21s", vt->TENVT); 
    gotoxy(SX + 11, SY + 7); printf("%-20s", vt->DVT);
    gotoxy(SX + 11, SY + 9); printf("%-20d", vt->SLTON);
}

bool XuLyThemVT(PTRVATTU &root, PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang){
    bool coThemMoi = false;
    
    while(true){
        VATTU vtMoi;
        vtMoi.MAVT[0] = '\0';
        vtMoi.TENVT[0] = '\0';
        vtMoi.DVT[0] = '\0';
        vtMoi.SLTON = 0;
        
        SetColor(15, 0);
        for(int i = 3; i <= 9; i += 2){
            gotoxy(TX + 11, TY + i);
            printf("%-20s", " ");
        }
        // Ve nut XAC NHAN
        SetColor(15, 0);
        gotoxy(TX + 11, TY + 11);
        printf("  [ XAC NHAN ]  ");
        
        int field = 0;
        
        while(true){
            // --- Highlight cac field ---
            SetColor(15, 0);
            for(int i = 3; i <= 9; i += 2){
                int f = (i - 3) / 2;
                gotoxy(TX + 11, TY + i);
                if(f == 0){
				    printf("%-20s", vtMoi.MAVT);
					if(TimKiemVatTu(root, vtMoi.MAVT) != NULL){
	                    SetColor(15, 12);
	                    gotoxy(TX + 2, TY + 12); cout << "Loi: Ma VT da ton tai";
	                    SetColor(15, 0);
	                }
	                else{
	                	gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
					}
				}
                else if(f == 1) printf("%-20s", vtMoi.TENVT);
                else if(f == 2) printf("%-20s", vtMoi.DVT);
                else if(f == 3) printf("%-20d", vtMoi.SLTON);
            }
            
            // --- Highlight nut XAC NHAN (field == 4) ---
            if(field == 4) SetColor(0, 10); // chu den, nen xanh la
            else           SetColor(15, 0);
            gotoxy(TX + 11, TY + 11);
            printf("  [ XAC NHAN ]  ");
            SetColor(15, 0);
            
            // --- Cursor ---
            if(field == 4){
			    hideCursor();
			}
			else{
			    int cursorX;
			    int cursorY = TY + 3 + field * 2;
			    if(field == 0)      cursorX = TX + 11 + strlen(vtMoi.MAVT);
			    else if(field == 1) cursorX = TX + 11 + strlen(vtMoi.TENVT);
			    else if(field == 2) cursorX = TX + 11 + strlen(vtMoi.DVT);
			    else if(field == 3){
			        char tmp[20];
			        sprintf(tmp, "%d", vtMoi.SLTON);
			        cursorX = TX + 11 + strlen(tmp);
			    }
			    gotoxy(cursorX, cursorY);
			    showCursor();
			}
			
			char nut = _getch();           
            // --- Mui ten ---
            if(nut == 224 || nut == -32 || nut == 0){
                nut = _getch();
                if(nut == 72)      // len
                    field = (field > 0) ? field - 1 : 4;
                else if(nut == 80) // xuong
                    field = (field < 4) ? field + 1 : 0;
                continue;
            }
            
            // --- ESC ---
            if(nut == 27){
            	// xoa vung nhap
                SetColor(15, 0);
                for(int i = 3; i <= 9; i += 2){
			        gotoxy(TX + 11, TY + i);
			        printf("%-20s", " ");
			    }
			    // Xoa nut XAC NHA
                gotoxy(TX + 11, TY + 11);
                printf("%-18s", " ");
                hideCursor();
                return coThemMoi;
            }
            
            // --- Backspace ---
            if(nut == 8){
                if(field == 0){      int l = strlen(vtMoi.MAVT);   if(l > 0) vtMoi.MAVT[l-1]  = '\0'; }
                else if(field == 1){ int l = strlen(vtMoi.TENVT); if(l > 0) vtMoi.TENVT[l-1] = '\0'; }
                else if(field == 2){ int l = strlen(vtMoi.DVT);   if(l > 0) vtMoi.DVT[l-1]   = '\0'; }
                else if(field == 3 && vtMoi.SLTON > 0) vtMoi.SLTON /= 10;
                continue;
            }
            
            // --- Enter ---
            if(nut == 13){
                if(field != 4){ 
                	// di xuong
                    field = (field < 4) ? field + 1 : 4;
                    continue;
                }
                
                // Xoa khoang trang truoc khi validate
			    int l1 = strlen(vtMoi.TENVT);
			    while(l1 > 0 && vtMoi.TENVT[l1-1] == ' ') vtMoi.TENVT[--l1] = '\0';
			    int l2 = strlen(vtMoi.DVT);
			    while(l2 > 0 && vtMoi.DVT[l2-1] == ' ') vtMoi.DVT[--l2] = '\0';
                
                // nut XAC NHAN: validate + luu
                if(strlen(vtMoi.MAVT) == 0){
                    field = 0;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); cout << "Loi: Chua nhap Ma VT  ";
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(TimKiemVatTu(root, vtMoi.MAVT) != NULL){
                    field = 0;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); cout << "Loi: Ma VT da ton tai";
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(strlen(vtMoi.TENVT) == 0){
                    field = 1;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); cout << "Loi: Chua nhap Ten VT ";
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(strlen(vtMoi.DVT) == 0){
                    field = 2;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); cout << "Loi: Chua nhap DVT    ";
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                
                // Luu
                ThemNodeVaoCay(root, vtMoi);
                coThemMoi = true;
                searchStr[0] = '\0';
                gotoxy(SEARCH_X, SEARCH_Y);
                SetColor(15, 0);
                printf("%-35s", "");
                capNhatMang(root, mangPhu, n);
                viTriBang = 0;
                VATTU* vtTam = NULL;
                locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
                SetColor(15, 11);
                gotoxy(TX + 2, TY + 12); cout << "=> THEM THANH CONG";
                Sleep(800);
                gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                hideCursor();
                break;
            }
            
            // --- Ky tu cho field 0, 1, 2 ---
            if(nut >= 32 && nut <= 126){
                if(field == 0){
                    int l = strlen(vtMoi.MAVT);
                    if(l < 9){
                        if(nut >= 'a' && nut <= 'z') nut -= 32;
                        if((nut >= 'A' && nut <= 'Z') || (nut >= '0' && nut <= '9') || nut == '-' || nut == '_'){
				            vtMoi.MAVT[l] = nut;
				            vtMoi.MAVT[l+1] = '\0';
				        }
                    }
                }
				else if(field == 1){
				    int l = strlen(vtMoi.TENVT);
				    if(l < 24){
				        if(nut == ' '){
				            // Khong cho khoang trang dau va 2 khoang trang lien tiep
				            if(l != 0 && vtMoi.TENVT[l-1] != ' '){
				                vtMoi.TENVT[l] = ' ';
				                vtMoi.TENVT[l+1] = '\0';
				            }
				        }
				        else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
				            // Viet hoa chu cai dau moi tu
				            if(l == 0 || vtMoi.TENVT[l-1] == ' '){
				                if(nut >= 'a' && nut <= 'z') nut -= 32;
				            } else {
				                if(nut >= 'A' && nut <= 'Z') nut += 32;
				            }
				            vtMoi.TENVT[l] = nut;
				            vtMoi.TENVT[l+1] = '\0';
				        }
				    }
				}
				else if(field == 2){
				    int l = strlen(vtMoi.DVT);
				    if(l < 9){
				        if(nut == ' '){
				            if(l != 0 && vtMoi.DVT[l-1] != ' '){
				                vtMoi.DVT[l] = ' ';
				                vtMoi.DVT[l+1] = '\0';
				            }
				        }
				        else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
				            if(l == 0 || vtMoi.DVT[l-1] == ' '){
				                if(nut >= 'a' && nut <= 'z') nut -= 32;
				            } else {
				                if(nut >= 'A' && nut <= 'Z') nut += 32;
				            }
				            vtMoi.DVT[l] = nut;
				            vtMoi.DVT[l+1] = '\0';
				        }
				    }
				}
                else if(field == 3 && nut >= '0' && nut <= '9'){ // chuyen so
			        if(vtMoi.SLTON < 999999999)
			            vtMoi.SLTON = vtMoi.SLTON * 10 + (nut - '0');
			    }
                continue;
            }
        }
    }
}

bool XuLyXoaVT(PTRVATTU &root, DS_NHANVIEN &dsnv, VATTU* &vtDangChon, PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang) {
    if(vtDangChon == NULL) return false;
    
    if(CheckVatTuDaLapHD(dsnv, vtDangChon->MAVT)){
        SetColor(15, 12); 
        gotoxy(LX + 2, GY - 1); 
        printf("LOI: [%s] da co trong Hoa Don, khong the xoa", vtDangChon->MAVT);
        char c = _getch();
        if(c == 0 || c == -32 || (unsigned char)c == 224) _getch();
        gotoxy(LX + 2, GY - 1); printf("%-70s", " "); 
        return false;
    }
    
    // Xoa dong cu
    gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
    
    // --- Hien YES/NO tren 1 dong ---
    int viTriChon = 0; // 0: YES, 1: NO
    while(true){
        SetColor(15, 12);
        gotoxy(LX + 2, GY - 1); 
        printf("Xac nhan xoa [%s]? ", vtDangChon->TENVT);
        
        // Nut YES
        if(viTriChon == 0) SetColor(0, 10);
        else               SetColor(15, 0);
        printf("  [ YES ]  ");
        
        // Nut NO
        if(viTriChon == 1) SetColor(0, 12);
        else               SetColor(15, 0);
        printf("  [ NO ]  ");
        
        SetColor(15, 0);
        hideCursor();
        
        char xn = _getch();
        
        // --- Mui ten ---
        if(xn == 224 || xn == -32 || xn == 0){
            xn = _getch();
            if(xn == 75 || xn == 72)      viTriChon = 0; // trai, len
            else if(xn == 77 || xn == 80) viTriChon = 1; // phai, xuong
            continue;
        }
        
        // --- ESC = huy ---
        if(xn == 27){
		    gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
		    SetColor(15, 12);
		    gotoxy(LX + 2, GY - 1); printf("Da huy xoa!");
		    Sleep(800);
		    gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
		    SetColor(15, 0);
		    return false;
		}
        
        // --- Enter ---
        if(xn == 13){
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            
            // NO = huy
            if(viTriChon == 1){
				gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
			    SetColor(15, 12);
			    gotoxy(LX + 2, GY - 1); printf("Da huy xoa!");
			    Sleep(800);
			    gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
			    SetColor(15, 0);
			    return false;
			}
            
            // YES = xoa
            bool thanhCong = false;
            char maXoa[11];
            strcpy(maXoa, vtDangChon->MAVT);
            XoaVatTu(root, maXoa, thanhCong);
            if(thanhCong){
                capNhatMang(root, mangPhu, n);
                if(viTriBang >= n && n > 0) viTriBang = n - 1;
                VATTU* vtTam = NULL;
                locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
                vtDangChon = vtTam;
                infoVT(vtTam);
                SetColor(15, 10);
                gotoxy(LX + 2, GY - 1); printf("=> DA XOA VAT TU THANH CONG");
                Sleep(1200);
                gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            }
            return thanhCong;
        }
    }
}

void XuLySuaVT(PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang, VATTU* vtDangChon){
    if(vtDangChon == NULL) return;
    
    // Hien thi du lieu hien tai
    SetColor(15, 0);
    gotoxy(SX + 11, SY + 3); printf("%-20s", vtDangChon->MAVT);
    gotoxy(SX + 11, SY + 5); printf("%-20s", vtDangChon->TENVT);
    gotoxy(SX + 11, SY + 7); printf("%-20s", vtDangChon->DVT);
    gotoxy(SX + 11, SY + 9); printf("%-20d", vtDangChon->SLTON);
    
    // Ve nut XAC NHAN
    SetColor(15, 0);
    gotoxy(SX + 11, SY + 11);
    printf("  [ XAC NHAN ]  ");
    
    // Copy du lieu cu vao bien tam de sua
    char tenMoi[50];  strcpy(tenMoi, vtDangChon->TENVT);
    char dvtMoi[20];  strcpy(dvtMoi, vtDangChon->DVT);
    
    // field 0: TENVT, field 1: DVT, field 2: nut XAC NHAN
    int field = 0;
    
    while(true){
        // --- Highlight ---
        // MAVT và SLTON khong sua
        SetColor(15, 0);
        gotoxy(SX + 11, SY + 3); printf("%-20s", vtDangChon->MAVT);
        gotoxy(SX + 11, SY + 9); printf("%-20d", vtDangChon->SLTON);

        gotoxy(SX + 11, SY + 5); printf("%-20s", tenMoi);
        gotoxy(SX + 11, SY + 7); printf("%-20s", dvtMoi);

        // Nut XAC NHAN
        if(field == 2) SetColor(0, 10);
        else           SetColor(15, 0);
        gotoxy(SX + 11, SY + 11);
        printf("  [ XAC NHAN ]  ");
        SetColor(15, 0);
        
        // --- Cursor ---
        if(field == 2){
            hideCursor();
        }
        else{
            int cursorX;
            int cursorY;
            if(field == 0){ cursorX = SX + 11 + strlen(tenMoi); cursorY = SY + 5; }
            else           { cursorX = SX + 11 + strlen(dvtMoi); cursorY = SY + 7; }
            gotoxy(cursorX, cursorY);
            showCursor();
        }
        
        char nut = _getch();
        
        // --- Mui ten ---
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
            if(nut == 72)      // ?
                field = (field > 0) ? field - 1 : 2;
            else if(nut == 80) // ?
                field = (field < 2) ? field + 1 : 0;
            continue;
        }
        
        // --- ESC ---
        if(nut == 27){
            SetColor(15, 0);
            gotoxy(SX + 11, SY + 11); printf("%-18s", " ");
            hideCursor();
            return;
        }
        
        // --- Backspace ---
        if(nut == 8){
            if(field == 0){ int l = strlen(tenMoi); if(l > 0) tenMoi[l-1] = '\0'; }
            else if(field == 1){ int l = strlen(dvtMoi); if(l > 0) dvtMoi[l-1] = '\0'; }
            continue;
        }
        
        // --- Enter ---
        if(nut == 13){
            if(field != 2){
                field = (field < 2) ? field + 1 : 2;
                continue;
            }
            
            // xoa khoang trang truoc khi luu
            int l1 = strlen(tenMoi);
            while(l1 > 0 && tenMoi[l1-1] == ' ') tenMoi[--l1] = '\0';
            int l2 = strlen(dvtMoi);
            while(l2 > 0 && dvtMoi[l2-1] == ' ') dvtMoi[--l2] = '\0';
            
            // Validate
            if(strlen(tenMoi) == 0){
                field = 0;
                SetColor(15, 12);
                gotoxy(SX + 2, SY + 12); cout << "Loi: Chua nhap Ten VT ";
                Sleep(1500);
                gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
                continue;
            }
            if(strlen(dvtMoi) == 0){
                field = 1;
                SetColor(15, 12);
                gotoxy(SX + 2, SY + 12); cout << "Loi: Chua nhap DVT    ";
                Sleep(1500);
                gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
                continue;
            }
            
            // Luu
            strcpy(vtDangChon->TENVT, tenMoi);
            strcpy(vtDangChon->DVT, dvtMoi);
            VATTU* vtTam = NULL;
            locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
            infoVT(vtDangChon);
            SetColor(15, 10);
            gotoxy(SX + 2, SY + 12); cout << "=> SUA THANH CONG";
            Sleep(800);
            gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
            SetColor(15, 0);
            gotoxy(SX + 11, SY + 11); printf("%-18s", " ");
            hideCursor();
            return;
        }
        
        // --- Ky tu ---
        if(nut >= 32 && nut <= 126){
            if(field == 0){
                int l = strlen(tenMoi);
                if(l < 24){
                    if(nut == ' '){
                        if(l != 0 && tenMoi[l-1] != ' '){
                            tenMoi[l] = ' '; tenMoi[l+1] = '\0';
                        }
                    }
                    else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                        if(l == 0 || tenMoi[l-1] == ' '){
                            if(nut >= 'a' && nut <= 'z') nut -= 32;
                        } else {
                            if(nut >= 'A' && nut <= 'Z') nut += 32;
                        }
                        tenMoi[l] = nut; tenMoi[l+1] = '\0';
                    }
                }
            }
            else if(field == 1){
                int l = strlen(dvtMoi);
                if(l < 9){
                    if(nut == ' '){
                        if(l != 0 && dvtMoi[l-1] != ' '){
                            dvtMoi[l] = ' '; dvtMoi[l+1] = '\0';
                        }
                    }
                    else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                        if(l == 0 || dvtMoi[l-1] == ' '){
                            if(nut >= 'a' && nut <= 'z') nut -= 32;
                        } else {
                            if(nut >= 'A' && nut <= 'Z') nut += 32;
                        }
                        dvtMoi[l] = nut; dvtMoi[l+1] = '\0';
                    }
                }
            }
            continue;
        }
    }
}

// ==================== TAB IN DANH SACH VAT TU ====================
void GiaoDienInDSVatTu(PTRVATTU* mangPhu, int n) {
    const int TX2 = 0, TY2 = 0, TW2 = 118, TH2 = 27;
    const int DATA_Y = TY2 + 5;
    const int PAGE2  = 18;
    
    int trang = 0;
    int tongTrang = (n == 0) ? 1 : (n + PAGE2 - 1) / PAGE2;
    char canhBao[60] = "";

    while (true) {
	    // ===== CH? V? L?I KHI C?N =====
	    system("cls");
	    drawBox(TX2, TY2, TW2, TH2);
	
	    SetColor(15, 12);
	    int tieuDeX = TX2 + (TW2 - 30) / 2;
	    gotoxy(tieuDeX, TY2 + 1);
	    cout << "[ DANH SACH VAT TU TON KHO ]";
	
	    SetColor(15, 8);
	    gotoxy(TX2 + 2, TY2 + 2);
	    printf("Tong: %d vat tu", n);
	
	    char strTrang[30];
	    sprintf(strTrang, "Trang %d / %d", trang + 1, tongTrang);
	    gotoxy(TX2 + TW2 - (int)strlen(strTrang), TY2 + 2);
	    cout << strTrang;
	
	    SetColor(15, 12);
	    gotoxy(TX2 + 1, TY2 + 3);
	    printf(" %-4s %c %-12s %c %-45s %c %-10s %c %-8s",
	           "STT",       (char)179,
	           "MA VAT TU", (char)179,
	           "TEN VAT TU",(char)179,
	           "DVT",       (char)179,
	           "SL TON");
	
	    gotoxy(TX2, TY2 + 4);
	    cout << (char)195;
	    for (int i = 0; i < TW2; i++) cout << (char)196;
	    cout << (char)180;
	
	    int batDau = trang * PAGE2;
	    int ketThuc = batDau + PAGE2;
	    if (ketThuc > n) ketThuc = n;
	
	    for (int i = batDau; i < ketThuc; i++) {
	        int row = i - batDau;
	        SetColor(15, 9);
	        gotoxy(TX2 + 1, DATA_Y + row);
	        printf(" %-4d %c %-12s %c %-45s %c %-10s %c %-8d",
	               i + 1,                   (char)179,
	               mangPhu[i]->data.MAVT,   (char)179,
	               mangPhu[i]->data.TENVT,  (char)179,
	               mangPhu[i]->data.DVT,    (char)179,
	               mangPhu[i]->data.SLTON);
	    }
	
	    SetColor(15, 9);
	    for (int i = ketThuc - batDau; i < PAGE2; i++) {
	        gotoxy(TX2 + 1, DATA_Y + i);
	        printf("%-118s", " ");
	    }
	
	    SetColor(15, 12);
	    gotoxy(TX2, TY2 + TH2 - 1);
	    cout << (char)195;
	    for (int i = 0; i < TW2; i++) cout << (char)196;
	    cout << (char)180;
	
	    int tongSL = 0;
	    for (int i = batDau; i < ketThuc; i++)
	        tongSL += mangPhu[i]->data.SLTON;
	
	    SetColor(15, 8);
	    gotoxy(TX2 + 2, TY2 + TH2);
	    printf("Tong SL ton (trang nay): %d", tongSL);
	
	    // Xoa vung canh bao
	    gotoxy(TX2 + 45, TY2 + TH2);
	    printf("%-50s", " ");
	
	    SetColor(9, 15);
	    gotoxy(0, GY);
	    printf("%-140s", " ");
	    gotoxy(1, GY);
	    cout << " [<] Trang truoc  [>] Trang sau  [ESC] Quay lai";
	    SetColor(15, 9);
	
	    // ===== V?NG L?P Ð?C PHÍM - KHÔNG V? L?I =====
	    while (true) {
	        hideCursor();
	        char nut = _getch();
	
	        if (nut == 27) return; // ESC thoat
	
	        if (nut == 224 || nut == -32 || nut == 0) {
	            nut = _getch();
	            if (nut == 75) { // mui ten TRAI
	                if (trang > 0) {
	                    trang--;
	                    break; // thoat vong doc phim -> ve lai trang moi
	                } else {
	                    // CHI IN CANH BAO TAI CHO, KHONG VE LAI
					SetColor(15, 12);
					char tb[] = "  Da o trang DAU, khong the tiep tuc!  ";
					int tbX = (140 - (int)strlen(tb)) / 2;
					gotoxy(tbX, TY2 + TH2-1);
					printf("%s", tb);
					Sleep(1500);
					gotoxy(tbX, TY2 + TH2-1);
					printf("%-50s", " ");
	                }
	            } else if (nut == 77) { // mui ten PHAI
	                if (trang < tongTrang - 1) {
	                    trang++;
	                    break; // thoat vong doc phim -> ve lai trang moi
	                } else {
	                    // CHI IN CANH BAO TAI CHO, KHONG VE LAI
					SetColor(15, 12);
					char tb[] = "  Da o trang CUOI, khong the tiep tuc!  ";
					int tbX = (140 - (int)strlen(tb)) / 2;
					gotoxy(tbX, TY2 + TH2-1);
					printf("%s", tb);
					Sleep(1500);
					gotoxy(tbX, TY2 + TH2-1);
					printf("%-50s", " ");
	                }
	            }
	        } else if (nut == ',') {
	            if (trang > 0) { trang--; break; }
	            else {
					SetColor(15, 12);
					char tb[] = "  Da o trang DAU, khong the tiep tuc!  ";
					int tbX = (140 - (int)strlen(tb)) / 2;
					gotoxy(tbX, TY2 + TH2-1);
					printf("%s", tb);
					Sleep(1500);
					gotoxy(tbX, TY2 + TH2-1);
					printf("%-50s", " ");
	            }
	        } else if (nut == '.') {
	            if (trang < tongTrang - 1) { trang++; break; }
	            else {
					SetColor(15, 12);
					char tb[] = "  Da o trang CUOI, khong the tiep tuc!  ";
					int tbX = (140 - (int)strlen(tb)) / 2;
					gotoxy(tbX, TY2 + TH2-1);
					printf("%s", tb);
					Sleep(1500);
					gotoxy(tbX, TY2 + TH2-1);
					printf("%-50s", " ");	
	            }
	        }
	        // phim khac: tiep tuc doc, khong lam gi
	    }
	}
}

void GiaoDienVatTu(PTRVATTU &root, DS_NHANVIEN &dsnv){
    int n = 0;
    PTRVATTU* mangPhu = NULL; 
    
    capNhatMang(root, mangPhu, n); 
    veLayOutVT();
    
    int viTriBang = 0;  
    char searchStr[50] = "";
    int status = 0; 
    while(true){
        VATTU* vtDangChon = NULL;
        int soLuongTimThay = locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtDangChon);
        infoVT(vtDangChon);
		//in chuoi tim kiem
        SetColor(15, 0); 
        gotoxy(SEARCH_X, SEARCH_Y); printf("%-35s", searchStr); 
		hideCursor();
        char nut = _getch();
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
            if(nut == 72) // LEN
                viTriBang = (viTriBang > 0) ? viTriBang - 1 : (soLuongTimThay > 0 ? soLuongTimThay - 1 : 0);
            else if(nut == 80) // XUONG
                viTriBang = (viTriBang < soLuongTimThay - 1) ? viTriBang + 1 : 0;
            else if(nut == 60){ //F2-THEM
				XuLyThemVT(root, mangPhu, n, searchStr, viTriBang);
    		}
            else if(nut == 61){ // F3-SUA
				XuLySuaVT(mangPhu, n, searchStr, viTriBang, vtDangChon);
			}
            else if(nut == 83){  // DEL-XOA
				if(vtDangChon != NULL){
        			XuLyXoaVT(root, dsnv, vtDangChon, mangPhu, n, searchStr, viTriBang);
				}
			}
			else if(nut == 62){ // F4 - IN  <-- THEM DONG NAY
        		GiaoDienInDSVatTu(mangPhu, n);
        		veLayOutVT();   // ve lai layout chinh sau khi thoat tab in
    		}
		}
        else if(nut == 27){
        	if(mangPhu != NULL)
            	delete[] mangPhu;
            return; 
        }
        else if(nut == 8){
            int len = strlen(searchStr);
            if(len > 0){
                searchStr[len - 1] = '\0';
                viTriBang = 0; 
            }
        }

        else if(nut >= 32 && nut <= 126){
            int len = strlen(searchStr);
            if(len < 35){ 
                searchStr[len] = (char)nut;
                searchStr[len + 1] = '\0';
                viTriBang = 0;
            }
        }
    }
}
//----------------------------------
//HD
void veLayOutLapHD(NHANVIEN* nv){
    veTitle(LX, LY, LW, "LAP HOA DON");
    veTitle(TX, TY, TW, "THONG TIN HOA DON");
    veTitle(SX, SY, SW, "DANH SACH VAT TU");
    
    for(int i = 1; i < LH; i++){
        gotoxy(LX + 1, LY + i);
        for(int j = 0; j < LW - 1; j++) cout << " ";
    }
    for(int i = 1; i < TH; i++){
        gotoxy(TX + 1, TY + i);
        for(int j = 0; j < TW - 1; j++) cout << " ";
    }
    for(int i = 1; i < SH; i++){
        gotoxy(SX + 1, SY + i);
        for(int j = 0; j < SW - 1; j++) cout << " ";
    }
    
    SetColor(15, 9);
    gotoxy(LX + 1, LY + 3);
    printf(" %-4s%c %-10s%c %-20s%c %-4s%c %-9s%c %-4s%c %-9s", "STT",(char)179, "MA VT",(char)179,"TEN VAT TU",(char)179,
           "SL",(char)179,"DON GIA",(char)179, "VAT",(char)179, "TRI GIA");
    gotoxy(LX, LY + 4);
    cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    
    SetColor(15, 9);
    gotoxy(TX + 2, TY + 3);  cout << "SO HD  :";
    gotoxy(TX + 2, TY + 5);  cout << "NGAY   :";
    gotoxy(TX + 2, TY + 7);  cout << "LOAI   :";
//    gotoxy(TX + 2, TY + 9);  cout << "NV LAP :";
   
//    if(nv != NULL){
//        SetColor(15, 0);
//        gotoxy(TX + 11, TY + 9);
//        printf("%-20s", nv->TEN);
//    }
    gotoxy(1, GY); printf("%-100s", " ");
    SetColor(15, 0);
    gotoxy(1, GY);
    cout << "F2: THEM VT | DEL: XOA VT | F10: LUU HD | ESC: HUY";
}

//void GiaoDienLapHD(DS_NHANVIEN &dsnv, PTRVATTU &root, NHANVIEN* nv){
//    veLayOutLapHD(nv);
//    
//    char sohd[21] = "";
//    date ngaylap = {0, 0, 0};
//    char loai = '\0';
//    DS_CT_HOADON dsct;
//    dsct.soluong = 0;
//    float trigiaHD = 0;
//    
//    while(true){
//        gotoxy(TX + 11, TY + 3);
//        sohd[0] = '\0';
//        NhapMa(sohd, 20);
//        if(strlen(sohd) == 0) return; 
//        if(KiemTraTrungHD(dsnv, sohd)){
//            SetColor(15, 12);
//            gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: So HD da ton tai!");
//            Sleep(1500);
//            gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
//            gotoxy(TX + 11, TY + 3); printf("%-20s", " ");
//        } else break;
//    }
//    SetColor(15, 0);
//    gotoxy(TX + 11, TY + 3); printf("%-20s", sohd);
//    
//    // nhap ngay
//    while(true){
//        gotoxy(TX + 11, TY + 5);
//        SetColor(15, 0);
//        printf("%-20s", " ");
//        gotoxy(TX + 11, TY + 5);
//        showCursor();
//        ngaylap.day = NhapSoNguyen();
//        if(ngaylap.day == -1) return; // ESC
//        cout << "/";
//        ngaylap.month = NhapSoNguyen();
//        if(ngaylap.month == -1) return;
//        cout << "/";
//        ngaylap.year = NhapSoNguyen();
//        if(ngaylap.year == -1) return;
//        hideCursor();
//        if(KiemTraNgay(ngaylap.day, ngaylap.month, ngaylap.year)) break;
//        SetColor(15, 12);
//        gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: Ngay khong hop le!");
//        Sleep(1500);
//        gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
//    }
//    
//    // 
//    gotoxy(TX + 11, TY + 7);
//    SetColor(15, 0);
//    loai = NhapLoaiHoaDon();
//    if(loai == '\0') return; // ESC
//    gotoxy(TX + 11, TY + 7); printf("%c", loai);
//    
//    //them xoa vt
//    int vtChon = 0;
//    VATTU* vtDangChon = NULL;
//    int soLuongVT = 0;
//    PTRVATTU* mangVT = NULL;
//    capNhatMang(root, mangVT, soLuongVT);
//    
//    while(true){
//        // 
//        veDanhSachCT(dsct, root);
//        // up tgia
//        SetColor(15, 9);
//        gotoxy(TX + 11, TY + 11); printf("%-15.0f", trigiaHD);
//        // Ve ds ben phai duoi
//        VATTU* vtTam = NULL;
//        locVaVeDanhSachVT(mangVT, soLuongVT, (char*)"", vtChon, vtTam);
//        vtDangChon = vtTam;
//        
//        char nut = _getch();
//        if(nut == 224 || nut == -32 || nut == 0){
//            nut = _getch();
//            if(nut == 72) vtChon = (vtChon > 0) ? vtChon - 1 : soLuongVT - 1; // LEN
//            else if(nut == 80) vtChon = (vtChon < soLuongVT - 1) ? vtChon + 1 : 0; // XUONG
//            else if(nut == 60){ // F2 - Them vt dang chon
//                if(vtDangChon != NULL && dsct.soluong < 20)
//                    NhapCTHoaDon(dsct, loai, root, trigiaHD, vtDangChon);
//            }
//            else if(nut == 83){ // DEL - xoa ct
//                if(dsct.soluong > 0)
//                    XoaCTTrongHD(dsct, loai, root, trigiaHD);
//            }
//            else if(nut == 68){ // F10 - Luu HD
//                if(dsct.soluong == 0){
//                    SetColor(15, 12);
//                    gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: Hoa don trong, khong the luu!");
//                    Sleep(1500);
//                    gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
//                } else {
//                    // Luu HD vào NV
//                    PTRHOADON hd = new NodeHOADON;
//                    strcpy(hd->data.SOHD, sohd);
//                    hd->data.ngaylap = ngaylap;
//                    hd->data.loai = loai;
//                    hd->data.trigiaHD = trigiaHD;
//                    hd->data.dscthd = dsct;
//                    hd->next = NULL;
//                    //them vao cuoi dshd
//                    if(nv->dshd == NULL) nv->dshd = hd;
//                    else{
//                        PTRHOADON tail = nv->dshd;
//                        while(tail->next != NULL) tail = tail->next;
//                        tail->next = hd;
//                    }
//                    SetColor(15, 10);
//                    gotoxy(LX + 2, GY - 1); printf("=> LAP HOA DON THANH CONG!");
//                    Sleep(1000);
//                    delete[] mangVT;
//                    return;
//                }
//            }
//        }
//        else if(nut == 27){ // ESC - Huy hd
//            for(int i = 0; i < dsct.soluong; i++){
//                PTRVATTU node = TimKiemVatTu(root, dsct.ds[i].MAVT);
//                if(node != NULL){
//                    if(loai == 'X') node->data.SLTON += dsct.ds[i].SOLUONG;
//                    else node->data.SLTON -= dsct.ds[i].SOLUONG;
//                }
//            }
//            delete[] mangVT;
//            return;
//        }
//        else if(nut == 13){ 
//            if(vtDangChon != NULL && dsct.soluong < 20)
//                NhapCTHoaDon(dsct, loai, root, trigiaHD, vtDangChon);
//        }
//    }
//}
//--------------------------------------------*******************************************************
//Nhan vien

void veFormThemNV(){
	SetColor(15, 9);
	gotoxy(TX + 2, TY + 3);
	cout << "MA NV  : ";
	gotoxy(TX + 2, TY + 5);
	cout << "HO     : ";
	gotoxy(TX + 2, TY + 7);
	cout << "TEN NV : ";
	gotoxy(TX + 2, TY + 9);
	cout << "PHAI   :";
}

void veFormSuaNV(){
	SetColor(15, 9);
	gotoxy(SX + 2, SY + 3);
	cout << "MA NV  : ";
	gotoxy(SX + 2, SY + 5);
	cout << "HO     : ";
	gotoxy(SX + 2, SY + 7);
	cout << "TEN NV : ";
	gotoxy(SX + 2, SY + 9);
	cout << "PHAI   :";
}
void veLayOutNV(){
    system("cls");
    drawBox(LX, LY, LW, LH); 
    drawBox(TX, TY, TW, TH); 
    drawBox(SX, SY, SW, SH); 
    veTitle(LX, LY, LW, "DANH SACH NHAN VIEN"); 
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3); cout << "TIM KIEM: ";
    drawBox(LX + 12, LY + 2, 40, 1); 
    gotoxy(LX + 1, LY + 5);
    printf(" %-4s%c %-11s%c %-30s%c %-15s%c %-5s",
           "STT",(char)179,"MA NV",(char)179,
           "HO",(char)179,"TEN NV", (char)179, "PHAI");
    gotoxy(LX, LY + 6); 
    cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    veTitle(TX, TY, TW, "THEM MOI");
    veFormThemNV();
    veTitle(SX, SY, SW, "CHINH SUA");
    veFormSuaNV();
    SetColor(15, 0);
    gotoxy(1, GY); 
cout << "F2: THEM | F3: SUA | DEL: XOA | F4: IN DS | ESC: THOAT | ENTER: CHON NV LAP HOA DON";
}
void veDongNhanVien(int row, NHANVIEN* nv, bool highlight, int stt){
    if(highlight) SetColor(15, 11);
    else SetColor(15, 9);
    gotoxy(LX + 1, DATA_Y0 + row);
    printf(" %-4d%c %-11s%c %-30s%c %-15s%c %-5s",
           stt, (char)179, nv->MANV, (char)179,
           nv->HO, (char)179, nv->TEN, (char)179, nv->PHAI);
}
void infoNV(NHANVIEN* nv){
    SetColor(15, 9);
    if(nv == NULL){
        gotoxy(SX + 14, SY + 3); printf("%-18s", " ");
        gotoxy(SX + 14, SY + 5); printf("%-20s", " ");
        gotoxy(SX + 14, SY + 7); printf("%-18s", " ");
        gotoxy(SX + 14, SY + 9); printf("%-5s", " ");
        return;
    }
    gotoxy(SX + 11, SY + 3); printf("%-18s", nv->MANV);
    gotoxy(SX + 11, SY + 5); printf("%-20s", nv->HO);
    gotoxy(SX + 11, SY + 7); printf("%-18s", nv->TEN);
    gotoxy(SX + 11, SY + 9); printf("%-5s",  nv->PHAI);
}

int locVaVeDanhSachNV(DS_NHANVIEN &dsnv, char* keyword, int viTriBang, NHANVIEN* &nvDangChon){
    nvDangChon = NULL;
    int count = 0;
    
    int start = (viTriBang / PAGE_SZ) * PAGE_SZ;
    int end = start + PAGE_SZ;
    int dong = 0;
    
    for(int i = 0; i < dsnv.soluong; i++){
        bool khop = (strlen(keyword) == 0)
            || chuaKyTu(dsnv.ds[i]->MANV, keyword)
            || chuaKyTu(dsnv.ds[i]->HO, keyword)
            || chuaKyTu(dsnv.ds[i]->TEN, keyword);
            
        if(khop){
            if(count >= start && count < end){
                veDongNhanVien(dong, dsnv.ds[i], count == viTriBang, count + 1);
                if(count == viTriBang)
                    nvDangChon = dsnv.ds[i];
                dong++;
            }
            count++;
        }
    }
    
    SetColor(15, 9);
    for(int i = dong; i < PAGE_SZ; i++){
        gotoxy(LX + 1, DATA_Y0 + i);
        for(int j = 0; j < LW; j++) cout << " ";
    }
    if(count == 0){
        SetColor(15, 12);
        gotoxy(LX + 18, DATA_Y0 + 4); cout << "KHONG TIM THAY NHAN VIEN";
    }
    
    return count;
}

void XuLyThemNV(DS_NHANVIEN &dsnv, char* searchStr, int &viTriBang){
    if(dsnv.soluong >= MAX_NV){
        SetColor(15, 12);
        gotoxy(TX + 2, TY + 12); cout << "=> DANH SACH DA DAY!";
        Sleep(1500);
        gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
        return;
    }
    
    while(true){
        char ma[11]  = "";
        char ho[50]  = "";
        char ten[20] = "";
        char phai[5] = "Nam";
        int gioiTinh = 0; // 0: nam, 1: nu
        
        // Xoa vung nhap
        SetColor(15, 0);
        for(int i = 3; i <= 9; i += 2){
            gotoxy(TX + 12, TY + i);
            printf("%-20s", " ");
        }
        // Ve nut XAC NHAN
        gotoxy(TX + 12, TY + 11);
        printf("  [ XAC NHAN ]  ");
        
        int field = 0;
        
        while(true){
            // --- Highlight cac field ---
            SetColor(15, 0);
            for(int i = 3; i <= 9; i += 2){
                int f = (i - 3) / 2;
                gotoxy(TX + 12, TY + i);
                if(f == 0){
				    printf("%-20s", ma);
				    if(TimKiemNhanVien(dsnv, ma) != -1){
	                    SetColor(15, 12);
	                    gotoxy(TX + 2, TY + 12); printf("%-25s", "Loi: Ma NV da ton tai!");
	                    SetColor(15, 0);
	                }
	                else{
	                	gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
					}
	            }
                else if(f == 1) printf("%-20s", ho);
                else if(f == 2) printf("%-20s", ten);
                else if(f == 3){
				    if(gioiTinh == 0){ // mac dinh Nam
				        SetColor(12,15);
				        printf("[ Nam ]");
				        SetColor(15,0);
				        printf("   ");
				        printf("[ Nu ]");
				    }
				    else{
				        printf("[ Nam ]");
				        printf("   ");
				        SetColor(12,15);
				        printf("[ Nu ]");
				    }
				    SetColor(15,0);
				}
            }
            
            // --- Highlight nut XAC NHAN (field == 4) ---
            if(field == 4) SetColor(0, 10);
            else           SetColor(15, 0);
            gotoxy(TX + 12, TY + 11);
            printf("  [ XAC NHAN ]  ");
            SetColor(15, 0);
            
            // --- Cursor ---
            if(field == 4 || field == 3){
                hideCursor();
            }
            else{
                int cursorX;
                int cursorY = TY + 3 + field * 2;
                if(field == 0)      cursorX = TX + 12 + strlen(ma);
                else if(field == 1) cursorX = TX + 12 + strlen(ho);
                else if(field == 2) cursorX = TX + 12 + strlen(ten);
                else                cursorX = TX + 12 + strlen(phai);
                gotoxy(cursorX, cursorY);
                showCursor();
            }
            
            char nut = _getch();
            
            // --- Mui ten ---
            if(nut == 224 || nut == -32 || nut == 0){
                nut = _getch();
                if(field == 3){
                    if(nut == 75){ // trai
                        gioiTinh = 0;
                        strcpy(phai, "Nam");
                    }
                    else if(nut == 77){ // phai
                        gioiTinh = 1;
                        strcpy(phai, "Nu");
                    }
                    else if(nut == 72){ // len
			            field = 2;
			        }
			        else if(nut == 80){ // xuong
			            field = 4;
			        }
                    continue;
                }
                if(nut == 72)      field = (field > 0) ? field - 1 : 4; // len
                else if(nut == 80) field = (field < 4) ? field + 1 : 0; // xuong
                continue;
            }
            
            // --- ESC ---
            if(nut == 27){
                SetColor(15, 0);
                for(int i = 3; i <= 9; i += 2){
                    gotoxy(TX + 12, TY + i);
                    printf("%-20s", " ");
                }
                gotoxy(TX + 12, TY + 11); printf("%-18s", " ");
                hideCursor();
                return;
            }
            
            // --- Backspace ---
            if(nut == 8){
                if(field == 0){      int l = strlen(ma);   if(l > 0) ma[l-1]   = '\0'; }
                else if(field == 1){ int l = strlen(ho);   if(l > 0) ho[l-1]   = '\0'; }
                else if(field == 2){ int l = strlen(ten);  if(l > 0) ten[l-1]  = '\0'; }
                continue;
            }
            
            // --- Enter ---
            if(nut == 13){
                if(field != 4){
                    field = (field < 4) ? field + 1 : 4;
                    continue;
                }
                
                // Xoa khoang trang thua
                int l1 = strlen(ho);   while(l1 > 0 && ho[l1-1]   == ' ') ho[--l1]   = '\0';
                int l2 = strlen(ten);  while(l2 > 0 && ten[l2-1]  == ' ') ten[--l2]  = '\0';
                
                // Validate
                if(strlen(ma) == 0){
                    field = 0;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", "Loi: Chua nhap Ma NV!");
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(TimKiemNhanVien(dsnv, ma) != -1){
                    field = 0;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", "Loi: Ma NV da ton tai!");
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(strlen(ho) == 0){
                    field = 1;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", "Loi: Chua nhap Ho!");
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                if(strlen(ten) == 0){
                    field = 2;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", "Loi: Chua nhap Ten!");
                    Sleep(1500);
                    gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                    continue;
                }
                
                // Luu
                NHANVIEN* nvMoi = new NHANVIEN;
                strcpy(nvMoi->MANV, ma);
                strcpy(nvMoi->HO,   ho);
                strcpy(nvMoi->TEN,  ten);
                strcpy(nvMoi->PHAI, phai);
                nvMoi->dshd = NULL;
                ThemNhanVien(dsnv, nvMoi);
                
                searchStr[0] = '\0';
                gotoxy(SEARCH_X, SEARCH_Y);
                SetColor(15, 0);
                printf("%-35s", "");
                viTriBang = 0;
                NHANVIEN* nvTam = NULL;
                locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
                SetColor(15, 11);
                gotoxy(TX + 2, TY + 12); printf("=> THEM THANH CONG!");
                Sleep(800);
                gotoxy(TX + 2, TY + 12); printf("%-25s", " ");
                hideCursor();
                break;
            }
            
            // --- Ky tu ---
            if(nut >= 32 && nut <= 126){
                if(field == 0){ // MA
                    int l = strlen(ma); 
                    if(l < 10){
                        char c = nut;
                        if(c >= 'a' && c <= 'z') c -= 32;
                        if((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_'){
                            ma[l] = c; ma[l+1] = '\0';
                        }
                    }
                }
                else if(field == 1){ // HO
                    int l = strlen(ho);
                    if(l < 49){
                        if(nut == ' '){
                            if(l != 0 && ho[l-1] != ' '){ ho[l] = ' '; ho[l+1] = '\0'; }
                        }
                        else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                            if(l == 0 || ho[l-1] == ' '){ if(nut >= 'a' && nut <= 'z') nut -= 32; }
                            else                         { if(nut >= 'A' && nut <= 'Z') nut += 32; }
                            ho[l] = nut; ho[l+1] = '\0';
                        }
                    }
                }
                else if(field == 2){ // TEN
                    int l = strlen(ten);
                    if(l < 19){
                        if(nut == ' '){
                            if(l != 0 && ten[l-1] != ' '){ ten[l] = ' '; ten[l+1] = '\0'; }
                        }
                        else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                            if(l == 0 || ten[l-1] == ' '){ if(nut >= 'a' && nut <= 'z') nut -= 32; }
                            else                          { if(nut >= 'A' && nut <= 'Z') nut += 32; }
                            ten[l] = nut; ten[l+1] = '\0';
                        }
                    }
                }
                continue;
            }
        }
    }
}

void XuLySuaNV(DS_NHANVIEN &dsnv, char* searchStr, int &viTriBang, NHANVIEN* nvDangChon){
    if(nvDangChon == NULL) return;
    
    // Copy du lieu vao bien tam
    char hoMoi[50],  tenMoi[20], phaiMoi[5];
    strcpy(hoMoi,   nvDangChon->HO);
    strcpy(tenMoi,  nvDangChon->TEN);
    strcpy(phaiMoi, nvDangChon->PHAI);
    int gioiTinh = (_stricmp(phaiMoi, "Nu") == 0) ? 1 : 0;
    
    // Hien thi du lieu hien tai
    SetColor(15, 0);
    gotoxy(SX + 11, SY + 3); printf("%-20s", nvDangChon->MANV);
    gotoxy(SX + 11, SY + 5); printf("%-20s", hoMoi);
    gotoxy(SX + 11, SY + 7); printf("%-20s", tenMoi);
    gotoxy(SX + 11, SY + 9); printf("%-20s", phaiMoi);
    
    // Ve nut XAC NHAN
    gotoxy(SX + 11, SY + 11);
    printf("  [ XAC NHAN ]  ");
    
    // field 0: HO, field 1: TEN, field 2: PHAI, field 3: nút XAC NHAN
    int field = 0;
    
    while(true){
        // --- Highlight ---
        SetColor(15, 0);
        gotoxy(SX + 11, SY + 3); printf("%-20s", nvDangChon->MANV);// MANV (khong sua)
        gotoxy(SX + 11, SY + 5); printf("%-20s", hoMoi); // HO
        gotoxy(SX + 11, SY + 7); printf("%-20s", tenMoi);// TEN
        gotoxy(SX + 11, SY + 9);// PHAI: Nam/Nu 
        if(gioiTinh == 0){ 
			SetColor(12, 15); 
			printf("[ Nam ]"); 
			SetColor(15, 0); 
			printf("   [ Nu ]"); 
		}
        else{ 
			SetColor(15, 0);  
			printf("[ Nam ]");                  
			printf("   "); SetColor(12, 15); 
			printf("[ Nu ]"); 
		}
        SetColor(15, 0);
        
        // Nút XAC NHAN
        if(field == 3) SetColor(0, 10);
        else           SetColor(15, 0);
        gotoxy(SX + 11, SY + 11);
        printf("  [ XAC NHAN ]  ");
        SetColor(15, 0);
        
        // --- Cursor ---
        if(field == 2 || field == 3){
            hideCursor();
        }
        else{
            int cursorX, cursorY;
            if(field == 0){ cursorX = SX + 11 + strlen(hoMoi);  cursorY = SY + 5; }
            else           { cursorX = SX + 11 + strlen(tenMoi); cursorY = SY + 7; }
            gotoxy(cursorX, cursorY);
            showCursor();
        }
        
        char nut = _getch();
        
        // --- Mui ten ---
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
            if(field == 2){
                if(nut == 75){ gioiTinh = 0; strcpy(phaiMoi, "Nam"); } // trai
                else if(nut == 77){ gioiTinh = 1; strcpy(phaiMoi, "Nu"); }  // phai
                else if(nut == 72) field = 1; // len
                else if(nut == 80) field = 3; // xuong
            }
            else{
                if(nut == 72)      field = (field > 0) ? field - 1 : 3; // len
                else if(nut == 80) field = (field < 3) ? field + 1 : 0; // xuong
            }
            continue;
        }
        
        // --- ESC ---
        if(nut == 27){
            SetColor(15, 0);
            gotoxy(SX + 11, SY + 5); printf("%-20s", nvDangChon->HO);
            gotoxy(SX + 11, SY + 7); printf("%-20s", nvDangChon->TEN);
            gotoxy(SX + 11, SY + 9); printf("%-20s", nvDangChon->PHAI);
            gotoxy(SX + 11, SY + 11); printf("%-18s", " ");
            hideCursor();
            return;
        }
        
        // --- Backspace ---
        if(nut == 8){
            if(field == 0){ int l = strlen(hoMoi);  if(l > 0) hoMoi[l-1]  = '\0'; }
            else if(field == 1){ int l = strlen(tenMoi); if(l > 0) tenMoi[l-1] = '\0'; }
            continue;
        }
        
        // --- Enter ---
        if(nut == 13){
            if(field != 3){
                field = (field < 3) ? field + 1 : 3;
                continue;
            }
            
            // Xoa khoang trang  truoc khi luu
            int l1 = strlen(hoMoi);  while(l1 > 0 && hoMoi[l1-1]  == ' ') hoMoi[--l1]  = '\0';
            int l2 = strlen(tenMoi); while(l2 > 0 && tenMoi[l2-1] == ' ') tenMoi[--l2] = '\0';
            
            // Validate
            if(strlen(hoMoi) == 0){
                field = 0;
                SetColor(15, 12);
                gotoxy(SX + 2, SY + 12); printf("%-25s", "Loi: Chua nhap Ho!");
                Sleep(1500);
                gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
                continue;
            }
            if(strlen(tenMoi) == 0){
                field = 1;
                SetColor(15, 12);
                gotoxy(SX + 2, SY + 12); printf("%-25s", "Loi: Chua nhap Ten!");
                Sleep(1500);
                gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
                continue;
            }
            
            // Luu
            strcpy(nvDangChon->HO,   hoMoi);
            strcpy(nvDangChon->TEN,  tenMoi);
            strcpy(nvDangChon->PHAI, phaiMoi);
            SetColor(15, 0);
			gotoxy(SX + 11, SY + 9);
			printf("%-25s", " ");
            
            viTriBang = TimKiemNhanVien(dsnv, nvDangChon->MANV);
            NHANVIEN* nvTam = NULL;
            locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
            infoNV(nvTam);
            SetColor(15, 10);
            gotoxy(SX + 2, SY + 12); printf("=> SUA THANH CONG!");
            Sleep(800);
            gotoxy(SX + 2, SY + 12); printf("%-25s", " ");
            SetColor(15, 0);
            gotoxy(SX + 11, SY + 11); printf("%-18s", " ");
            hideCursor();
            return;
        }
        
        // --- Ky tu ---
        if(nut >= 32 && nut <= 126){
            if(field == 0){ // HO
                int l = strlen(hoMoi);
                if(l < 49){
                    if(nut == ' '){
                        if(l != 0 && hoMoi[l-1] != ' '){ hoMoi[l] = ' '; hoMoi[l+1] = '\0'; }
                    }
                    else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                        if(l == 0 || hoMoi[l-1] == ' '){ if(nut >= 'a' && nut <= 'z') nut -= 32; }
                        else                            { if(nut >= 'A' && nut <= 'Z') nut += 32; }
                        hoMoi[l] = nut; hoMoi[l+1] = '\0';
                    }
                }
            }
            else if(field == 1){ // TEN
                int l = strlen(tenMoi);
                if(l < 19){
                    if(nut == ' '){
                        if(l != 0 && tenMoi[l-1] != ' '){ tenMoi[l] = ' '; tenMoi[l+1] = '\0'; }
                    }
                    else if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z')){
                        if(l == 0 || tenMoi[l-1] == ' '){ if(nut >= 'a' && nut <= 'z') nut -= 32; }
                        else                             { if(nut >= 'A' && nut <= 'Z') nut += 32; }
                        tenMoi[l] = nut; tenMoi[l+1] = '\0';
                    }
                }
            }
            continue;
        }
    }
}

void XuLyXoaNV(DS_NHANVIEN &dsnv, NHANVIEN* nvDangChon, char* searchStr, int &viTriBang){
    if(nvDangChon == NULL) return;
    
    if(nvDangChon->dshd != NULL){
        SetColor(15, 12);
        gotoxy(LX + 2, GY - 1);
        printf("LOI: [%s] da lap Hoa Don, khong the xoa!", nvDangChon->MANV);
        char c = _getch();
        if(c == 0 || c == -32 || (unsigned char)c == 224) _getch();
        gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
        return;
    }
    
    // Xoa dong cu
    gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
    
    // --- Hien YES/NO trên 1 dòng ---
    int viTriChon = 0; // 0: YES, 1: NO
    while(true){
        SetColor(15, 12);
        gotoxy(LX + 2, GY - 1);
        printf("Xac nhan xoa [%s %s]? ", nvDangChon->HO, nvDangChon->TEN);
        
        // Nút YES
        if(viTriChon == 0) SetColor(0, 10);
        else               SetColor(15, 0);
        printf("  [ YES ]  ");
        
        // Nút NO
        if(viTriChon == 1) SetColor(0, 12);
        else               SetColor(15, 0);
        printf("  [ NO ]  ");
        
        SetColor(15, 0);
        hideCursor();
        
        char xn = _getch();
        
        // --- Mui ten ---
        if(xn == 224 || xn == -32 || xn == 0){
            xn = _getch();
            if(xn == 75 || xn == 72)      viTriChon = 0; // trai, len
            else if(xn == 77 || xn == 80) viTriChon = 1; // phai, xuong
            continue;
        }
        
        // --- ESC = huy ---
        if(xn == 27){
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            SetColor(15, 12);
            gotoxy(LX + 2, GY - 1); printf("Da huy xoa!");
            Sleep(800);
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            SetColor(15, 0);
            return;
        }
        
        // --- Enter ---
        if(xn == 13){
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            
            // NO: huy
            if(viTriChon == 1){
                SetColor(15, 12);
                gotoxy(LX + 2, GY - 1); printf("Da huy xoa!");
                Sleep(800);
                gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
                SetColor(15, 0);
                return;
            }
            
            // YES: xoa
            int viTri = TimKiemNhanVien(dsnv, nvDangChon->MANV);
            if(viTri == -1) return;
            
            delete dsnv.ds[viTri];
            for(int i = viTri; i < dsnv.soluong - 1; i++)
                dsnv.ds[i] = dsnv.ds[i + 1];
            dsnv.soluong--;
            
            if(viTriBang >= dsnv.soluong && dsnv.soluong > 0)
                viTriBang = dsnv.soluong - 1;
            else if(dsnv.soluong == 0)
                viTriBang = 0;
            
            NHANVIEN* nvTam = NULL;
            locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
            infoNV(nvTam);
            
            SetColor(15, 10);
            gotoxy(LX + 2, GY - 1); printf("=> XOA NHAN VIEN THANH CONG");
            Sleep(800);
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            return;
        }
    }
}

void GiaoDienInDSNhanVien(DS_NHANVIEN &dsnv) {
    const int TX2 = 0, TY2 = 0, TW2 = 118, TH2 = 27;
    const int DATA_Y = TY2 + 5;
    const int PAGE2  = 18;
    
    int trang = 0;
    int tongTrang = (dsnv.soluong == 0) ? 1 : (dsnv.soluong + PAGE2 - 1) / PAGE2;

    while (true) {
        system("cls");
        drawBox(TX2, TY2, TW2, TH2);

        SetColor(15, 12);
        int tieuDeX = TX2 + (TW2 - 30) / 2;
        gotoxy(tieuDeX, TY2 + 1);
        cout << "[ DANH SACH NHAN VIEN ]";

        SetColor(15, 8);
        gotoxy(TX2 + 2, TY2 + 2);
        printf("Tong: %d nhan vien", dsnv.soluong);

        char strTrang[30];
        sprintf(strTrang, "Trang %d / %d", trang + 1, tongTrang);
        gotoxy(TX2 + TW2 - (int)strlen(strTrang), TY2 + 2);
        cout << strTrang;

        SetColor(15, 12);
        gotoxy(TX2 + 1, TY2 + 3);
        printf(" %-4s %c %-12s %c %-35s %c %-18s %c %-5s",
               "STT",      (char)179,
               "MA NV",    (char)179,
               "HO",       (char)179,
               "TEN NV",   (char)179,
               "PHAI");

        gotoxy(TX2, TY2 + 4);
        cout << (char)195;
        for (int i = 0; i < TW2; i++) cout << (char)196;
        cout << (char)180;

        int batDau = trang * PAGE2;
        int ketThuc = batDau + PAGE2;
        if (ketThuc > dsnv.soluong) ketThuc = dsnv.soluong;

        for (int i = batDau; i < ketThuc; i++) {
            int row = i - batDau;
            SetColor(15, 9);
            gotoxy(TX2 + 1, DATA_Y + row);
            printf(" %-4d %c %-12s %c %-35s %c %-18s %c %-5s",
                   i + 1,                  (char)179,
                   dsnv.ds[i]->MANV,       (char)179,
                   dsnv.ds[i]->HO,         (char)179,
                   dsnv.ds[i]->TEN,        (char)179,
                   dsnv.ds[i]->PHAI);
        }

        SetColor(15, 9);
        for (int i = ketThuc - batDau; i < PAGE2; i++) {
            gotoxy(TX2 + 1, DATA_Y + i);
            printf("%-118s", " ");
        }

        SetColor(15, 12);
        gotoxy(TX2, TY2 + TH2 - 1);
        cout << (char)195;
        for (int i = 0; i < TW2; i++) cout << (char)196;
        cout << (char)180;

        SetColor(9, 15);
        gotoxy(0, GY);
        printf("%-140s", " ");
        gotoxy(1, GY);
        cout << " [<] Trang truoc  [>] Trang sau  [ESC] Quay lai";
        SetColor(15, 9);

        while (true) {
            hideCursor();
            char nut = _getch();

            if (nut == 27) return; // ESC thoat

            if (nut == 224 || nut == -32 || nut == 0) {
                nut = _getch();
                if (nut == 75) { // mui ten TRAI
                    if (trang > 0) {
                        trang--;
                        break;
                    } else {
                        SetColor(15, 12);
                        char tb[] = "  Da o trang DAU, khong the tiep tuc!  ";
                        int tbX = (140 - (int)strlen(tb)) / 2;
                        gotoxy(tbX, TY2 + TH2 - 1);
                        printf("%s", tb);
                        Sleep(1500);
                        gotoxy(tbX, TY2 + TH2 - 1);
                        printf("%-50s", " ");
                    }
                } else if (nut == 77) { // mui ten PHAI
                    if (trang < tongTrang - 1) {
                        trang++;
                        break;
                    } else {
                        SetColor(15, 12);
                        char tb[] = "  Da o trang CUOI, khong the tiep tuc!  ";
                        int tbX = (140 - (int)strlen(tb)) / 2;
                        gotoxy(tbX, TY2 + TH2 - 1);
                        printf("%s", tb);
                        Sleep(1500);
                        gotoxy(tbX, TY2 + TH2 - 1);
                        printf("%-50s", " ");
                    }
                }
            } else if (nut == ',') {
                if (trang > 0) { trang--; break; }
                else {
                    SetColor(15, 12);
                    char tb[] = "  Da o trang DAU, khong the tiep tuc!  ";
                    int tbX = (140 - (int)strlen(tb)) / 2;
                    gotoxy(tbX, TY2 + TH2 - 1);
                    printf("%s", tb);
                    Sleep(1500);
                    gotoxy(tbX, TY2 + TH2 - 1);
                    printf("%-50s", " ");
                }
            } else if (nut == '.') {
                if (trang < tongTrang - 1) { trang++; break; }
                else {
                    SetColor(15, 12);
                    char tb[] = "  Da o trang CUOI, khong the tiep tuc!  ";
                    int tbX = (140 - (int)strlen(tb)) / 2;
                    gotoxy(tbX, TY2 + TH2 - 1);
                    printf("%s", tb);
                    Sleep(1500);
                    gotoxy(tbX, TY2 + TH2 - 1);
                    printf("%-50s", " ");
                }
            }
        }
    }
}

void GiaoDienNV(DS_NHANVIEN &dsnv){
    veLayOutNV();
    
    int viTriBang = 0;  
    char searchStr[50] = "";
    
    while(true){
        NHANVIEN* nvDangChon = NULL;
        int soLuongTimThay = locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvDangChon);
        infoNV(nvDangChon);
        SetColor(15, 0); 
		gotoxy(SEARCH_X, SEARCH_Y); printf("%-35s", searchStr);
        gotoxy(SEARCH_X + strlen(searchStr), SEARCH_Y);
    	showCursor(); 
    	char nut = _getch();
    	hideCursor();
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
            if(nut == 72) // LEN
                viTriBang = (viTriBang > 0) ? viTriBang - 1 : (soLuongTimThay > 0 ? soLuongTimThay - 1 : 0);
            else if(nut == 80) // XUONG
                viTriBang = (viTriBang < soLuongTimThay - 1) ? viTriBang + 1 : 0;
            else if(nut == 60){ // F2
                XuLyThemNV(dsnv, searchStr, viTriBang);
			}
            else if(nut == 61){ // F3
                XuLySuaNV(dsnv, searchStr, viTriBang, nvDangChon);
            }
            else if(nut == 83){ // DEL
                if(nvDangChon != NULL)
                    XuLyXoaNV(dsnv, nvDangChon, searchStr, viTriBang);
            }
            else if(nut == 62){ // F4 - IN DS
    			GiaoDienInDSNhanVien(dsnv);
    				veLayOutNV(); // ve lai layout chinh sau khi thoat
			}
        }
        else if(nut == 27) return; // ESC 
        else if(nut == 8){
            int len = strlen(searchStr);
            if(len > 0){ searchStr[len-1] = '\0'; viTriBang = 0; }
        }
		else if(nut == 13){ // ENTER
//		    if(nvDangChon != NULL)
//		        GiaoDienLapHD(dsnv, root, nvDangChon);
//		        veLayOutNV(); // v? l?i sau khi thoát
//		        viTriBang = 0;
//		        searchStr[0] = '\0';
//		    }
		}
        else if(nut >= 32 && nut <= 126){
            int len = strlen(searchStr);
            if(len < 35){ searchStr[len] = nut; searchStr[len+1] = '\0'; viTriBang = 0; }
        }
    }
}

