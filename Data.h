#ifndef DATA_H
#define DATA_H

#include "khaibao.h"
#include <fstream>
#include "XuLiVat_Tu.h"

//GHI FILE
//int DemSoVatTu(PTRVATTU root){
//    if (root == NULL) return 0;
//    return 1 + DemSoVatTu(root->left) + DemSoVatTu(root->right);
//}

void DuyetGhiVatTu(PTRVATTU root, ofstream &f){
    if (root != NULL){
        f << root->data.MAVT << endl;
        f << root->data.TENVT << endl;
        f << root->data.DVT << endl;
        f << root->data.SLTON << endl;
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


void GhiFileNhanVien(DS_NHANVIEN dsnv){
    ofstream f("filetest/dsnhanvien.txt", ios::out);
    if (!f.is_open()) return;

    f << dsnv.soluong << endl;

    for (int i = 0; i < dsnv.soluong; i++) {
        NHANVIEN* nv = dsnv.ds[i];
        f << nv->MANV << endl;
        f << nv->HO << endl;
        f << nv->TEN << endl;
        f << nv->PHAI << endl;
        int countHD = 0;
        for (PTRHOADON p = nv->dshd; p != NULL; p = p->next) countHD++;

        f << countHD << endl;

        for (PTRHOADON p = nv->dshd; p != NULL; p = p->next) {
            f << p->data.SOHD << endl;
            f << p->data.ngaylap.day << endl;
            f << p->data.ngaylap.month << endl;
            f << p->data.ngaylap.year << endl;
            f << p->data.loai << endl;
            f << p->data.trigiaHD << endl;
            f << p->data.dscthd.soluong << endl;

            for (int j = 0; j < p->data.dscthd.soluong; j++) {
                f << p->data.dscthd.ds[j].MAVT << endl;
                f << p->data.dscthd.ds[j].SOLUONG << endl;
                f << p->data.dscthd.ds[j].DONGIA << endl;
                f << p->data.dscthd.ds[j].VAT << endl;
            }
        }
    }
    f.close();
}

//Doc file

void DocFileVatTu(PTRVATTU &root){
    ifstream f("filetest/dsvattu.txt", ios::in);
    if (!f.is_open()) {
        cout << "=> Chua co du lieu Vat Tu (File dsvattu.txt khong ton tai)." << endl;
        return;
    }

    int n;
    f >> n;
    f.ignore(); 

    for (int i = 0; i < n; i++) {
        VATTU vt;
        f.getline(vt.MAVT, 11);
        f.getline(vt.TENVT, 50);
        f.getline(vt.DVT, 20);
        f >> vt.SLTON;
        f.ignore(); 

        ThemNodeVaoCay(root, vt); 
    }
    f.close();
}

void DocFileNhanVien(DS_NHANVIEN &dsnv) {
    ifstream f("filetest/dsnhanvien.txt", ios::in);
    if (!f.is_open()) {
        cout << "=> Chua co du lieu Nhan Vien (File dsnhanvien.txt khong ton tai)." << endl;
        return;
    }

    int soLuongFile;
    f >> soLuongFile;
    f.ignore(); 

    dsnv.soluong = 0; 

    for (int i = 0; i < soLuongFile; i++) {
        NHANVIEN* nv = new NHANVIEN; 
        nv->dshd = NULL; 

        f.getline(nv->MANV, 11);
        f.getline(nv->HO, 50);
        f.getline(nv->TEN, 20);
        f.getline(nv->PHAI, 10); 

        int countHD;
        f >> countHD;
        f.ignore(); 

        PTRHOADON pTail = NULL; 
        for (int j = 0; j < countHD; j++) {
            PTRHOADON p = new NodeHOADON;
            f.getline(p->data.SOHD, 21);
            f >> p->data.ngaylap.day;
            f >> p->data.ngaylap.month;
            f >> p->data.ngaylap.year;
            f >> p->data.loai;
            f >> p->data.trigiaHD;
            f >> p->data.dscthd.soluong;
            f.ignore(); 

            for (int k = 0; k < p->data.dscthd.soluong; k++) {
                f.getline(p->data.dscthd.ds[k].MAVT, 11);
                f >> p->data.dscthd.ds[k].SOLUONG;
                f >> p->data.dscthd.ds[k].DONGIA;
                f >> p->data.dscthd.ds[k].VAT;
                f.ignore();
            }

            p->next = NULL;
            if (nv->dshd == NULL) {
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
