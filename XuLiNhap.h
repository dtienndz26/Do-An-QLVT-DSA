#pragma once

#include <iostream>
#include <conio.h>
#include <string.h>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <windows.h>
using namespace std;

const int ENTER = 13;
const int BACKSPACE = 8;
const int SPACE = 32;


extern HANDLE hCon; 

inline void gotoxy(int x, int y){
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hCon, c);
}

inline void SetColor(int background_color, int text_color){
    int color_code = background_color * 16 + text_color;
    SetConsoleTextAttribute(hCon, color_code);
}

void showCursor(){
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 40;
    ci.bVisible = TRUE;
    SetConsoleCursorInfo(hCon, &ci);
}

void hideCursor(){
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 1;
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &ci);
}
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

void layNgayHienTai(int &day, int &month, int &year){
    time_t t = time(0);
    struct tm* now = localtime(&t);
    day   = now->tm_mday;
    month = now->tm_mon + 1;  
    year  = now->tm_year + 1900; 
}

<<<<<<< HEAD
bool NhapNgayThangNam(int &day, int &month, int &year){
//    layNgayHienTai(day, month, year);
=======
bool KiemTraNgay(int day, int month, int year){
    int ngayHT, thangHT, namHT;
    layNgayHienTai(ngayHT, thangHT, namHT);

    if(year < 1900 || year > namHT) return false;
    
    if(month < 1 || month > 12) return false;
	if(year == namHT && month > thangHT) return false; // so sanh thang khi cung nam
	
    int maxDay = SoNgayTrongThang(month, year);
    if(day < 1 || day > maxDay) return false;
    if(year == namHT && month == thangHT && day > ngayHT) return false;// Chi so sanh ngay hien tai khi cung nam VA cung thang

    return true;
}

bool NhapNgayThangNam(int &day, int &month, int &year) {
    layNgayHienTai(day, month, year);
>>>>>>> c53ac7ed2de952d28a465f744eb0f98386bedf44

    // Luu/doc toa do
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hCon, &csbi);
    int startX = csbi.dwCursorPosition.X;
    int startY = csbi.dwCursorPosition.Y;

    //day
    while(true){
        // Hien thi mac dinh
//        SetColor(15, 0);
        gotoxy(startX, startY);
        printf("%02d", day);
        // Cho nhap
        gotoxy(startX, startY);
        showCursor();

        int d = 0, 
		count = 0;
        bool dung = false;
        while(true) {
            char ch = _getch();
            if(ch == 27){ hideCursor(); return false; }
            if(ch == 13) { // Enter
                if(count == 0) d = day; // giu mac dinh
                dung = true;
                break;
            }
            if(ch == 8) {
                if(count > 0) {
                    gotoxy(startX, startY);
                    printf("%-2s", " ");
                    gotoxy(startX, startY);
                    d /= 10; count--;
                    if(count > 0) printf("%d", d);
                }
                continue;
            }
            if(ch >= '0' && ch <= '9' && count < 2) {
                int chSo = ch - '0';
                int dThu = d * 10 + chSo;
                if(count == 0 && chSo > 3) continue; // so dau > 3 bo qua
                if(count == 1 && dThu > 31) continue; // > 31 bo qua
                d = dThu; count++;
                gotoxy(startX, startY);
                if(count == 1) printf("%d_", d);  // hien 1 chu so
                else           printf("%02d", d); // hien 2 chu so
                if(count == 2){ 
					dung = true; 
					break; 
				} // du 2 so tu dong sang
            }
        }
        day = d;
        // In lai chinh xac truoc khi sang thang
        gotoxy(startX, startY);
        printf("%02d/", day);
        break;
    }

    //month
    GetConsoleScreenBufferInfo(hCon, &csbi);
    int mX = csbi.dwCursorPosition.X;
    int mY = csbi.dwCursorPosition.Y;

    while(true){
    gotoxy(mX, mY);
    printf("%02d", month);
    gotoxy(mX, mY);
    showCursor();
    int m = 0, count = 0;
    bool thoat = false;
    while(true){
        char ch = _getch();
        if(ch == 27){ hideCursor(); return false; }
        if(ch == 13) {
            if(count == 0) m = month;
            break;
        }
        if(ch == 8) {
            if(count > 0) {
                gotoxy(mX, mY);
                printf("%-2s", " ");
                gotoxy(mX, mY);
                m /= 10; count--;
                if(count > 0) printf("%d_", m);
            }
            continue;
        }
        if(ch >= '0' && ch <= '9' && count < 2) {
            int chSo = ch - '0';
            int mThu = m * 10 + chSo;
            if(count == 0) {
                if(chSo == 0) continue; // khong cho nhap 0 dau
                if(chSo >= 2) {
                    // 2-9: tu them 0 truoc
                    m = chSo;
                    gotoxy(mX, mY);
                    printf("0%d", m);
                    month = m;
                    thoat = true;
                    break;
                }
                // chSo == 1: cho nhap tiep
                m = chSo; count++;
                gotoxy(mX, mY);
                printf("%d_", m);
            }
            else { // count == 1, so dau la 1
                if(mThu > 12 || mThu < 1) continue;
                m = mThu; count++;
                gotoxy(mX, mY);
                printf("%02d", m);
                break;
            }
        }
    }
	    if(!thoat) month = m;
	    gotoxy(mX, mY);
	    printf("%02d/", month);
	    break;
	}

    //year
    GetConsoleScreenBufferInfo(hCon, &csbi);
    int yX = csbi.dwCursorPosition.X;
    int yY = csbi.dwCursorPosition.Y;

    while(true){
//        SetColor(15, 0);
        gotoxy(yX, yY);
        printf("%04d", year);
        gotoxy(yX, yY);
        showCursor();

        int y = 0, count = 0;
        while(true){
            char ch = _getch();
            if(ch == 27){ 
				hideCursor(); 
				return false; 
			}
            if(ch == 13){
                if(count == 0) 
					y = year;
                break;
            }
            if(ch == 8) {
                if(count > 0) {
			        y /= 10; count--;
			        gotoxy(yX, yY);
			        printf("%-4s", " "); // xoa truoc
			        gotoxy(yX, yY);
			        if(count > 0){
			            printf("%d", y);
			            for(int i = count; i < 4; i++) printf("_");
			    	}
    			}
    			continue;
            }
            if(ch >= '0' && ch <= '9' && count < 4) {
                y = y * 10 + (ch - '0');
			    count++;
			    gotoxy(yX, yY);
			    
			    printf("%d", y);
			    for(int i = count; i < 4; i++) printf("_");
//			    if(count == 4) break;
            }
			if(ch == 13){
    			if(count == 0) 
					y = year; 
    			break;
			}
        }
        year = y;
        gotoxy(yX, yY);
        printf("%04d", year);
        break;
    }

    hideCursor();
    return true;
}

