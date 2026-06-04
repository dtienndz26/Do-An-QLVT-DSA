#include "khaibao.h"
#include "XuLiVat_Tu.h" 
#include "XuLiNhan_Vien.h"
#include "XuLiHoa_Don.h"
#include "Data.h"
#include "giaoDienConSole.h"
#include "MenuChinh_UI_moi.h"
#include "VATTU_undo.h"
#include "NHANVIEN_undo.h"

//123212

int main(){
    system("mode con cols=140  lines=35");
    system("color F9");
    SetConsoleOutputCP(437); 
    hideCursor();

    PTRVATTU dsvt; 
    KhoiTaoCay(dsvt);
    DocFileVatTu(dsvt);

    DS_NHANVIEN dsnv;
    dsnv.soluong = 0;
    DocFileNhanVien(dsnv);
    
    Undo_Stack undoStack; //vat tu
    Undo_StackNV undoStackNV; // nhan vien

    while(true){
		int chon = MenuChinh_UI(dsnv, dsvt);	
        switch(chon){
            case 0: // VAT TU
            	GiaoDienVatTu(dsvt, dsnv, undoStack);
                break;
            case 1: 
                GiaoDienNV(dsnv, dsvt, undoStackNV); 
                break;
            case 2:
            	GiaoDienTKHD(dsnv, dsvt);
                break;

            case 3:
                SetColor(0, 12);
                gotoxy(MX, MY + MH + 2);
                cout << "DANG LUU DU LIEU";
                
                GhiFileVatTu(dsvt);
                GhiFileNhanVien(dsnv);
                
                return 0; 
        }
    }
    return 0;
}
