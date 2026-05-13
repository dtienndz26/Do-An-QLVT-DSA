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
void DocFileVatTu(PTRVATTU &root){
    ifstream f("filetest/dsvattu.txt", ios::in);
    if (!f.is_open()) {
        cout << "=> Chua co du lieu Vat Tu." << endl;
        return;
    }
    
    string line;
    // Bo qua dong dau tien (so luong)
    getline(f, line);
    
    while(getline(f, line)){
        if(line.empty()) continue;
        
        int pos1 = line.find(" | ");
        if(pos1 == string::npos) continue;
        
        int pos2 = line.find(" | ", pos1 + 3);
        if(pos2 == string::npos) continue;
        
        int pos3 = line.find(" | ", pos2 + 3);
        if(pos3 == string::npos) continue;
        
        VATTU vt;
        
        string mavt  = line.substr(0, pos1);
        string tenvt = line.substr(pos1 + 3, pos2 - pos1 - 3);
        string dvt   = line.substr(pos2 + 3, pos3 - pos2 - 3);
        string slton = line.substr(pos3 + 3);
        
        strcpy(vt.MAVT,  mavt.c_str());
        strcpy(vt.TENVT, tenvt.c_str());
        strcpy(vt.DVT,   dvt.c_str());
        vt.SLTON = atoi(slton.c_str());
        
        ThemNodeVaoCay(root, vt);
    }
    f.close();
}

// DOC FILE NHAN VIEN
string trim(string s){
    while(!s.empty() && s.front() == ' ') s.erase(s.begin());
    while(!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}

void DocFileNhanVien(DS_NHANVIEN &dsnv){
    ifstream f("filetest/dsnhanvien.txt", ios::in);
    if (!f.is_open()){
        cout << "=> Chua co du lieu Nhan Vien." << endl;
        return;
    }

    string line;
    int soLuongFile;

    // Doc so luong nhan vien
    getline(f, line);
    soLuongFile = atoi(line.c_str());
    dsnv.soluong = 0;

    for (int i = 0; i < soLuongFile; i++){
        NHANVIEN* nv = new NHANVIEN;
        nv->dshd = NULL;

        // Doc dong nhan vien
        getline(f, line);
        if(line.empty()){ i--; continue; }

        // Tách theo " | "
        int p1 = line.find(" | ");
        int p2 = line.find(" | ", p1+3);
        int p3 = line.find(" | ", p2+3);
        int p4 = line.find(" | ", p3+3);

        // trim : xoa khoang trang
		strcpy(nv->MANV,  trim(line.substr(0, p1)).c_str());
        strcpy(nv->HO,    trim(line.substr(p1+3, p2-p1-3)).c_str());
        strcpy(nv->TEN,   trim(line.substr(p2+3, p3-p2-3)).c_str());
        strcpy(nv->PHAI,  trim(line.substr(p3+3, p4-p3-3)).c_str());
        int countHD = atoi(trim(line.substr(p4+3)).c_str());

        PTRHOADON pTail = NULL;

        for (int j = 0; j < countHD; j++){
            PTRHOADON p = new NodeHOADON;
            p->next = NULL;
            p->data.dscthd.soluong = 0;

            // Doc dong hoa don ( co 2 dau cach)
            getline(f, line);

            // bo khoang trang dau
            int start = 0;
            while(start < line.size() && line[start] == ' ') start++;
            line = line.substr(start);

            // Tach theo " | "
            int h1 = line.find(" | ");
            int h2 = line.find(" | ", h1+3);
            int h3 = line.find(" | ", h2+3);
            int h4 = line.find(" | ", h3+3);

            strcpy(p->data.SOHD, trim(line.substr(0, h1)).c_str());

            // Tach ngay thang nam (dd/mm/yyyy)
            string ngay = trim(line.substr(h1+3, h2-h1-3));
            int s1 = ngay.find("/");
            int s2 = ngay.find("/", s1+1);
            p->data.ngaylap.day = atoi(ngay.substr(0, s1).c_str());
            p->data.ngaylap.month = atoi(ngay.substr(s1+1, s2-s1-1).c_str());
            p->data.ngaylap.year = atoi(ngay.substr(s2+1).c_str());

            p->data.loai = trim(line.substr(h2+3, h3-h2-3))[0];
            p->data.trigiaHD = atof(trim(line.substr(h3+3, h4-h3-3)).c_str());
            int countCT = atoi(trim(line.substr(h4+3)).c_str());

            // Doc tung chi tiet hoa don ( co 4 dau cach dau )
            for (int k = 0; k < countCT; k++){
                getline(f, line);

                // Bo khoang trang dau
                int st = 0;
                while(st < line.size() && line[st] == ' ') st++;
                line = line.substr(st);

                int c1 = line.find(" | ");
                int c2 = line.find(" | ", c1+3);
                int c3 = line.find(" | ", c2+3);

                strcpy(p->data.dscthd.ds[k].MAVT,
                    trim(line.substr(0, c1)).c_str());
                p->data.dscthd.ds[k].SOLUONG =
                    atoi(trim(line.substr(c1+3, c2-c1-3)).c_str());
                p->data.dscthd.ds[k].DONGIA =
                    atof(trim(line.substr(c2+3, c3-c2-3)).c_str());
                p->data.dscthd.ds[k].VAT =
                    atof(trim(line.substr(c3+3)).c_str());
                p->data.dscthd.soluong++;
            }

            // THem vao danh sach hoa don
            if (nv->dshd == NULL){
                nv->dshd = p;
                pTail = p;
            } else {
                pTail->next = p;
                pTail = p;
            }
        }
        ThemNhanVien(dsnv, nv);
    }
    f.close();
}

#endif

