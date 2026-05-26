#include "khaibao.h"
#include "XuLiVat_Tu.h" 
#include "XuLiNhan_Vien.h"
#include "XuLiHoa_Don.h"
#include "Data.h"
#include "giaoDienConSole.h"
#include "MenuChinh_UI_moi.h"
<<<<<<< HEAD
//123
=======

//123212
>>>>>>> c53ac7ed2de952d28a465f744eb0f98386bedf44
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

    while(true){
		int chon = MenuChinh_UI(dsnv, dsvt);	
        switch(chon){
            case 0: // VAT TU
            	GiaoDienVatTu(dsvt, dsnv);
                break;
            case 1: 
                GiaoDienNV(dsnv, dsvt); 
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
