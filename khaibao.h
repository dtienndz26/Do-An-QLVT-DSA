#ifndef KHAIBAO_H
#define KHAIBAO_H

#pragma once

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdio.h>
#include <iomanip>
#include <conio.h>

using namespace std;

// ctruc vat tu(cay nhi phan)
struct VATTU{
    char MAVT[11];
    char TENVT[50];
    char DVT[20];
    int SLTON; 
};

struct NodeVATTU{
    VATTU data;
    NodeVATTU* left; 
    NodeVATTU* right; 
};
typedef NodeVATTU* PTRVATTU; 

// ctruc chi tiet hoa don(mang tuyen tinh)
#define MAX_CT 20
struct CT_HOADON{
    char MAVT[11];
    int SOLUONG;
    float DONGIA;
    float VAT;
};

struct DS_CT_HOADON{
    int soluong; 
    CT_HOADON ds[MAX_CT];
};

// ctruc hoa don(dslk don)
struct date{
    int day; 
	int month; 
	int year;
};

struct HOADON{
    char SOHD[21];
    date ngaylap;
    char loai;
    float trigiaHD;
    DS_CT_HOADON dscthd;
};

struct NodeHOADON {
    HOADON data;
    NodeHOADON* next;
};
typedef NodeHOADON* PTRHOADON; 

// ctruc nhan vien(mang con tro)
#define MAX_NV 500
struct NHANVIEN {
    char MANV[11];
    char HO[50];
    char TEN[20];
    char PHAI[5];
    PTRHOADON dshd;
};

struct DS_NHANVIEN {
    int soluong; 
    NHANVIEN* ds[MAX_NV]; 
};

// ctruc thong ke top 10 doanh thu (Mang tam)
struct DoanhThuVT {
    char MAVT[11];
    float doanhthu;
};

#endif
