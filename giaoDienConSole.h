#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string.h>
#include <stdio.h>
#include "XuLiVat_Tu.h"
#include "XuLiNhan_Vien.h"
#include "VATTU_undo.h"
#include "NHANVIEN_undo.h"
#include "HOADON_undo.h"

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
const int DATA_HD_Y0 = LY + 9;
const int PAGE_SZ = 15; 

//toa do tim kiem
const int SEARCH_X = 13;
const int SEARCH_Y = 3;

const int PAGE_VT = 9; // so dong hien thi trong o dsvt/LAP HD

const char* MENU_ITEMS[] = {"VAT TU", "NHAN VIEN & LAP HOA DON", "THONG KE", "THOAT"};
const int MENU_COUNT = 4;


HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);

//void gotoxy(int x, int y){
//    COORD c = {(SHORT)x, (SHORT)y};
//    SetConsoleCursorPosition(hCon, c);
//}
//
//void SetColor(int backgound_color, int text_color){
//    int color_code = backgound_color * 16 + text_color;
//    SetConsoleTextAttribute(hCon, color_code);
//}

void clearScr(){
    COORD topLeft = {0, 0};
    DWORD written;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hCon, &csbi);
    DWORD size = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hCon, ' ', size, topLeft, &written);
    FillConsoleOutputAttribute(hCon, csbi.wAttributes, size, topLeft, &written);
    SetConsoleCursorPosition(hCon, topLeft);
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
    cout <<"F2: THEM | F3: SUA | DEL: XOA | F4: IN DS | F5: UNDO | ESC: THOAT | MUI TEN: DI CHUYEN";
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

    int start = (viTriBang / PAGE_SZ) * PAGE_SZ;
    int end = start + PAGE_SZ;
    int dong = 0;

    for(int i = 0; i < n; i++){
        bool khop = (strlen(keyword) == 0)
            || chuaKyTu(mangPhu[i]->data.TENVT, keyword)
            || chuaKyTu(mangPhu[i]->data.MAVT, keyword);

        if(khop){
            if(count >= start && count < end){
                veDongVatTu(dong, mangPhu[i]->data, count == viTriBang, count + 1);

                if(count == viTriBang)
                    vtDangChon = &mangPhu[i]->data;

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
        gotoxy(LX + 18, DATA_Y0 + 4);
        cout << "KHONG TIM THAY VAT TU PHU HOP";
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

bool XuLyThemVT(PTRVATTU &root, PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang, Undo_Stack &undoStack){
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
                // undo
                UndoData u;
				
				u.type = THEM;
				u.data = vtMoi;
				
				undoStack.push(u);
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
				        else if(nut >= '0' && nut <= '9'){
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

bool XuLyXoaVT(PTRVATTU &root, DS_NHANVIEN &dsnv, VATTU* &vtDangChon, PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang, Undo_Stack &undoStack) {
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
			//undo  
			UndoData u;
		    u.type = XOA;
		    u.data = *vtDangChon;   
		    undoStack.push(u);
		    
            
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

void XuLySuaVT(PTRVATTU* &mangPhu, int &n, char* searchStr, int &viTriBang, VATTU* vtDangChon, Undo_Stack &undoStack){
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
        // MAVT v? SLTON khong sua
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
            //undo
            UndoData u;
		    u.type = SUA;
		    u.data = *vtDangChon;   
		    undoStack.push(u);
            // Luu
            char maDangSua[11];
            strcpy(maDangSua, vtDangChon->MAVT);
            
            strcpy(vtDangChon->TENVT, tenMoi);
            strcpy(vtDangChon->DVT, dvtMoi);
            SapXepMangTheoTen(mangPhu, n);
            searchStr[0] = '\0';
			viTriBang = 0;
			
			for(int i = 0; i < n; i++){
			    if(strcmp(mangPhu[i]->data.MAVT, maDangSua) == 0){
			        viTriBang = i;
			        break;
			    }
			}
			
			VATTU* vtTam = NULL;
			locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
			infoVT(vtTam);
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
                    else if(nut >= '0' && nut <= '9'){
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

void GiaoDienVatTu(PTRVATTU &root, DS_NHANVIEN &dsnv, Undo_Stack &undoStack){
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
				XuLyThemVT(root, mangPhu, n, searchStr, viTriBang, undoStack);
    		}
            else if(nut == 61){ // F3-SUA
				XuLySuaVT(mangPhu, n, searchStr, viTriBang, vtDangChon, undoStack);
			}
            else if(nut == 83){  // DEL-XOA
				if(vtDangChon != NULL){
        			XuLyXoaVT(root, dsnv, vtDangChon, mangPhu, n, searchStr, viTriBang, undoStack);
				}
			}
			else if(nut == 62){ // F4 - IN 
        		GiaoDienInDSVatTu(mangPhu, n);
        		veLayOutVT();   // ve lai layout chinh sau khi thoat tab in
    		}
    		else if(nut == 63) { // F5
			    if(!undoStack.empty()) {
			        UndoData data = undoStack.top();
			        undoStack.pop();
			
			        if(data.type == THEM) {
			            bool thanhCong = false;
			            char maXoa[11];
			            strcpy(maXoa, data.data.MAVT);  
			            XoaVatTu(root, maXoa, thanhCong);
			
			            if(thanhCong){
			                capNhatMang(root, mangPhu, n);
			                if(viTriBang >= n && n > 0) viTriBang = n - 1;
			                VATTU* vtTam = NULL;
			                locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
			                SetColor(15, 10);
			                gotoxy(LX + 2, GY - 1); printf("=> UNDO THEM THANH CONG");
			                Sleep(2000);
			                gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
			            }
			        }
			        else if(data.type == SUA) {
			            PTRVATTU node = TimKiemVatTu(root, data.data.MAVT);
			            if(node != NULL){
			                strcpy(node->data.TENVT, data.data.TENVT);
			                strcpy(node->data.DVT,   data.data.DVT);
			                capNhatMang(root, mangPhu, n);
			                VATTU* vtTam = NULL;
			                locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
			                infoVT(vtTam);
			                SetColor(15, 10);
			                gotoxy(LX + 2, GY - 1); printf("=> UNDO SUA THANH CONG");
			                Sleep(2000);
			                gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
			            }
			        }
			        else if(data.type == XOA) {
			        	// Undo xóa = thêm l?i v?t tu vào cây
					    ThemNodeVaoCay(root, data.data);
					    capNhatMang(root, mangPhu, n);
					    
					    // Tìm l?i v? trí c?a nó trong m?ng d? highlight
					    viTriBang = 0;
					    for(int i = 0; i < n; i++){
					        if(strcmp(mangPhu[i]->data.MAVT, data.data.MAVT) == 0){
					            viTriBang = i;
					            break;
					        }
					    }
					    
					    VATTU* vtTam = NULL;
					    locVaVeDanhSachVT(mangPhu, n, searchStr, viTriBang, vtTam);
					    infoVT(vtTam);
					    SetColor(15, 10);
					    gotoxy(LX + 2, GY - 1); printf("=> UNDO XOA THANH CONG");
					    Sleep(2000);
    					gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
					}
			    }
			    else {
			        SetColor(15, 12);
			        gotoxy(LX + 2, GY - 1); printf("Khong co gi de undo!");
			        Sleep(2000);
			        gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
			    }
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
//----------------------------------------------------------------------------------------------------------------------------------------------
//==========================================================================================================================================================
//********************************************
//HD
void veLayOutLapHD(){
    clearScr();
    
    drawBox(LX, LY, LW, LH);
    drawBox(TX, TY, TW, TH);
    drawBox(SX, SY, SW, SH);

    veTitle(LX, LY, LW, "LAP HOA DON");
    veTitle(TX, TY, TW, "THONG TIN HOA DON");
    veTitle(SX, SY, SW, "DANH SACH VAT TU");
    
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3);  printf("SO HD  : %-20s", "");
    gotoxy(LX + 42, LY + 3); printf("NGAY LAP: %-15s", "");
    gotoxy(LX + 2, LY + 5);  printf("LOAI   : %-5s", "");
    gotoxy(LX + 42, LY + 5); printf("NHAN VIEN: %-20s", "");
    
    gotoxy(LX + 1, LY + 7);
    printf(" %-4s%c %-10s%c %-20s%c %-4s%c %-9s%c %-4s%c %-15s",
           "STT",(char)179,"MA VT",(char)179,
           "TEN VAT TU",(char)179,"SL",(char)179,
           "DON GIA",(char)179,"VAT",(char)179,"TRI GIA");
    gotoxy(LX, LY + 8);
    cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    
    SetColor(15, 9);
    gotoxy(TX + 2, TY + 3); cout << "SO HD    :";
    gotoxy(TX + 2, TY + 5); cout << "NGAY LAP :";
    gotoxy(TX + 2, TY + 7); cout << "LOAI     :";
    
    gotoxy(1, GY - 1); printf("%-100s", " ");
	gotoxy(1, GY);     printf("%-100s", " ");
	
	SetColor(15, 0);
	gotoxy(1, GY - 1);
	printf(" <%c%c> : Di chuyen", 24, 25);
	
	gotoxy(1, GY);
	printf(" F2: THEM VT | F3: SUA VT | DEL: XOA VT | F5: UNDO | F10: LUU HD | Enter: Chon | ESC: HUY");  
    // cout << "<-%c%c->: Di chuyen | Enter: Chon | F2: THEM VT | DEL: XOA VT | F10: LUU HD | ESC: HUY";
}

void capNhatHeaderHD(char* sohd, date ngaylap, char loai, NHANVIEN* nv) {
    SetColor(15, 9);
    gotoxy(LX + 2,  LY + 3); printf("SO HD  : %-20s", sohd);
    gotoxy(LX + 42, LY + 3); printf("NGAY LAP: %02d/%02d/%04d", ngaylap.day, ngaylap.month, ngaylap.year);
    gotoxy(LX + 2,  LY + 5); printf("LOAI   : %c", loai);
    gotoxy(LX + 42, LY + 5);
    char hoTen[75];
    strcpy(hoTen, nv->HO); strcat(hoTen, " "); strcat(hoTen, nv->TEN);
    printf("NHAN VIEN: %-20s", hoTen);
}

bool NhapFormTTHD(DS_NHANVIEN &dsnv, char* sohd, date &ngaylap, char &loai) {
    sohd[0] = '\0';
    loai = 'N';

    int ngay, thang, nam;
    layNgayHienTai(ngay, thang, nam);
    ngaylap = {ngay, thang, nam};

    const char dsLoai[] = {'N', 'X'};
    const char* tenLoai[] = {"Nhap", "Xuat"};
    int loaiIdx = 0;

    // field: 0=soHD, 1=ngayLap, 2=loai, 3=nut XAC NHAN
    int field = 0;

    char bufNgay[11];
    sprintf(bufNgay, "%02d/%02d/%04d", ngay, thang, nam);
    int subField = 0; // 0=ngay, 1=thang, 2=nam
    int subCount = 0; // so chu so da nhap trong subField hien tai

    bool soHDTrung = false;
    bool canhBaoNgay = false;

    // --- Pad so 0 vao truoc neu subField ngay/thang chi co 1 chu so ---
    auto PadSubField = [&](){
        if(subField == 0 && subCount == 1){
            bufNgay[1] = bufNgay[0];
            bufNgay[0] = '0';
            subCount = 2;
            ngay = (bufNgay[0]-'0')*10 + (bufNgay[1]-'0');
        }
        else if(subField == 1 && subCount == 1){
            bufNgay[4] = bufNgay[3];
            bufNgay[3] = '0';
            subCount = 2;
            thang = (bufNgay[3]-'0')*10 + (bufNgay[4]-'0');
        }
    };

    // --- Hien thi lan dau ---
    SetColor(15, 0);
    gotoxy(TX + 13, TY + 3); printf("%-20s", sohd);
    gotoxy(TX + 13, TY + 5); printf("%s", bufNgay);
    gotoxy(TX + 13, TY + 7);
    for(int i = 0; i < 2; i++){
        SetColor(i == loaiIdx ? 0 : 15, i == loaiIdx ? 15 : 0);
        printf(" %s ", tenLoai[i]);
        SetColor(15, 0);
        if(i == 0) printf(" / ");
    }
    SetColor(15, 0);
    gotoxy(TX + 11, TY + 9); printf("  [ XAC NHAN ]  ");

    while(true){
        // --- Ve lai tat ca field ---
        SetColor(15, 0);
        gotoxy(TX + 13, TY + 3); printf("%-20s", sohd);
        gotoxy(TX + 13, TY + 5); printf("%s", bufNgay);
        gotoxy(TX + 13, TY + 7);
        for(int i = 0; i < 2; i++){
            if(i == loaiIdx)
                SetColor(0, field == 2 ? 10 : 15);
            else
                SetColor(15, 0);
            printf(" %s ", tenLoai[i]);
            SetColor(15, 0);
            if(i == 0) printf(" / ");
        }

        if(field == 3) SetColor(0, 10); else SetColor(15, 0);
        gotoxy(TX + 11, TY + 9); printf("  [ XAC NHAN ]  ");
        SetColor(15, 0);

        // Neu ma trung, ngay sai thi lien tuc hien canh bao
		if(soHDTrung && canhBaoNgay){
		    // C? 2 cùng sai ? hi?n song song
		    SetColor(15, 12);
		    gotoxy(TX + 2, TY + 11); printf("%-30s", "Loi: So HD da ton tai!");
		    gotoxy(TX + 2, TY + 12); printf("%-30s", "Loi: Ngay khong hop le!");
		    SetColor(15, 0);
		}
		else if(soHDTrung){
		    SetColor(15, 12);
		    gotoxy(TX + 2, TY + 11); printf("%-30s", "Loi: So HD da ton tai!");
		    SetColor(15, 0);
		    gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
		}
		else if(canhBaoNgay){
		    SetColor(15, 12);
		    gotoxy(TX + 2, TY + 11); printf("%-30s", "Loi: Ngay khong hop le!");
		    SetColor(15, 0);
		    gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
		}
		else {
		    // Không có l?i ? xóa c? 2 hàng
		    gotoxy(TX + 2, TY + 11); printf("%-30s", " ");
		    gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
		}

        // --- Cursor ---
        if(field == 0){
            gotoxy(TX + 13 + strlen(sohd), TY + 3);
            showCursor();
        } else if(field == 1){
            int curPos = (subField == 0) ? subCount
                       : (subField == 1) ? 3 + subCount
                       :                   6 + subCount;
            gotoxy(TX + 13 + curPos, TY + 5);
            showCursor();
        } else {
            hideCursor();
        }

        char nut = _getch();

        // --- Mui ten ---
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();

            if(nut == 72){ // len
                if(field == 1){
                    PadSubField();
                    subField = 0; subCount = 0;
                }
                field = (field > 0) ? field - 1 : 3;
            }
            else if(nut == 80){ // xuong
                if(field == 1){
                    PadSubField();
                    subField = 0; subCount = 0;
                }
                field = (field < 3) ? field + 1 : 0;
            }
            else if(nut == 75){ // trai
                if(field == 2){
                    loaiIdx = (loaiIdx > 0) ? loaiIdx - 1 : 1;
                    loai = dsLoai[loaiIdx];
                }
                else if(field == 1){
                    if(subField > 0){
                        PadSubField(); // pad subField hien tai truoc khi lui
                        subField--;
                        // Cursor dat cuoi sub-field vua lui ve
                        subCount = (subField == 2) ? 4 : 2;
                    }
                }
            }
            else if(nut == 77){ // phai
                if(field == 2){
                    loaiIdx = (loaiIdx < 1) ? loaiIdx + 1 : 0;
                    loai = dsLoai[loaiIdx];
                }
                else if(field == 1){
                    if(subField < 2){
                        PadSubField(); // pad subField hien tai truoc khi sang
                        subField++;
                        subCount = 0;
                    }
                }
            }
            continue;
        }

        // --- ESC ---
        if(nut == 27){
            SetColor(15, 0);
            gotoxy(TX + 2, TY + 11); printf("%-30s", " ");
            gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
            hideCursor();
            return false;
        }

        // --- Backspace ---
        if(nut == 8){
            if(field == 0){
                int l = strlen(sohd);
                if(l > 0){
                    sohd[l-1] = '\0';
                    soHDTrung = KiemTraTrungHD(dsnv, sohd);
                    if(!soHDTrung){
                        SetColor(15, 0);
                        gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
                    }
                }
            }
            else if(field == 1){
                if(subCount > 0){
                    subCount--;
                    int idx = (subField == 0) ? subCount
                            : (subField == 1) ? 3 + subCount
                            :                   6 + subCount;
                    bufNgay[idx] = '_';
                }
                else if(subField > 0){
                    // Lui ve subField truoc, xoa chu so cuoi cua no
                    subField--;
                    subCount = (subField == 2) ? 3 : 1;
                    int idx = (subField == 0) ? subCount
                            : (subField == 1) ? 3 + subCount
                            :                   6 + subCount;
                    bufNgay[idx] = '_';
                }
                canhBaoNgay = !KiemTraNgay(ngay, thang, nam);
            }
            continue;
        }

        // --- Enter ---
        if(nut == 13){
            // field 0,1,2: chi xuong field ke
            if(field == 0){
                field = 1;
                subField = 0; subCount = 0;
                continue;
            }
            if(field == 1){
                PadSubField();
                subField = 0; subCount = 0;
                field = 2;
                continue;
            }
            if(field == 2){
                loai = dsLoai[loaiIdx];
                field = 3;
                continue;
            }

            // --- Enter o nut XAC NHAN: validate tat ca ---
            if(field == 3){
                // Validate soHD rong
                if(strlen(sohd) == 0){
                    field = 0;
                    SetColor(15, 12);
                    gotoxy(TX + 2, TY + 11); printf("%-30s", "Loi: Chua nhap So HD!");
                    Sleep(1200);
                    SetColor(15, 0);
                    gotoxy(TX + 2, TY + 11); printf("%-30s", " ");
                    continue;
                }
                // Validate soHD trung
                if(KiemTraTrungHD(dsnv, sohd)){
                    soHDTrung = true;
                    field = 0; // bat buoc quay lai soHD de sua
                    continue;
                }
                // Validate ngay
                ngay  = (bufNgay[0]-'0')*10 + (bufNgay[1]-'0');
                thang = (bufNgay[3]-'0')*10 + (bufNgay[4]-'0');
                nam   = (bufNgay[6]-'0')*1000 + (bufNgay[7]-'0')*100
                      + (bufNgay[8]-'0')*10   + (bufNgay[9]-'0');
                if(!KiemTraNgay(ngay, thang, nam)){
                    // Giu nguyen bufNgay, quay ve field ngay
                    field = 1; subField = 0; subCount = 0;
                    SetColor(15, 12);
                    canhBaoNgay = true;
                    continue;
                }
                
                // Tat ca hop le
                ngaylap = {ngay, thang, nam};
                loai = dsLoai[loaiIdx];
                SetColor(15, 0);
                gotoxy(TX + 2, TY + 11); printf("%-30s", " ");
                gotoxy(TX + 2, TY + 12); printf("%-30s", " ");
                gotoxy(TX + 11, TY + 9); printf("  [ XAC NHAN ]  ");
                hideCursor();
                return true;
            }
        }

        // --- Ky tu: field soHD ---
        if(field == 0){
            if((nut >= 'a' && nut <= 'z') || (nut >= 'A' && nut <= 'Z') || (nut >= '0' && nut <= '9')){
                int l = strlen(sohd);
                if(l < 19){
                    if(nut >= 'a' && nut <= 'z') nut -= 32;
                    sohd[l] = nut; sohd[l+1] = '\0';
                    // Kiem tra trung real-time
                    soHDTrung = KiemTraTrungHD(dsnv, sohd);
                    if(!soHDTrung){
                        SetColor(15, 0);
                        gotoxy(TX + 2, TY + 11); printf("%-30s", " ");
                    }
                }
            }
            continue;
        }

        // --- Ky tu: field ngayLap ---
        if(field == 1 && nut >= '0' && nut <= '9'){
        	canhBaoNgay = false;
		    if(subField == 0){
		        // Lan dau gõ vao subField nay: xoa trang 2 vi tri
		        if(subCount == 0){
		            bufNgay[0] = '_'; bufNgay[1] = '_';
		        }
		        if(subCount < 2){
		            bufNgay[subCount] = nut; subCount++;
		        }
		        if(subCount == 2){
		            ngay = (bufNgay[0]-'0')*10 + (bufNgay[1]-'0');
		            subField = 1; subCount = 0;
		        }
		    }
		    else if(subField == 1){
		        if(subCount == 0){
		            bufNgay[3] = '_'; bufNgay[4] = '_';
		        }
		        if(subCount < 2){
		            bufNgay[3+subCount] = nut; subCount++;
		        }
		        if(subCount == 2){
		            thang = (bufNgay[3]-'0')*10 + (bufNgay[4]-'0');
		            subField = 2; subCount = 0;
		        }
		    }
		    else{ // subField == 2: nam
		        if(subCount == 0){
		            bufNgay[6] = '_'; bufNgay[7] = '_';
		            bufNgay[8] = '_'; bufNgay[9] = '_';
		        }
		        if(subCount < 4){
		            bufNgay[6+subCount] = nut; subCount++;
		            if(subCount == 4)
		                nam = (bufNgay[6]-'0')*1000 + (bufNgay[7]-'0')*100
		                    + (bufNgay[8]-'0')*10   + (bufNgay[9]-'0');
		        }
		    }
		    canhBaoNgay = !KiemTraNgay(ngay, thang, nam);
		    continue;
		}
    }
}

void veDsvt(PTRVATTU* mangPhu, int n, int viTri){
    SetColor(15, 9);
    for(int i = 0; i < PAGE_VT; i++){
        gotoxy(SX + 1, SY + 2 + i);
        printf("%-34s", " ");
    }

    if(n == 0){
        SetColor(15, 12);
        gotoxy(SX + 4, SY + 5); 
		printf("KHO VAT TU TRONG!");
        return;
    }

    int trang = viTri / PAGE_VT;
    int batDau = trang * PAGE_VT;
    int ketThuc = batDau + PAGE_VT;
    if(ketThuc > n) ketThuc = n;

    for(int i = batDau; i < ketThuc; i++){
        int row = i - batDau;
        if(i == viTri) SetColor(15, 11);
        else           
			SetColor(15, 9);
        gotoxy(SX + 1, SY + 2 + row);
        printf(" %-10s %-19s",
               mangPhu[i]->data.MAVT,
               mangPhu[i]->data.TENVT);
    }
    // so trang + SL ton cua vt dang chon
    SetColor(15, 8);
    int tongTrang = (n + PAGE_VT - 1) / PAGE_VT;
    gotoxy(SX + 1, SY + SH);
    printf("%-33s", " ");
    gotoxy(SX + 1, SY + SH);
    printf("Tr.%d/%d | Ton: %d",
           trang + 1, tongTrang,
           mangPhu[viTri]->data.SLTON);
    SetColor(15, 9);
}

void veDongDsvt(int row, PTRVATTU* mangPhu, int i, bool highlight) {
    if(highlight) SetColor(15, 11);
    else          SetColor(15, 9);
    gotoxy(SX + 1, SY + 2 + row);
    printf(" %-10s %-19s",
           mangPhu[i]->data.MAVT,
           mangPhu[i]->data.TENVT);
}

void capNhatDsvt(PTRVATTU* mangPhu, int n, int viTriCu, int viTriMoi){
    if(n == 0){ 
		return;
	}
    int trangCu  = viTriCu  / PAGE_VT;
    int trangMoi = viTriMoi / PAGE_VT;

    // Neu sang trang khac thi ve lai toan bo
    if(trangCu != trangMoi){
        veDsvt(mangPhu, n, viTriMoi);
        return;
    }

    int batDau = trangMoi * PAGE_VT;

    // Chi ve lai 2 dong thay doi
    int rowCu  = viTriCu  - batDau;
    int rowMoi = viTriMoi - batDau;
    veDongDsvt(rowCu,  mangPhu, viTriCu,  false); // bo highlight dong cu
    veDongDsvt(rowMoi, mangPhu, viTriMoi, true);  // highlight dong moi

    // Cap nhat dong SL ton
    SetColor(15, 8);
    int tongTrang = (n + PAGE_VT - 1) / PAGE_VT;
    gotoxy(SX + 1, SY + SH);
    printf("%-33s", " ");
    gotoxy(SX + 1, SY + SH);
    printf("Tr.%d/%d | Ton: %d",
           trangMoi + 1, tongTrang,
           mangPhu[viTriMoi]->data.SLTON);
    SetColor(15, 9);
}

void veDongCT(int row, DS_CT_HOADON &dsct, PTRVATTU root, bool highlight, int stt){
    if(highlight) 
		SetColor(15, 11);
    else          
		SetColor(15, 9);

    CT_HOADON &ct = dsct.ds[stt - 1];

    //tim ten vat tu
    char tenVT[21] = "???";
    PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
    if(node != NULL) strncpy(tenVT, node->data.TENVT, 20);
    tenVT[20] = '\0';

    float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
    gotoxy(LX + 1, DATA_HD_Y0 + row);
    printf(" %4d%c %-10s%c %-20s%c %4d%c %9.2f%c %4.2f%c %12.2f",
           stt, (char)179,
           ct.MAVT, (char)179,
           tenVT, (char)179,
           ct.SOLUONG, (char)179,
           ct.DONGIA, (char)179,
           ct.VAT, (char)179,
           trigia);
}

void veBangCT(DS_CT_HOADON &dsct, PTRVATTU root, int viTriCT){
    for(int i = 0; i < dsct.soluong; i++){
        veDongCT(i, dsct, root, i == viTriCT, i + 1);
    }

    //xoa cac dong trong
    SetColor(15, 9);
    int maxRow = LH - 9; 
    for(int i = dsct.soluong; i < maxRow; i++){
        gotoxy(LX + 1, DATA_HD_Y0 + i);
        for(int j = 0; j < LW; j++) cout << " ";
    }

    // Cap nhat tong tri gia o cuoi bang
    float tongTrigia = 0;
    for(int i = 0; i < dsct.soluong; i++){
        CT_HOADON &ct = dsct.ds[i];
        tongTrigia += ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
    }
    gotoxy(LX + 16, LY + LH); cout << "                      ";
    SetColor(15, 0);
    gotoxy(LX + 2, LY + LH);
    cout << "TONG TRI GIA: " << fixed << setprecision(2) << tongTrigia << " VND";
    // printf("TONG TRI GIA: %15.0f VND ", tongTrigia);
    SetColor(15, 9);
}

void capNhatBangCT(DS_CT_HOADON &dsct, PTRVATTU root, int viTriCu, int viTriMoi) {
    if(dsct.soluong == 0) return;
    // Bo highlight dong cu
    if(viTriCu >= 0 && viTriCu < dsct.soluong)
        veDongCT(viTriCu, dsct, root, false, viTriCu + 1);
    // Highlight line moi
    if(viTriMoi >= 0 && viTriMoi < dsct.soluong)
        veDongCT(viTriMoi, dsct, root, true, viTriMoi + 1);
}

bool NhapCTVaoHD(DS_CT_HOADON &dsct,  char loai, PTRVATTU root, float &trigiaHD, VATTU* vtChon){
    CT_HOADON ct;
    strcpy(ct.MAVT, vtChon->MAVT);

    int rowMoi = DATA_HD_Y0 + dsct.soluong;

    const int cols[] = {
	    LX + 41, // SL
	    LX + 47, // DG
	    LX + 58  // VAT
	};

    const int maxLen[] = {
	    5,
	    10,
	    5
	};

    string data[3] = {
        "", "", ""
    };

    int field = 0;// 0 = SL, 1 = DON GIA, 2 = VAT

    while (true){
        // VE CAC FIELD
        SetColor(15, 11);
        // VE LAI CAC DAU |
        gotoxy(LX + 40, rowMoi); printf("%c", 179); // truoc SL
		gotoxy(LX + 46, rowMoi); printf("%c", 179);
		gotoxy(LX + 57, rowMoi); printf("%c", 179);
		gotoxy(LX + 63, rowMoi); printf("%c", 179);
        
		SetColor(15, 11);
        gotoxy(cols[0], rowMoi);
        printf("%-5s", data[0].c_str());

        gotoxy(cols[1], rowMoi);
        printf("%-10s", data[1].c_str());

        gotoxy(cols[2], rowMoi);
        printf("%-4s", data[2].c_str());
        
        if (!data[0].empty()) {
		    int tam = stoi(data[0]);
		    if (loai == 'X' && tam > vtChon->SLTON) {
		        SetColor(15, 12);
		        gotoxy(LX + 2, GY - 1);
		        printf("%-60s", "LOI: Vuot qua so luong ton!");
		        data[0] = to_string(vtChon->SLTON);
		        Sleep(2000);
		        gotoxy(LX + 2, GY - 1);
		        printf("%-60s", " ");
		        SetColor(15, 11);
		        gotoxy(cols[0], rowMoi);
		        printf("%-5s", data[0].c_str());
		    }
		}

        // DAT CURSOR O CUOI FIELD
        gotoxy(cols[field] + data[field].length(), rowMoi);

        showCursor();
        int c = _getch();
        if (c == 224 || c == 0){
            int c2 = _getch();

            // LEFT
            if (c2 == 75){
                if (field > 0){
                    field--;
                }
            }

            // RIGHT -> FIELD SAU
            else if (c2 == 77){
                if (field < 2){
                    field++;
                }
            }

            // DELETE
            else if (c2 == 83){
                if (!data[field].empty()){
                    data[field].pop_back();
                }
            }

            continue;
        }

        // ESC -> HUY
        if (c == 27){
            hideCursor();
            return false;
        }

        // BACKSPACE
        if (c == 8){
            if (!data[field].empty()){
                data[field].pop_back();
            }

            continue;
        }

        // ENTER -> HOAN TAT THEM CHI TIET
        if (c == 13){
            // KIEM TRA RONG
            if (data[0].empty())
            {
                SetColor(15, 12);

                gotoxy(LX + 2, GY - 1);
                printf("%-60s", "LOI: Chua nhap so luong!");

                continue;
            }

            if (data[1].empty())
            {
                SetColor(15, 12);

                gotoxy(LX + 2, GY - 1);
                printf("%-60s", "LOI: Chua nhap don gia!");

                continue;
            }

            if (data[2].empty())
            {
                data[2] = "0";
            }

            // DOI KIEU
            int sl = stoi(data[0]);
            float dg = stof(data[1]);
            float vat = stof(data[2]);

            // KIEM TRA DU LIEU
            const char* err = NULL;

            if (sl <= 0){
                err = "LOI: So luong phai > 0!";
            }
            else if (loai == 'X' && sl > vtChon->SLTON){
                err = "LOI: Vuot qua so luong ton!";
            }
            else if (dg <= 0){
                err = "LOI: Don gia phai > 0!";
            }
            else if (vat < 0){
                err = "LOI: VAT phai >= 0!";
            }

            // BAO LOI
            if (err != NULL){
                SetColor(15, 12);

                gotoxy(LX + 2, GY - 1);
                printf("%-60s", err);

                continue;
            }
            else{
            	gotoxy(LX + 2, GY - 1);
                printf("%-60s", " ");
			}

            // LUU CHI TIET HOA DON
            ct.SOLUONG = sl;
            ct.DONGIA  = dg;
            ct.VAT     = vat;

            // CAP NHAT TON
            if (loai == 'X'){
                vtChon->SLTON -= sl;
            }
            else{
                vtChon->SLTON += sl;
            }

            // TRI GIA HOA DON
            trigiaHD += sl * dg * (1 + vat / 100.0f);

            // THEM VAO DSCT
            dsct.ds[dsct.soluong++] = ct;

            hideCursor();

            return true;
        }

        // NHAP SO
        if (isdigit(c)) {
            if (data[field].length() < maxLen[field]) {
                data[field] += (char)c;
            }
        }

        // NHAP DAU .
        else if ((field == 1 || field == 2) && c == '.'){
            // CHUA CO .
            if (data[field].find('.') == string::npos){
                if (data[field].length() < maxLen[field]){
                    // NEU RONG -> THEM 0.
                    if (data[field].empty()){
                        data[field] = "0.";
                    }
                    else{
                        data[field] += '.';
                    }
                }
            }
        }
    }
}

void XoaCTHD(DS_CT_HOADON &dsct, char loai, PTRVATTU root, float &trigiaHD, int &viTriCT) {
    if(dsct.soluong == 0) return;

    CT_HOADON &ct = dsct.ds[viTriCT];
    PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
    char tenTam[21] = "???";
    if(node != NULL) strncpy(tenTam, node->data.TENVT, 20);
    tenTam[20] = '\0';

    int viTriChon = 0; 
    while(true) {
        SetColor(15, 12);
        gotoxy(LX + 2, GY - 1);
        printf("Xac nhan xoa [%s]? ", tenTam);

        if(viTriChon == 0) SetColor(0, 10);
        else               SetColor(15, 0);
        printf("  [ YES ]  ");

        if(viTriChon == 1) SetColor(0, 12);
        else               SetColor(15, 0);
        printf("  [ NO ]  ");

        SetColor(15, 0);
        hideCursor();

        char xn = _getch();

        if(xn == 224 || xn == -32 || xn == 0) {
            xn = _getch();
            if(xn == 75 || xn == 72)      viTriChon = 0; // trai, len
            else if(xn == 77 || xn == 80) viTriChon = 1; // phai, xuong
            continue;
        }

        if(xn == 27) { // ESC = huy
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            return;
        }

        if(xn == 13){
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");

            if(viTriChon == 1) { // NO = huy
                SetColor(15, 12);
                gotoxy(LX + 2, GY - 1); printf("Da huy xoa");
                Sleep(800);
                gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
                return;
            }

            // YES = xoa
            // Rollback SLTON
            if(node != NULL){
                if(loai == 'X') node->data.SLTON += ct.SOLUONG; // xuat: cong lai
                else            node->data.SLTON -= ct.SOLUONG; // nhap: tru lai
            }

            // Rollback trigiaHD
            trigiaHD -= ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);

            // Xoa khoi mang
            for(int i = viTriCT; i < dsct.soluong - 1; i++)
                dsct.ds[i] = dsct.ds[i + 1];
            dsct.soluong--;

            // Dieu chinh viTriCT
            if(viTriCT >= dsct.soluong && dsct.soluong > 0)
                viTriCT = dsct.soluong - 1;
            else if(dsct.soluong == 0)
                viTriCT = 0;

            SetColor(15, 10);
            gotoxy(LX + 2, GY - 1); printf("=> DA XOA THANH CONG");
            Sleep(800);
            gotoxy(LX + 2, GY - 1); printf("%-70s", " ");
            return;
        }
    }
}

bool SuaCTHoaDon(DS_CT_HOADON &dsct, int viTri, char loai, VATTU *vt, float &trigiaHD){
    if (viTri < 0 || viTri >= dsct.soluong)
        return false;

    CT_HOADON &ct = dsct.ds[viTri];

    // HOAN TRA TON KHO CU
    if (loai == 'X')
        vt->SLTON += ct.SOLUONG;
    else
        vt->SLTON -= ct.SOLUONG;

    // TRU TRI GIA CU
    trigiaHD -= ct.SOLUONG *ct.DONGIA *(1 + ct.VAT / 100.0f);

    int row = DATA_HD_Y0 + viTri;

    // TOA DO COT
    const int cols[] = {
        LX + 41, // SL
        LX + 47, // DG
        LX + 58  // VAT
    };

    // MAX LEN
    const int maxLen[] = {
        5,
        10,
        5
    };

    // LOAD DU LIEU CU
    string data[3];

    data[0] = to_string(ct.SOLUONG);

    {
        char tmp[30];
        sprintf(tmp, "%.2f", ct.DONGIA);
        data[1] = tmp;
    }

    {
        char tmp[30];
        sprintf(tmp, "%.2f", ct.VAT);
        data[2] = tmp;
    }

    int field = 0;

    while (true){
        // VE LAI DONG
        SetColor(15, 11);
        
        // VE LAI |
        gotoxy(LX + 40, row); printf("%c", 179);
        gotoxy(LX + 46, row); printf("%c", 179);
        gotoxy(LX + 57, row); printf("%c", 179);
        gotoxy(LX + 63, row); printf("%c", 179);

        gotoxy(cols[0], row);
        printf("%-5s", data[0].c_str());

        gotoxy(cols[1], row);
        printf("%-10s", data[1].c_str());

        gotoxy(cols[2], row);
        printf("%-5s", data[2].c_str());

        // CURSOR
        gotoxy(cols[field] + data[field].length(), row);

        showCursor();

        // NHAN PHIM
        int c = _getch();

        // PHIM MO RONG
        if (c == 224 || c == 0)
        {
            int c2 = _getch();

            // LEFT
            if (c2 == 75)
            {
                if (field > 0)
                    field--;
            }

            // RIGHT
            else if (c2 == 77)
            {
                if (field < 2)
                    field++;
            }

            // DELETE
            else if (c2 == 83)
            {
                if (!data[field].empty())
                    data[field].pop_back();
            }

            continue;
        }

        // ESC -> HUY SUA
        if (c == 27)
        {
            // TRA LAI GIA TRI CU
            if (loai == 'X')
                vt->SLTON -= ct.SOLUONG;
            else
                vt->SLTON += ct.SOLUONG;

            trigiaHD += ct.SOLUONG *
                        ct.DONGIA *
                        (1 + ct.VAT / 100.0f);

            hideCursor();

            return false;
        }

        // BACKSPACE
        if (c == 8){
            if (!data[field].empty())
                data[field].pop_back();

            continue;
        }

        // ENTER -> LUU SUA
        if (c == 13){
            if (data[0].empty() || data[1].empty()){
                SetColor(15, 12);

                gotoxy(LX + 2, GY - 1);
                printf("%-60s", "LOI: Khong duoc de trong!");

                continue;
            }

            int sl = stoi(data[0]);
            float dg = stof(data[1]);

            float vat = 0;

            if (!data[2].empty())
                vat = stof(data[2]);

            // KIEM TRA
            const char *err = NULL;

            if (sl <= 0){
                err = "LOI: So luong phai > 0!";
            }
            else if (loai == 'X' && sl > vt->SLTON){
                err = "LOI: Vuot qua ton kho!";
            }
            else if (dg <= 0){
                err = "LOI: Don gia phai > 0!";
            }
            else if (vat < 0){
                err = "LOI: VAT phai >= 0!";
            }

            // BAO LOI
            if (err != NULL){
                SetColor(15, 12);

                gotoxy(LX + 2, GY - 1);
                printf("%-60s", err);

                continue;
            }
            else{
            	gotoxy(LX + 2, GY - 1);
                printf("%-60s", " ");
			}

            // CAP NHAT
            ct.SOLUONG = sl;
            ct.DONGIA  = dg;
            ct.VAT     = vat;

            // CAP NHAT TON
            if (loai == 'X')
                vt->SLTON -= sl;
            else
                vt->SLTON += sl;

            // CAP NHAT TRI GIA
            trigiaHD += sl * dg * (1 + vat / 100.0f);
            hideCursor();

            return true;
        }

        // NHAP SO
        if (isdigit(c)){
            if (data[field].length() < maxLen[field]){
                data[field] += (char)c;
            }
        }

        // NHAP DAU .
        else if ((field == 1 || field == 2) && c == '.'){
            if (data[field].find('.') == string::npos){
                if (data[field].empty())
                    data[field] = "0.";
                else
                    data[field] += '.';
            }
        }
    }
}

void GiaoDienLapHD(DS_NHANVIEN &dsnv, PTRVATTU &root, NHANVIEN* nv){
    char sohd[21] = "";
    date ngaylap = {0, 0, 0};
    char loai = '\0';
    DS_CT_HOADON dsct;
    dsct.soluong = 0;
    float trigiaHD = 0;
    int viTriCT = 0;  // dong dang highlight trong bang CT
    int viTriVT = 0;  // dong dang chon trong ds VT ben phai
    int n = 0;
    PTRVATTU* mangPhu = NULL;
    capNhatMang(root, mangPhu, n);
    Undo_StackHD undoHD; 

    veLayOutLapHD();
//nhap tt
    while(true) {
        if(!NhapFormTTHD(dsnv, sohd, ngaylap, loai)) {
            // ESC: huy, khong can rollback vi chua them CT nao
            if(mangPhu != NULL) delete[] mangPhu;
            return;
        }
        break;
    }

    // Cap nhat header ben trai
    capNhatHeaderHD(sohd, ngaylap, loai, nv);
	veBangCT(dsct, root, viTriCT);
    veDsvt(mangPhu, n, viTriVT);
    //vlc
    while(true){
        hideCursor();
        char nut = _getch();
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
	        if(nut == 72){ // LEN
	            if(dsct.soluong > 0){
	                int viTriMoi = (viTriCT > 0) ? viTriCT - 1 : dsct.soluong - 1;
	                capNhatBangCT(dsct, root, viTriCT, viTriMoi);
	                viTriCT = viTriMoi;
	            }
	        }
	        else if(nut == 80){ // XUONG
	            if(dsct.soluong > 0){
	                int viTriMoi = (viTriCT < dsct.soluong - 1) ? viTriCT + 1 : 0;
	                capNhatBangCT(dsct, root, viTriCT, viTriMoi);
	                viTriCT = viTriMoi;
	            }
	        }
            else if(nut == 60){ // F2 - them VT
                if(dsct.soluong >= MAX_CT) {
                    SetColor(15, 12);
                    gotoxy(LX + 2, GY - 1);
                    printf("%-60s", "LOI: Hoa don da day 20 vat tu!");
                    Sleep(1200);
                    gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
                    continue;
                }
                if(n == 0) {
                    SetColor(15, 12);
                    gotoxy(LX + 2, GY - 1);
                    printf("%-60s", "LOI: Kho vat tu trong!");
                    Sleep(1200);
                    gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
                    continue;
                }
                if(dsct.soluong > 0)
        			veDongCT(viTriCT, dsct, root, false, viTriCT + 1);
                int rowMoi = DATA_HD_Y0 + dsct.soluong;
    			SetColor(15, 11); // highlight dong moi
    			gotoxy(LX + 1, rowMoi);
    			printf(" %4d%c %-10s%c %-20s%c %4s%c %9s%c %4.2f%c %12.2f",
				    dsct.soluong + 1, (char)179,
				    "", (char)179,
				    "", (char)179,
				    "", (char)179,
				    "", (char)179,
				    "", (char)179,
				    "");
                // Focus sang ds VT 
                VATTU* vtChon = NULL;
				veDsvt(mangPhu, n, viTriVT); // ve lan dau day du
				
				while(true) {
				    hideCursor();
				    char k = _getch();
				    if(k == 224 || k == -32 || k == 0) {
				        k = _getch();
				        int viTriMoi = viTriVT;
				        if(k == 72)      viTriMoi = (viTriVT > 0) ? viTriVT - 1 : n - 1;
				        else if(k == 80) viTriMoi = (viTriVT < n - 1) ? viTriVT + 1 : 0;
				        
				        if(viTriMoi != viTriVT) {
				            capNhatDsvt(mangPhu, n, viTriVT, viTriMoi); // chi ve 2 dong
				            viTriVT = viTriMoi;
				        }
				    }
				    else if(k == 13) {
					    VATTU* vtTam = &mangPhu[viTriVT]->data;
					    //check trun
					    bool trung = false;
					    for(int i = 0; i < dsct.soluong; i++){
					        if(strcmp(dsct.ds[i].MAVT, vtTam->MAVT) == 0){
					            trung = true;
					            break;
					        }
					    }
					    
					    if(trung){
					        SetColor(15, 12);
					        gotoxy(LX + 2, GY - 1);
					        printf("%-60s", "LOI: Vat tu nay da co trong hoa don!");
					        Sleep(1200);
					        gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
					        continue; 
					    }
					    vtChon = vtTam;
					    SetColor(15, 11);
					    gotoxy(LX + 1, rowMoi);
					    printf(" %4d%c %-10s%c %-20s%c %4s%c %9s%c %4s%c %12.2f",
						    dsct.soluong + 1, (char)179,
						    vtChon->MAVT, (char)179,
						    vtChon->TENVT, (char)179,
						    "", (char)179,
						    "", (char)179,
						    "", (char)179,
						    "");
					    break;
					}
				    else if(k == 27) {
				        // Xoa dong moi in san
				        SetColor(15, 9);
				        gotoxy(LX + 1, DATA_HD_Y0 + dsct.soluong);
				        printf("%-79s", " ");
				        break;
				    }
				}
                if(vtChon != NULL) {
                	//ban dau chua undo
//                    if(NhapCTVaoHD(dsct, loai, root, trigiaHD, vtChon)) {
//                        viTriCT = dsct.soluong - 1; // focus vao dong vua them
//                        capNhatMang(root, mangPhu, n); // cap nhat SLTON moi nhat
//                        veDsvt(mangPhu, n, viTriVT);
//                        veBangCT(dsct, root, viTriCT);
//                    }
					
					//code undo
					UndoDataHD u;
				    u.type = THEM;
				    strcpy(u.data.MAVT, vtChon->MAVT);  // chi can MAVT de undo
				    u.data.SOLUONG = 0; // chua biet, cap nhat sau
				    undoHD.push(u);
				
				    if(NhapCTVaoHD(dsct, loai, root, trigiaHD, vtChon)) {
				        // cap nhat lai snapshot voi du lieu thuc te vua nhap
				        undoHD.top().data = dsct.ds[dsct.soluong - 1];
				        viTriCT = dsct.soluong - 1;
				        capNhatMang(root, mangPhu, n);
				        veDsvt(mangPhu, n, viTriVT);
				        veBangCT(dsct, root, viTriCT);
				    } 
					else {
				        undoHD.pop(); // nguoi dung ESC khoi nhap, huy snapshot
				    }
                }
            }
            else if(nut == 61) { // F3 - SUA CT

			    if(dsct.soluong == 0)
			        continue;
			        
				// tim vat tu
			    PTRVATTU nodeVT = TimKiemVatTu(root, dsct.ds[viTriCT].MAVT);
			
			    if(nodeVT == NULL)
			        continue;
				
				//undo
				// push trang thai CT truoc khi sua
			    UndoDataHD u;
			    u.type = SUA;
			    u.data = dsct.ds[viTriCT];   // <-- luu nguyen CT cu
			    undoHD.push(u);
			    
				// SUA CHI TIET
			    bool kq = SuaCTHoaDon(dsct,viTriCT,loai,&nodeVT->data,trigiaHD);
			
			    // CAP NHAT LAI MAN HINH
			    if(kq){
			        capNhatMang(root, mangPhu, n);
			
			        veDsvt(mangPhu, n, viTriVT);
			
			        veBangCT(dsct, root, viTriCT);
			
			        SetColor(15, 10);
			        gotoxy(LX + 2, GY - 1);
			        printf("%-60s","=> SUA CHI TIET THANH CONG");
			        Sleep(1200);
					// XOA THONG BAO
					gotoxy(LX + 2, GY - 1);
					printf("%-60s", " ");
			    }
			    else{
			    	undoHD.pop(); // nguoi dung ESC, huy
			        veBangCT(dsct, root, viTriCT);
			    }
			}
            else if(nut == 83){ // del CT dang highlight
                if(dsct.soluong > 0){
//                  XoaCTHD(dsct, loai, root, trigiaHD, viTriCT);
//        			capNhatMang(root, mangPhu, n); // cap nhat slt moi
//        			veDsvt(mangPhu, n, viTriVT);  
//        			veBangCT(dsct, root, viTriCT);

					// push truoc khi xoa
			        UndoDataHD u;
			        u.type = XOA;
			        u.data = dsct.ds[viTriCT];   // <-- luu nguyen CT truoc khi mat
			        undoHD.push(u);
			
			        int slTruoc = dsct.soluong;
			        XoaCTHD(dsct, loai, root, trigiaHD, viTriCT);
			        if(dsct.soluong == slTruoc) undoHD.pop(); // nguoi dung chon NO/ESC, huy
                	
					capNhatMang(root, mangPhu, n);
			        veDsvt(mangPhu, n, viTriVT);
			        veBangCT(dsct, root, viTriCT);
				}
            }
            else if(nut == 68) { // F10 - Luu HD
                if(dsct.soluong == 0) {
                    SetColor(15, 12);
                    gotoxy(LX + 2, GY - 1);
                    printf("%-60s", "LOI: Hoa don trong, khong the luu!");
                    Sleep(1500);
                    gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
                    continue;
                }
                // Tao node HD va them vao cuoi dshd cua NV
                PTRHOADON hd = new NodeHOADON;
                strcpy(hd->data.SOHD, sohd);
                hd->data.ngaylap = ngaylap;
                hd->data.loai    = loai;
                hd->data.trigiaHD = trigiaHD;
                hd->data.dscthd  = dsct;
                hd->next = NULL;

                if(nv->dshd == NULL) {
                    nv->dshd = hd;
                } else {
                    PTRHOADON tail = nv->dshd;
                    while(tail->next != NULL) tail = tail->next;
                    tail->next = hd;
                }

                SetColor(15, 10);
                gotoxy(LX + 2, GY - 1); printf("=> DA LAP HOA DON THANH CONG");
                Sleep(1200);
                if(mangPhu != NULL) delete[] mangPhu;
                return;
            }
            else if(nut == 63) { // F5 - UNDO
			    if(!undoHD.empty()) {
			        UndoDataHD u = undoHD.top();
			        undoHD.pop();
			
			        if(u.type == THEM) {
			            // undo them = xoa CT cuoi (chinh la CT vua them)
			            // tim vi tri CT do trong dsct
			            int viTri = -1;
			            for(int i = 0; i < dsct.soluong; i++) {
			                if(strcmp(dsct.ds[i].MAVT, u.data.MAVT) == 0 ) {
			                    viTri = i; break;
			                }
			            }
			            if(viTri >= 0) {
					        CT_HOADON &ct = dsct.ds[viTri];
					        PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
					        if(node != NULL) {
					            // NhapCTVaoHD: Nhap thi SLTON += SL, Xuat thi SLTON -= SL
					            // Undo nguoc lai:
					            if(loai == 'N') node->data.SLTON -= ct.SOLUONG;  // <-- sua lai
					            else            node->data.SLTON += ct.SOLUONG;  // <-- sua lai
					        }
					        trigiaHD -= ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100.0f);
					        for(int i = viTri; i < dsct.soluong - 1; i++)
					            dsct.ds[i] = dsct.ds[i + 1];
					        dsct.soluong--;
					        if(viTriCT >= dsct.soluong && dsct.soluong > 0)
					            viTriCT = dsct.soluong - 1;
					        if(dsct.soluong == 0) viTriCT = 0;
					    }
			        }
			        else if(u.type == XOA) {
			            // undo xoa = them lai CT cu
//			            PTRVATTU node = TimKiemVatTu(root, u.data.MAVT);
//			            if(node != NULL) {
//			                if(loai == 'X') node->data.SLTON -= u.data.SOLUONG;
//			                else            node->data.SLTON += u.data.SOLUONG;
//			            }
			            trigiaHD += u.data.SOLUONG * u.data.DONGIA * (1 + u.data.VAT / 100.0f);
			            dsct.ds[dsct.soluong++] = u.data;
			            viTriCT = dsct.soluong - 1;
			        }
			        else if(u.type == SUA) {
			            // undo sua = ghi de lai CT cu vao dung vi tri
			            int viTri = -1;
			            for(int i = 0; i < dsct.soluong; i++) {
			                if(strcmp(dsct.ds[i].MAVT, u.data.MAVT) == 0) {
			                    viTri = i; break;
			                }
			            }
			            if(viTri >= 0) {
			                CT_HOADON &ctHienTai = dsct.ds[viTri];
			                PTRVATTU node = TimKiemVatTu(root, u.data.MAVT);
			                if(node != NULL) {
			                    // hoan tra trang thai SLTON ve truoc khi sua
			                    if(loai == 'X') node->data.SLTON += ctHienTai.SOLUONG;
			                    else            node->data.SLTON -= ctHienTai.SOLUONG;
			                    if(loai == 'X') node->data.SLTON -= u.data.SOLUONG;
			                    else            node->data.SLTON += u.data.SOLUONG;
			                }
			                trigiaHD -= ctHienTai.SOLUONG * ctHienTai.DONGIA * (1 + ctHienTai.VAT / 100.0f);
			                trigiaHD += u.data.SOLUONG * u.data.DONGIA * (1 + u.data.VAT / 100.0f);
			                ctHienTai = u.data;
			                viTriCT = viTri;
			            }
			        }
			
			        capNhatMang(root, mangPhu, n);
			        veDsvt(mangPhu, n, viTriVT);
			        veBangCT(dsct, root, viTriCT);
			        SetColor(15, 10);
			        gotoxy(LX + 2, GY - 1); printf("=> UNDO THANH CONG");
			        Sleep(1200);
			        gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
			    } else {
			        SetColor(15, 12);
			        gotoxy(LX + 2, GY - 1); printf("Khong co gi de undo!");
			        Sleep(1200);
			        gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
			    }
			}
        }
        else if(nut == 27){ // ESC - huy toan bo HD
            // Rollback tat ca SLTON da thay doi
            for(int i = 0; i < dsct.soluong; i++) {
                PTRVATTU node = TimKiemVatTu(root, dsct.ds[i].MAVT);
                if(node != NULL) {
                    if(loai == 'X') node->data.SLTON += dsct.ds[i].SOLUONG;
                    else            node->data.SLTON -= dsct.ds[i].SOLUONG;
                }
            }
            SetColor(15, 12);
            gotoxy(LX + 2, GY - 1); printf("=> Da huy lap hoa don");
            Sleep(1000);
            if(mangPhu != NULL) delete[] mangPhu;
            return;
        }
    }
}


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
cout << "F2: THEM | F3: SUA | DEL: XOA | F4: IN DS | F5: UNDO | ESC: THOAT | ENTER: CHON NV LAP HOA DON";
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

void XuLyThemNV(DS_NHANVIEN &dsnv, char* searchStr, int &viTriBang, Undo_StackNV &undoStack){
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
                // undo
                UndoDataNV u;
				u.type = THEM;
				strcpy(u.data.MANV, ma);
				strcpy(u.data.HO,   ho);
				strcpy(u.data.TEN,  ten);
				strcpy(u.data.PHAI, phai);
				u.data.dshd = NULL;
				undoStack.push(u);
                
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

void XuLySuaNV(DS_NHANVIEN &dsnv, char* searchStr, int &viTriBang, NHANVIEN* nvDangChon, Undo_StackNV &undoStack){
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
    
    // field 0: HO, field 1: TEN, field 2: PHAI, field 3: n?t XAC NHAN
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
        
        // N?t XAC NHAN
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
            //undo
            UndoDataNV u;
			u.type = SUA;
			u.data = *nvDangChon; 
			undoStack.push(u);
			            
            // Luu va chen lai de DSNV van tang dan theo TEN, neu trung thi theo HO
			int viTriCu = TimKiemNhanVien(dsnv, nvDangChon->MANV);
			if(viTriCu != -1){
			    for(int i = viTriCu; i < dsnv.soluong - 1; i++){
			        dsnv.ds[i] = dsnv.ds[i + 1];
			    }
			    dsnv.soluong--;
			}
			
			strcpy(nvDangChon->HO,   hoMoi);
			strcpy(nvDangChon->TEN,  tenMoi);
			strcpy(nvDangChon->PHAI, phaiMoi);
			ThemNhanVien(dsnv, nvDangChon);
			
			searchStr[0] = '\0';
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

void XuLyXoaNV(DS_NHANVIEN &dsnv, NHANVIEN* nvDangChon, char* searchStr, int &viTriBang, Undo_StackNV &undoStack){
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
    
    int viTriChon = 0; // 0: YES, 1: NO
    while(true){
        SetColor(15, 12);
        gotoxy(LX + 2, GY - 1);
        printf("Xac nhan xoa [%s %s]? ", nvDangChon->HO, nvDangChon->TEN);
        
        if(viTriChon == 0) SetColor(0, 10);
        else               SetColor(15, 0);
        printf("  [ YES ]  ");
        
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
            //undo 
            UndoDataNV u;
			u.type = XOA;
			u.data = *nvDangChon;  // luu lai truoc khi xoa 
			undoStack.push(u);
            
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

void GiaoDienNV(DS_NHANVIEN &dsnv, PTRVATTU &root, Undo_StackNV &undoStack){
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
                XuLyThemNV(dsnv, searchStr, viTriBang, undoStack);
			}
            else if(nut == 61){ // F3
                XuLySuaNV(dsnv, searchStr, viTriBang, nvDangChon, undoStack);
            }
            else if(nut == 83){ // DEL
                if(nvDangChon != NULL)
                    XuLyXoaNV(dsnv, nvDangChon, searchStr, viTriBang, undoStack);
            }
            else if(nut == 62){ // F4 - IN DS
    			GiaoDienInDSNhanVien(dsnv);
    				veLayOutNV(); // ve lai layout chinh sau khi thoat
			}
			else if(nut == 63) { // F5
			    if(!undoStack.empty()) {
			        UndoDataNV data = undoStack.top();
			        undoStack.pop();
			
			        if(data.type == THEM) {
			            int viTri = TimKiemNhanVien(dsnv, data.data.MANV);
			            if(viTri != -1){
			                delete dsnv.ds[viTri];
			                for(int i = viTri; i < dsnv.soluong - 1; i++)
			                    dsnv.ds[i] = dsnv.ds[i + 1];
			                dsnv.soluong--;
			                if(viTriBang >= dsnv.soluong && dsnv.soluong > 0)
			                    viTriBang = dsnv.soluong - 1;
			                NHANVIEN* nvTam = NULL;
			                locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
			                infoNV(nvTam);
			                SetColor(15, 10);
			                gotoxy(LX + 2, GY - 1); printf("=> UNDO THEM THANH CONG");
			                Sleep(2000);
			                gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
			            }
			        }
			        else if(data.type == SUA) {
					    int viTri = TimKiemNhanVien(dsnv, data.data.MANV);
					    if(viTri != -1){
					        NHANVIEN* nvSua = dsnv.ds[viTri];
					
					        for(int i = viTri; i < dsnv.soluong - 1; i++){
					            dsnv.ds[i] = dsnv.ds[i + 1];
					        }
					        dsnv.soluong--;
					
					        strcpy(nvSua->HO,   data.data.HO);
					        strcpy(nvSua->TEN,  data.data.TEN);
					        strcpy(nvSua->PHAI, data.data.PHAI);
					        ThemNhanVien(dsnv, nvSua);
					
					        searchStr[0] = '\0';
					        viTriBang = TimKiemNhanVien(dsnv, data.data.MANV);
					
					        NHANVIEN* nvTam = NULL;
					        locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
					        infoNV(nvTam);
					
					        SetColor(15, 10);
					        gotoxy(LX + 2, GY - 1); printf("=> UNDO SUA THANH CONG");
					        Sleep(2000);
					        gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
					    }
					}
			        else if(data.type == XOA) {
			        	NHANVIEN* nvMoi = new NHANVIEN;
			            *nvMoi = data.data;
			            nvMoi->dshd = NULL;  // dshd không th? khôi ph?c
			            ThemNhanVien(dsnv, nvMoi);
			            viTriBang = TimKiemNhanVien(dsnv, data.data.MANV);
			            NHANVIEN* nvTam = NULL;
			            locVaVeDanhSachNV(dsnv, searchStr, viTriBang, nvTam);
			            infoNV(nvTam);
			            SetColor(15, 10);
			            gotoxy(LX + 2, GY - 1); printf("=> UNDO XOA THANH CONG");
			            Sleep(2000);
			            gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
					}
			    }
			    else {
			        SetColor(15, 12);
			        gotoxy(LX + 2, GY - 1); printf("Khong co gi de undo!");
			        Sleep(2000);
			        gotoxy(LX + 2, GY - 1); printf("%-50s", " ");
			    }
			}
        }
        else if(nut == 27) return; // ESC 
        else if(nut == 8){
            int len = strlen(searchStr);
            if(len > 0){ searchStr[len-1] = '\0'; viTriBang = 0; }
        }
		else if(nut == 13){ // ENTER-chon nvlap hd
			if(nvDangChon != NULL){
			    GiaoDienLapHD(dsnv, root, nvDangChon);
			    veLayOutNV(); 
			    viTriBang = 0;
			    searchStr[0] = '\0';
			}
		}
        else if(nut >= 32 && nut <= 126){
            int len = strlen(searchStr);
            if(len < 35){ searchStr[len] = nut; searchStr[len+1] = '\0'; viTriBang = 0; }
        }
    }
}
//-------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//(((((((((((((((((((((((((((((((((((((((((((=====)))))))))))))))))))))))))))))))))))====((((((((((((((((((((((((((((((((((((((((

//THONG KE
void xoaVung(int x, int y, int w, int h){
    SetColor(15, 9);
    for(int i = 0; i <= h; i++){
        gotoxy(x, y+i);
        for(int j = 0; j <= w; j++) 
			cout << ' ';
    }
}
void veFormTK(){
	SetColor(15, 9);
	gotoxy(SX + 2, SY + 5);
	cout << "SO HD: ";
}

void veFormTK_Ngay(){
	SetColor(15, 9);
	gotoxy(SX + 2, SY + 5);
	cout << "NGAY BAT DAU: ";
	gotoxy(SX + 2, SY + 9);
	cout << "NGAY KET THUC: ";
}

void veDauVaoTK(int mode){ 
    xoaVung(SX + 1, SY + 2, SW - 2, SH - 3);
    SetColor(15, 9);
    if(mode == 0){
        gotoxy(SX + 3, SY + 4); cout << "Dung mui ten LEN/XUONG";
        gotoxy(SX + 3, SY + 6); cout << "de chon hoa don.";
        gotoxy(SX + 3, SY + 8); cout << "ENTER: Xem chi tiet";
        gotoxy(SX + 3, SY + 10); cout << "ESC  : Quay lai";
    }else{
        gotoxy(SX + 2, SY + 4); cout << "NGAY BAT DAU:";
        drawBox(SX + 2, SY + 5, 25, 1); 
        gotoxy(SX + 2, SY + 8); cout << "NGAY KET THUC:";
        drawBox(SX + 2, SY + 9, 25, 1);
    }
}

void veCheDoTK(int index){
//    veTitle(TX, TY, TW, "CHE DO");

    gotoxy(TX + 2, TY + 3);
    if(index == 0){ 
		SetColor(15, 0); 
		printf(" %-28s ", "1. IN HOA DON"); }
    else{ 
		SetColor(15, 8); 
		printf(" %-28s ", "  1. IN HOA DON"); 
	}

    gotoxy(TX + 2, TY + 5);
    if(index == 1){ 
		SetColor(15, 0); 
		printf(" %-28s ", "2. THONG KE HOA DON"); 
	}
    else{ 
		SetColor(15, 8); 
		printf(" %-28s ", "  2. THONG KE HOA DON"); 
	}
    if(index == 2){
        SetColor(15, 0); 
        gotoxy(TX + 2, TY + 7); 
		printf(" %-28s ", "3. TOP 10 VAT TU CO DOANH");
        gotoxy(TX + 2, TY + 8); 
		printf(" %-28s ", "   THU CAO NHAT");
    }else{
        SetColor(15, 8);
        gotoxy(TX + 2, TY + 7); 
		printf(" %-28s ", "  3. TOP 10 VAT TU CO DOANH");
        gotoxy(TX + 2, TY + 8); 
		printf(" %-28s ", "     THU CAO NHAT"); 
    }
}

void veDongHD(int row, PTRHOADON p, NHANVIEN* nv, bool highlight, int stt){
    if(highlight) SetColor(15, 11); 
    else SetColor(15, 9);           
    
    gotoxy(LX + 1, LY + 9 + row);
    char ngayStr[15];
    sprintf(ngayStr, "%02d/%02d/%04d", 
            p->data.ngaylap.day, p->data.ngaylap.month, p->data.ngaylap.year);
            
    char hoTen[75];
    sprintf(hoTen, "%s %s", nv->HO, nv->TEN);
    
    float tongTienThucTe = 0;
    for(int k = 0; k < p->data.dscthd.soluong; k++) {
        CT_HOADON ct = p->data.dscthd.ds[k];
        tongTienThucTe += (float)ct.SOLUONG * ct.DONGIA * (1.0f + (ct.VAT / 100.0f));
    }

    printf(" %-4d%c %-10s%c %-11s%c %-4c%c %-22s%c %12.2f",
           stt, (char)179,
           p->data.SOHD, (char)179,
           ngayStr, (char)179,
           p->data.loai, (char)179,
           hoTen, (char)179,
           tongTienThucTe);
}

int veDanhSachHD(DS_NHANVIEN &dsnv, int viTriBang, PTRHOADON &hdDangChon, NHANVIEN* &nvDangChon){
    hdDangChon = NULL;
    nvDangChon = NULL;
    int count = 0;
    
    int start = (viTriBang / PAGE_SZ) * PAGE_SZ;
    int end = start + PAGE_SZ;
    int dong = 0;
    
    for(int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;
        while(p != NULL){
            if(count >= start && count < end){
                veDongHD(dong, p, dsnv.ds[i], count == viTriBang, count + 1);
                if(count == viTriBang){
                    hdDangChon = p;
                    nvDangChon = dsnv.ds[i];
                }
                dong++;
            }
            count++;
            p = p->next;
        }
    }
    
    SetColor(15, 9);
    for(int i = dong; i < PAGE_SZ; i++){
    	gotoxy(LX + 1, LY + 9 + i);
    	printf("%-79s", " ");
	}
    if(count == 0){
        SetColor(15, 12);
        gotoxy(LX + 20, LY + 15); 
        printf("CHUA CO HOA DON NAO");
    }
    
    return count;
}

void veBangDanhSachHD(){
    veTitle(LX, LY, LW, "DANH SACH HOA DON");
    SetColor(15, 9);
    
    gotoxy(LX + 1, LY + 7);
    printf(" %-4s%c %-10s%c %-11s%c %-4s%c %-22s%c %-12s",
           "STT",(char)179,"SO HD",(char)179,
           "NGAY LAP", (char)179 ,"LOAI", (char)179,
           "NHAN VIEN LAP", (char)179, "TONG TRI GIA");

    gotoxy(LX, LY + 6); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196; 
    cout << (char)180;

    gotoxy(LX, LY + 8); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
}

void veBangInHD(){
    veTitle(LX, LY, LW, "CHI TIET HOA DON VAT TU");
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3);  printf("SO HD    : %-20s", "");
    gotoxy(LX + 42, LY + 3); printf("NGAY LAP : %-15s", "");
    gotoxy(LX + 2, LY + 5);  printf("LOAI     : %-5s", "");
    gotoxy(LX + 42, LY + 5); printf("NHAN VIEN: %-20s", "");
    
    gotoxy(LX, LY + 6); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    
    gotoxy(LX + 1, LY + 7);
    printf(" %-4s%c %-10s%c %-20s%c %-4s%c %-9s%c %-5s%c %-12s",
           "STT",(char)179,"MA VT",(char)179,
           "TEN VAT TU",(char)179,"SL",(char)179,
           "DON GIA",(char)179,"VAT",(char)179,"TRI GIA");

    gotoxy(LX, LY + 8); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    
    gotoxy(LX + 20, LY + 25); printf("%-30s", " ");
    SetColor(15, 12); 
    gotoxy(LX + 20, LY + 25); cout << "TONG TRI GIA HD: ";
}

void XemChiTietHD_PhanTrang(HOADON hd, PTRVATTU dsvt){
    int soDongTrenTrang = 15; 
    int trangHienTai = 0;
    int tongSoVT = hd.dscthd.soluong;
    int tongSoTrang = (tongSoVT - 1) / soDongTrenTrang + 1;

    float tongTrigiaToanHD = 0.0;
    for(int j = 0; j < tongSoVT; j++){
        CT_HOADON ct = hd.dscthd.ds[j];
        tongTrigiaToanHD += (float)ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);
    }

    while (true){
        SetColor(15, 9); 
        for (int r = 0; r < 15; r++){ 
            gotoxy(LX + 1, LY + 9 + r);
            printf("%-79s", " ");
        }

        int viTriBatDau = trangHienTai * soDongTrenTrang;
        int viTriKetThuc = viTriBatDau + soDongTrenTrang;
        if (viTriKetThuc > tongSoVT) viTriKetThuc = tongSoVT;

        int dong = 0;
        for (int j = viTriBatDau; j < viTriKetThuc; j++) {
            CT_HOADON ct = hd.dscthd.ds[j];
            float trigia = ct.SOLUONG * ct.DONGIA * (1 + ct.VAT / 100);

            PTRVATTU vtNode = TimKiemVatTu(dsvt, ct.MAVT); 
            char tenVTTam[50] = "Khong tim thay";
            if (vtNode != NULL) strcpy(tenVTTam, vtNode->data.TENVT);

            gotoxy(LX + 1, LY + 9 + dong);
            printf(" %-4d%c %-10s%c %-20s%c %4d%c %9.2f%c %4.2f%c %12.2f",
                   j + 1, (char)179, ct.MAVT, (char)179, tenVTTam, (char)179,
                   ct.SOLUONG, (char)179, ct.DONGIA, (char)179, ct.VAT, (char)179, trigia);
            dong++;
        }
        gotoxy(LX + 37, LY + 25);
        cout << fixed << setprecision(2) << tongTrigiaToanHD << " VND";
        // gotoxy(LX + 37, LY + 25); printf("%-20.0f VND", tongTrigiaToanHD);
        

        SetColor(15, 0);
        gotoxy(1, GY); printf("%-100s", " ");
        gotoxy(1, GY);
        cout << "Trang: " << trangHienTai + 1 << "/" << tongSoTrang 
             << " | [<-] Trang truoc | [->] Trang sau | [ESC] Thoat xem chi tiet";

        char c = _getch();
        if (c == 0 || c == -32 || (unsigned char)c == 224) {
            c = _getch();
            if (c == 75) { 
                if (trangHienTai > 0) trangHienTai--;
            }
            else if (c == 77) { 
                if (trangHienTai < tongSoTrang - 1) trangHienTai++;
            }
        }
        else if (c == 27) { 
            break;
        }
    }
}

void XuLyInHD(DS_NHANVIEN &dsnv, PTRVATTU &root){
    int viTriBang = 0;
    bool canDungLaiDanhSach = true; 
    
    while(true){
        if(canDungLaiDanhSach){
            xoaVung(LX + 1, LY + 1, LW - 2, LH - 2);
            veBangDanhSachHD(); 
            canDungLaiDanhSach = false;
        }

        PTRHOADON hdDangChon = NULL;
        NHANVIEN* nvDangChon = NULL;
        int soLuong = veDanhSachHD(dsnv, viTriBang, hdDangChon, nvDangChon);
        
        char nut = _getch();
        if(nut == 224 || nut == -32 || nut == 0){
            nut = _getch();
            if(nut == 72)
                viTriBang = (viTriBang > 0) ? viTriBang - 1 : (soLuong > 0 ? soLuong - 1 : 0);
            else if(nut == 80) 
                viTriBang = (viTriBang < soLuong - 1) ? viTriBang + 1 : 0;
        }
        else if(nut == 13){ 
            if(hdDangChon == NULL) continue;
            
            xoaVung(LX + 1, LY + 1, LW - 2, LH - 2); 
            veBangInHD(); 
            SetColor(15, 0);
            gotoxy(LX + 13, LY + 3); printf("%-20s", hdDangChon->data.SOHD);
            gotoxy(LX + 53, LY + 3); printf("%02d/%02d/%04d",
                hdDangChon->data.ngaylap.day, hdDangChon->data.ngaylap.month, hdDangChon->data.ngaylap.year);
            gotoxy(LX + 13, LY + 5); printf("%-5s", hdDangChon->data.loai == 'N' ? "NHAP" : "XUAT");
            
            char hoTenFull[75];
            sprintf(hoTenFull, "%s %s", nvDangChon->HO, nvDangChon->TEN);
            gotoxy(LX + 53, LY + 5); printf("%-20s", hoTenFull);
            XemChiTietHD_PhanTrang(hdDangChon->data, root);
            canDungLaiDanhSach = true; 
        }
        else if(nut == 27) return; 
    }
}

void veBangLietKeHD(){
    veTitle(LX, LY, LW, "BANG LIET KE HOA DON");
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3); cout << "TU NGAY: ";
    gotoxy(LX + 42, LY + 3); cout << "DEN NGAY: ";

    gotoxy(LX, LY + 6); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;

    gotoxy(LX + 1, LY + 7);
    printf(" %-4s%c %-10s%c %-11s%c %-4s%c %-22s%c %-12s",
           "STT",(char)179,"SO HD",(char)179,
           "NGAY LAP", (char)179 ,"LOAI", (char)179,
           "NHAN VIEN", (char)179, "TRI GIA");

    gotoxy(LX, LY + 8); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;

    gotoxy(LX + 20, LY + 25); printf("%-30s", " ");
//    SetColor(15, 12); cout << "TONG DOANH THU: ";
}
void XuLyThongKeHD(DS_NHANVIEN &dsnv){
    date ngayBD, ngayKT;
    
    int d, m, y;
    layNgayHienTai(d, m, y);
    ngayBD = {d, m, y};
    ngayKT = {d, m, y};
    
    while(true){
        gotoxy(SX + 3, SY + 6); SetColor(15, 0); printf("%-25s", " "); 
        gotoxy(SX + 3, SY + 6);
//        printf("%02d/%02d/%04d", ngayBD.day, ngayBD.month, ngayBD.year);
        
        gotoxy(SX + 3, SY + 6);
        if (!NhapNgayThangNam(ngayBD.day, ngayBD.month, ngayBD.year)) return;
        
        if(!KiemTraNgay(ngayBD.day, ngayBD.month, ngayBD.year)){
            SetColor(15, 12); gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: Ngay bat dau khong hop le");
            Sleep(1200); gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
            continue;
        }
        break; 
    }

    while(true){
        gotoxy(SX + 3, SY + 10); SetColor(15, 0); printf("%-25s", " "); 
        gotoxy(SX + 3, SY + 10);
//        printf("%02d/%02d/%04d", ngayKT.day, ngayKT.month, ngayKT.year);
        
        gotoxy(SX + 3, SY + 10);
        if (!NhapNgayThangNam(ngayKT.day, ngayKT.month, ngayKT.year)) 
			return;
        if(!KiemTraNgay(ngayKT.day, ngayKT.month, ngayKT.year)){
            SetColor(15, 12); 
            gotoxy(LX + 2, GY - 1); 
            printf("%-60s", "LOI: Ngay ket thuc khong hop le");
            Sleep(1500); 
            gotoxy(LX + 2, GY - 1); 
            printf("%-60s", " ");
            continue;
        }
        
        if(SoSanhNgay(ngayBD, ngayKT) > 0){
            SetColor(15, 12); 
            gotoxy(LX + 2, GY - 1); 
            printf("%-60s", "ERROR: Ngay bat dau khong duoc lon hon ngay ket thuc");
            Sleep(1700); 
            gotoxy(LX + 2, GY - 1); 
            printf("%-60s", " ");
            continue; // Sai khoang ngay thi chi can nhap lai ngayKT thoiii
        }
        break; 
    }
    SetColor(15, 9);
    gotoxy(LX + 11, LY + 3); printf("%-25s", " ");
    gotoxy(LX + 52, LY + 3); printf("%-25s", " ");
    gotoxy(LX + 11, LY + 3); printf("%02d/%02d/%04d", ngayBD.day, ngayBD.month, ngayBD.year);
    gotoxy(LX + 52, LY + 3); printf("%02d/%02d/%04d", ngayKT.day, ngayKT.month, ngayKT.year);
    
    struct HD_HopLe{
        PTRHOADON hoadon;  
        NHANVIEN* nhanvien;
    };

    int tongSoHDLoc = 0;
    for(int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;
        while(p != NULL){
            if(TrongKhoang(p->data.ngaylap, ngayBD, ngayKT)){
                tongSoHDLoc++;
            }
            p = p->next;
        }
    }

    HD_HopLe* danhSachLoc = NULL;
    if (tongSoHDLoc > 0) {
        danhSachLoc = new HD_HopLe[tongSoHDLoc];
        int idx = 0;
        for(int i = 0; i < dsnv.soluong; i++){
            PTRHOADON p = dsnv.ds[i]->dshd;
            while(p != NULL){
                if(TrongKhoang(p->data.ngaylap, ngayBD, ngayKT)){
                    danhSachLoc[idx].hoadon = p;
                    danhSachLoc[idx].nhanvien = dsnv.ds[i];
                    idx++;
                }
                p = p->next;
            }
        }
    }

    int soDongTrenTrang = 15; 
    int trangHienTai = 0;
    int tongSoTrang = (tongSoHDLoc == 0) ? 1 : (tongSoHDLoc - 1) / soDongTrenTrang + 1;

    while(true){
        SetColor(15, 9);
        for(int r = 0; r < 15; r++){
            gotoxy(LX + 1, LY + 9 + r);
            printf("%-79s", " "); 
        }

        if (tongSoHDLoc == 0) {
            SetColor(15, 12);
            gotoxy(LX + 20, LY + 15); 
            printf("KHONG CO HOA DON TRONG KHOANG THOI GIAN NAY");
        } else {
            int start = trangHienTai * soDongTrenTrang;
            int end = start + soDongTrenTrang;
            if (end > tongSoHDLoc) end = tongSoHDLoc;

            int dong = 0;
            SetColor(15, 9);
            for(int k = start; k < end; k++){
                PTRHOADON p = danhSachLoc[k].hoadon;
                NHANVIEN* nv = danhSachLoc[k].nhanvien;

                gotoxy(LX + 1, LY + 9 + dong);
                char ngayStr[15];
                sprintf(ngayStr, "%02d/%02d/%04d", p->data.ngaylap.day, p->data.ngaylap.month, p->data.ngaylap.year);
                
                char hoTen[75];
                sprintf(hoTen, "%s %s", nv->HO, nv->TEN);
                printf(" %-4d%c %-10s%c %-11s%c %-4c%c %-22s%c %12.2f",
                       k + 1, (char)179, p->data.SOHD, (char)179, ngayStr, (char)179,
                       p->data.loai, (char)179, hoTen, (char)179, p->data.trigiaHD);
                dong++;
            }
        }

        SetColor(15, 9); 
        gotoxy(1, GY); printf("%-100s", " "); 
        gotoxy(1, GY);
        cout << "Trang: " << trangHienTai + 1 << "/" << tongSoTrang 
             << " | [<-]/[->]: Chuyen trang | [ESC]: Quay lai Menu";

        char c = _getch();
        if (c == 0 || c == -32 || (unsigned char)c == 224) {
            c = _getch();
            if (c == 75) { 
                if (trangHienTai > 0) trangHienTai--;
            }
            else if (c == 77) { 
                if (trangHienTai < tongSoTrang - 1) trangHienTai++;
            }
        }
        else if (c == 27) { 
            gotoxy(1, GY); printf("%-100s", " ");
            SetColor(15, 0);
            gotoxy(1, GY);
            cout << "Mui ten LEN/XUONG: DI CHUYEN | ENTER: CHON CHE DO | ESC: THOAT MENU";
            break;
        }
    }

    if (danhSachLoc != NULL) {
        delete[] danhSachLoc;
    }
}

void XuLyTop10(DS_NHANVIEN &dsnv, PTRVATTU &root){
    date ngayBD, ngayKT;
    int d, m, y;
    layNgayHienTai(d, m, y);
    ngayBD = {d, m, y};
    ngayKT = {d, m, y};
    
    while(true){
        gotoxy(SX + 3, SY + 6); SetColor(15, 0); printf("%-25s", " "); 
        gotoxy(SX + 3, SY + 6);
//        printf("%02d/%02d/%04d", ngayKT.day, ngayKT.month, ngayKT.year);
        if (!NhapNgayThangNam(ngayBD.day, ngayBD.month, ngayBD.year)) return;
        
        if(!KiemTraNgay(ngayBD.day, ngayBD.month, ngayBD.year)){
            SetColor(15, 12); gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: Ngay bat dau khong hop le");
            Sleep(1200); gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
            continue;
        }
        break; 
    }

    while(true){
        gotoxy(SX + 3, SY + 10); SetColor(15, 0); printf("%-25s", " "); 
        gotoxy(SX + 3, SY + 10);
//        printf("%02d/%02d/%04d", ngayKT.day, ngayKT.month, ngayKT.year);
        if (!NhapNgayThangNam(ngayKT.day, ngayKT.month, ngayKT.year)) return;
        
        if(!KiemTraNgay(ngayKT.day, ngayKT.month, ngayKT.year)){
            SetColor(15, 12); gotoxy(LX + 2, GY - 1); printf("%-60s", "LOI: Ngay ket thuc khong hop le");
            Sleep(1500); gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
            continue;
        }
        
        if(SoSanhNgay(ngayBD, ngayKT) > 0){
            SetColor(15, 12); gotoxy(LX + 2, GY - 1); 
            printf("%-60s", "ERROR: Ngay bat dau khong duoc lon hon ngay ket thuc");
            Sleep(1700); gotoxy(LX + 2, GY - 1); printf("%-60s", " ");
            continue; 
        }
        break; 
    }
    
    SetColor(15, 9);
    gotoxy(LX + 11, LY + 3); printf("%02d/%02d/%04d", ngayBD.day, ngayBD.month, ngayBD.year);
    gotoxy(LX + 52, LY + 3); printf("%02d/%02d/%04d", ngayKT.day, ngayKT.month, ngayKT.year);
    
    int soVT = DemSoVatTu(root);
    if(soVT == 0){
        SetColor(15, 12);
        gotoxy(LX + 20, LY + 15); printf("CHUA CO VAT TU NAO TRONG HE THONG!");
        _getch();
        return;
    }
    
    DoanhThuVT* dsTam = new DoanhThuVT[soVT];
    int nTam = 0;
    
    for(int i = 0; i < dsnv.soluong; i++){
        PTRHOADON p = dsnv.ds[i]->dshd;
        while(p != NULL){
            if(p->data.loai == 'X' && TrongKhoang(p->data.ngaylap, ngayBD, ngayKT)){
                for(int j = 0; j < p->data.dscthd.soluong; j++){
                    CT_HOADON ct = p->data.dscthd.ds[j];
                    double tien = (double)ct.SOLUONG * ct.DONGIA * (1 + (double)ct.VAT / 100);
                    PTRVATTU node = TimKiemVatTu(root, ct.MAVT);
                    if(node == NULL) continue;
                    
                    int k;
                    for(k = 0; k < nTam; k++)
                        if(dsTam[k].nodeVT == node) break;
                        
                    if(k < nTam) dsTam[k].doanhthu += tien;
                    else{
                        dsTam[nTam].nodeVT = node;
                        dsTam[nTam].doanhthu = tien;
                        nTam++;
                    }
                }
            }
            p = p->next;
        }
    }
    for(int i = 0; i < nTam - 1; i++)
        for(int j = i + 1; j < nTam; j++)
            if(dsTam[i].doanhthu < dsTam[j].doanhthu){
                DoanhThuVT tmp = dsTam[i];
                dsTam[i] = dsTam[j];
                dsTam[j] = tmp;
            }
    SetColor(15, 9);
    for(int r = 0; r < 15; r++){
        gotoxy(LX + 1, LY + 9 + r);
        printf("%-79s", " ");
    }
    
    if(nTam == 0){
        SetColor(15, 12);
        gotoxy(LX + 15, LY + 15);
        printf("KHONG CO DU LIEU DOANH THU TRONG KHOANG THOI GIAN NAY!");
    } else {
        int gioi_han = (nTam < 10) ? nTam : 10;
        for(int i = 0; i < gioi_han; i++){
            SetColor(15, 9);
            gotoxy(LX + 1, LY + 9 + i);
            printf(" %-4d%c %-10s%c %-30s%c %15.2f",
                   i+1, (char)179,
                   dsTam[i].nodeVT->data.MAVT, (char)179,
                   dsTam[i].nodeVT->data.TENVT, (char)179,
                   dsTam[i].doanhthu);
        }
        if(nTam < 10){
            SetColor(15, 12);
            gotoxy(LX + 2, LY + 9 + nTam);
            printf("(Co %d vat tu co doanh thu trong khoang thoi gian nay)", nTam);
        }
    }
    delete[] dsTam; 
    gotoxy(1, GY); printf("%-100s", " ");
    SetColor(15, 0);
    gotoxy(1, GY);
    cout << "Nhan ESC de quay lai";
    
    while(true){
        char c = _getch();
        if(c == 27){
            gotoxy(1, GY); printf("%-100s", " ");
            SetColor(15, 0);
            gotoxy(1, GY);
            cout << "PgUp/PgDn: LEN XUONG | ENTER: CHON CHE DO | ESC: THOAT";
            break;
        }
    }
}

void veBangTop10(){
    veTitle(LX, LY, LW, "TOP 10 VAT TU CO DOANH THU CAO NHAT");
    SetColor(15, 9);
    gotoxy(LX + 2, LY + 3); cout << "TU NGAY: ";
    gotoxy(LX + 42, LY + 3); cout << "DEN NGAY: ";
    gotoxy(LX, LY + 6); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
    gotoxy(LX + 1, LY + 7);
    printf(" %-4s%c %-10s%c %-30s%c %-15s",
       "STT",(char)179,"MA VAT TU",(char)179,
       "TEN VAT TU",(char)179,"DOANH THU (VND)");

    gotoxy(LX, LY + 8); cout << (char)195;
    for(int i = 0; i < LW; i++) cout << (char)196;
    cout << (char)180;
}

void veLayOutTKHD(){
    clearScr();
    drawBox(LX, LY, LW, LH);
    drawBox(TX, TY, TW, TH);
    drawBox(SX, SY, SW, SH);

    veTitle(LX, LY, LW, "HOA DON VAT TU");
    veTitle(TX, TY, TW, "CHE DO");
    veTitle(SX, SY, SW, "DAU VAO");
    
    veCheDoTK(0);
    
    gotoxy(1, GY); printf("%-100s", " ");
    SetColor(15, 0);
    gotoxy(1, GY);
    cout << "Mui ten LEN/XUONG: DI CHUYEN | ENTER: CHON CHE DO | ESC: THOAT MENU";
}

void GiaoDienTKHD(DS_NHANVIEN &dsnv, PTRVATTU &root){
    veLayOutTKHD();
    int status = 1;      
    int cheDoHienTai = 0; 
    veBangDanhSachHD();  
    veDauVaoTK(0);
    
    while(true){
        if(status == 1){
            veCheDoTK(cheDoHienTai);
            char nut = _getch();
            
            if(nut == 224 || nut == -32 || nut == 0){
                nut = _getch();
                if(nut == 72){ //len
                    cheDoHienTai = (cheDoHienTai > 0) ? cheDoHienTai - 1 : 2;
                    xoaVung(LX + 1, LY + 1, LW - 2, LH - 2);
                    if(cheDoHienTai == 0)      veBangDanhSachHD();
                    else if(cheDoHienTai == 1) veBangLietKeHD();
                    else                       veBangTop10();
                    veDauVaoTK(cheDoHienTai == 0 ? 0 : 1);
                }
                else if(nut == 80){//xuong
                    cheDoHienTai = (cheDoHienTai < 2) ? cheDoHienTai + 1 : 0;
                    xoaVung(LX + 1, LY + 1, LW - 2, LH - 2);
                    if(cheDoHienTai == 0)      veBangDanhSachHD();
                    else if(cheDoHienTai == 1) veBangLietKeHD();
                    else                       veBangTop10();
                    veDauVaoTK(cheDoHienTai == 0 ? 0 : 1);
                }
            }
            else if(nut == 13){ 
                status = 2;
                continue;
            }
            else if(nut == 27){ 
                return;
            }
        }
        
        else if(status == 2){
            if(cheDoHienTai == 0){ 
                XuLyInHD(dsnv, root);
            }
            else if(cheDoHienTai == 1){ 
                XuLyThongKeHD(dsnv);
            }
            else if(cheDoHienTai == 2){ 
                XuLyTop10(dsnv, root);
            }
            
            status = 1;
            xoaVung(LX + 1, LY + 1, LW - 2, LH - 2);
            if(cheDoHienTai == 0)      veBangDanhSachHD();
            else if(cheDoHienTai == 1) veBangLietKeHD();
            else                       veBangTop10();
            veDauVaoTK(cheDoHienTai == 0 ? 0 : 1);
        }
    }
}
