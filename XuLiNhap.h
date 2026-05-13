#pragma once

#include <iostream>
#include <conio.h>
#include <string.h>
#include <sstream>
#include <windows.h>
using namespace std;

const int ENTER = 13;
const int BACKSPACE = 8;
const int SPACE = 32;


extern HANDLE hCon; 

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

template <typename T>
string to_string(T n) {
    ostringstream oss;
    oss << n;
    return oss.str();
}

int NhapSoNguyen() {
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

char NhapLoaiHoaDon() {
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


