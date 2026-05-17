#ifndef DATA_H
#define DATA_H

#include "khaibao.h"
#include <fstream>
#include "XuLiVat_Tu.h"

// GHI FILE VATTU
//int DemSoVatTu(PTRVATTU root){
//    if (root == NULL) return 0;
//    return 1 + DemSoVatTu(root->left) + DemSoVatTu(root->right);
//}
string trim(string s){
    while(!s.empty() && s.front() == ' ') s.erase(s.begin());
    while(!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}

void DuyetGhiVatTu(PTRVATTU root, ofstream &f){
    if (root != NULL){
        f << root->data.MAVT << " | "
          << root->data.TENVT << " | "
          << root->data.DVT << " | "
          << root->data.SLTON << endl;
        
        DuyetGhiVatTu(root->left, f);
        DuyetGhiVatTu(root->right, f);
    }
}

void GhiFileVatTu(PTRVATTU root){
    ofstream f("filetest/dsvattu.txt", ios::out);
    if (f.is_open()) {
        f << DemSoVatTu(root) << endl;
        DuyetGhiVatTu(root, f);
        f.close();
    }
}

// GHI FILE NHAN VIEN
void GhiFileNhanVien(DS_NHANVIEN dsnv){
    ofstream f("filetest/dsnhanvien.txt", ios::out);
    if (!f.is_open()) return;

    f << dsnv.soluong << endl;

    for (int i = 0; i < dsnv.soluong; i++) {
        NHANVIEN* nv = dsnv.ds[i];
        f << nv->MANV << " | "
          << nv->HO << " | "
          << nv->TEN << " | "
          << nv->PHAI << " | ";
        int countHD = 0;
        for (PTRHOADON p = nv->dshd; p != NULL; p = p->next) countHD++;

        f << countHD << endl;

        for (PTRHOADON p = nv->dshd; p != NULL; p = p->next) {
            f << "  "
			  << p->data.SOHD << " | "
              << p->data.ngaylap.day << "/"
              << p->data.ngaylap.month << "/"
              << p->data.ngaylap.year << " | "
              << p->data.loai << " | "
              << p->data.trigiaHD << " | "
              << p->data.dscthd.soluong << endl;

            for (int j = 0; j < p->data.dscthd.soluong; j++) {
                f << "    "
				  << p->data.dscthd.ds[j].MAVT << " | "
                  << p->data.dscthd.ds[j].SOLUONG << " | "
                  << p->data.dscthd.ds[j].DONGIA << " | "
                  << p->data.dscthd.ds[j].VAT << endl;
            }
        }
    }
    f.close();
}

// DOC FILE VATTU
void DocFileVatTu(PTRVATTU &root) {
    ifstream f("filetest/dsvattu.txt", ios::in);
    if (!f.is_open()) return;

    string line;
    if (!getline(f, line)) return; // Ð?c s? lu?ng (dòng có s? 10)
    
    while (getline(f, line)) {
        line = trim(line);
        if (line.empty()) continue;
        
        size_t p1 = line.find(" | ");
        size_t p2 = line.find(" | ", p1 + 3);
        size_t p3 = line.find(" | ", p2 + 3);

        // KI?M TRA PHÒNG TH?: N?u không d? d?u | thì b? qua dòng dó, không d? crash
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;

        VATTU vt;
        strcpy(vt.MAVT, trim(line.substr(0, p1)).c_str());
        strcpy(vt.TENVT, trim(line.substr(p1 + 3, p2 - p1 - 3)).c_str());
        strcpy(vt.DVT, trim(line.substr(p2 + 3, p3 - p2 - 3)).c_str());
        vt.SLTON = atoi(trim(line.substr(p3 + 3)).c_str());

        ThemNodeVaoCay(root, vt);
    }
    f.close();
}

// DOC FILE NHAN VIEN


void DocFileNhanVien(DS_NHANVIEN &dsnv) {
    ifstream f("filetest/dsnhanvien.txt", ios::in);
    if (!f.is_open()) return;

    string line;
    if (!getline(f, line)) return; // Ð?c s? lu?ng 12
    int soLuongFile = atoi(line.c_str());
    dsnv.soluong = 0;

    for (int i = 0; i < soLuongFile; i++) {
        if (!getline(f, line)) break;
        if (trim(line).empty()) { i--; continue; }

        size_t p1 = line.find(" | ");
        if (p1 == string::npos) continue;

        NHANVIEN* nv = new NHANVIEN;
        nv->dshd = NULL;

        size_t p2 = line.find(" | ", p1 + 3);
        size_t p3 = line.find(" | ", p2 + 3);
        size_t p4 = line.find(" | ", p3 + 3);

        if (p2 == string::npos || p3 == string::npos || p4 == string::npos) {
            delete nv; continue;
        }

        strcpy(nv->MANV, trim(line.substr(0, p1)).c_str());
        strcpy(nv->HO, trim(line.substr(p1 + 3, p2 - p1 - 3)).c_str());
        strcpy(nv->TEN, trim(line.substr(p2 + 3, p3 - p2 - 3)).c_str());
        strcpy(nv->PHAI, trim(line.substr(p3 + 3, p4 - p3 - 3)).c_str());
        int countHD = atoi(trim(line.substr(p4 + 3)).c_str());

        PTRHOADON pTail = NULL;
        for (int j = 0; j < countHD; j++) {
            if (!getline(f, line)) break;
            line = trim(line);
            size_t h1 = line.find(" | ");
            size_t h2 = line.find(" | ", h1 + 3);
            size_t h3 = line.find(" | ", h2 + 3);
            size_t h4 = line.find(" | ", h3 + 3);

            if (h1 == string::npos) continue;

            PTRHOADON p = new NodeHOADON;
            p->next = NULL;
            p->data.dscthd.soluong = 0;

            strcpy(p->data.SOHD, trim(line.substr(0, h1)).c_str());
            
            string ngayStr = trim(line.substr(h1 + 3, h2 - h1 - 3));
            size_t s1 = ngayStr.find("/");
            size_t s2 = ngayStr.find("/", s1 + 1);
            p->data.ngaylap.day = atoi(ngayStr.substr(0, s1).c_str());
            p->data.ngaylap.month = atoi(ngayStr.substr(s1 + 1, s2 - s1 - 1).c_str());
            p->data.ngaylap.year = atoi(ngayStr.substr(s2 + 1).c_str());

            p->data.loai = trim(line.substr(h2 + 3, h3 - h2 - 3))[0];
            p->data.trigiaHD = atof(trim(line.substr(h3 + 3, h4 - h3 - 3)).c_str());
            int countCT = atoi(trim(line.substr(h4 + 3)).c_str());

            for (int k = 0; k < countCT; k++) {
                if (!getline(f, line)) break;
                line = trim(line);
                size_t c1 = line.find(" | ");
                size_t c2 = line.find(" | ", c1 + 3);
                size_t c3 = line.find(" | ", c2 + 3);

                if (c1 != string::npos) {
                    strcpy(p->data.dscthd.ds[k].MAVT, trim(line.substr(0, c1)).c_str());
                    p->data.dscthd.ds[k].SOLUONG = atoi(trim(line.substr(c1 + 3, c2 - c1 - 3)).c_str());
                    p->data.dscthd.ds[k].DONGIA = atof(trim(line.substr(c2 + 3, c3 - c2 - 3)).c_str());
                    p->data.dscthd.ds[k].VAT = atof(trim(line.substr(c3 + 3)).c_str());
                    p->data.dscthd.soluong++;
                }
            }
            if (nv->dshd == NULL) nv->dshd = p; else pTail->next = p;
            pTail = p;
        }
        ThemNhanVien(dsnv, nv);
    }
    f.close();
}

#endif