template <typename T>
string to_string(T n) {
    ostringstream oss;
    oss << n;
    return oss.str();
}

int NhapSoNguyen(){
	showCursor();
    long long n = 0;
    char ch;
    int count = 0; 
    while(true){
        ch = _getch();
        
        if(ch == 0 || ch == -32 || (unsigned char)ch == 224) {
            _getch(); 
            continue; 
        }

        if(ch >= '0' && ch <= '9'){
            if(count < 9){
                cout << ch;  
                n = n * 10 + (ch - 48); 
                count++;
            }
        }
        else if(ch == BACKSPACE){
            if(count > 0){
                cout << "\b \b"; 
                n = n / 10;   
                count--;
            }
        }
        else if(ch == ENTER){
            if(count > 0){ 
                break;
            }
        }
        else if(ch == 27){ 
            return -1; 
        }
    }
    hideCursor();
    return (int)n;
}

void NhapChuoi(char* C, int doDaiMax){
	showCursor();
    int i = (int)strlen(C); 
    if(i > 0) cout << C; 

    char ch;
    while(true) {
        ch = _getch(); 
        if(ch == 0 || ch == -32 || (unsigned char)ch == 224){
            _getch();
            continue; 
        }
        if(ch == 27){ 
            C[0] = '\0';
            return; 
        }
        if(((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) && i < doDaiMax){
            if(i == 0 || C[i - 1] == ' '){
                if (ch >= 'a' && ch <= 'z') ch -= 32; 
            } else {
                if (ch >= 'A' && ch <= 'Z') ch += 32; 
            }
            cout << ch;
            C[i++] = ch;
            C[i] = '\0';
        }
        else if(ch == ' ' && i < doDaiMax){
            if(i != 0 && C[i - 1] != ' '){
                cout << ch;
                C[i++] = ch;
                C[i] = '\0'; 
            }
        }
        else if(ch == 8 && i > 0){
            cout << "\b \b"; 
            i--;            
            C[i] = '\0'; 
        }
        else if(ch == 13){
            while(i > 0 && C[i - 1] == ' '){
                i--;
                cout << "\b \b";
            }
            if(i > 0) { 
                C[i] = '\0'; 
                break;
            }
        }
    }
    hideCursor();
}

void NhapMa(char* C, int doDaiMax){
	showCursor();
    int i = (int)strlen(C); 
    if (i > 0) cout << C;
    char ch;
    
    while (true) {
        ch = _getch(); 

        if(ch == 0 || ch == -32 || (unsigned char)ch == 224) {
            _getch(); 
            continue; 
        }

        bool Chu = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool So  = (ch >= '0' && ch <= '9');
        
        bool KTuDbiet = (ch == '-' || ch == '_');
        if((Chu || So || KTuDbiet) && i < doDaiMax){
            if(ch >= 'a' && ch <= 'z'){
                ch = ch - 32; 
            }
            cout << ch;    
            C[i] = ch;   
            i++;
        }
        else if(ch == BACKSPACE && i > 0){
            cout << "\b \b";
            i--;
            C[i] = '\0'; 
        }
        else if(ch == ENTER){
            C[i] = '\0'; 
            break;
            
        }
        else if(ch == 27){ // ESC
    		C[0] = '\0';
    		return;
		}
    }
    hideCursor();
}

char NhapLoaiHoaDon(){
	showCursor();
    char loai = '\0'; 
    
    while(true){
        char c = _getch(); 
        if (c == 13 && loai != '\0'){
            cout << endl; 
            return loai;
        }

        if (c == 8 && loai != '\0'){
            cout << "\b \b"; 
            loai = '\0';    
        }
        if(loai == '\0' && (c == 'n' || c == 'N' || c == 'x' || c == 'X')){
            loai = toupper(c); 
            cout << loai;     
        }
    }
    hideCursor();
}

char Confirm(){
	char xacNhan = '\0';
	
	while(true){
		char c = _getch(); 
        if(c == 13 && xacNhan != '\0'){
            cout << endl; 
            return xacNhan;
        }

        if(c == 8 && xacNhan != '\0'){
            cout << "\b \b"; 
            xacNhan = '\0';    
        }
        if(xacNhan == '\0' && (c == 'y' || c == 'Y' || c == 'n' || c == 'N')){
            xacNhan = toupper(c); 
            cout << xacNhan;     
        }
	}
}

float NhapSoThuc() {
    string s = "";
    bool coDau = false;
    char ch;
    while (true) {
        ch = _getch();
        if (ch >= '0' && ch <= '9') {
            cout << ch;
            s += ch;
        }
        else if (ch == '.' && !coDau) {
            cout << ch;
            s += ch;
            coDau = true;
        }
        else if (ch == BACKSPACE && !s.empty()) {
            if (s.back() == '.') coDau = false;
            cout << "\b \b";
            s.pop_back();
        }
        else if (ch == ENTER && !s.empty()) {
            break;
        }
    }
    return stof(s);
}


