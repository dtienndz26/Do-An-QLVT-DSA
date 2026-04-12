#include "khaibao.h"
#include "XuLiVat_Tu.h" 
#include "XuLiNhan_Vien.h"
#include "XuLiHoa_Don.h"
#include "Data.h"

const char* MENU_CHINH[] = {
    "Luu va Thoat chuong trinh",
    "Quan ly Vat tu",
    "Quan ly Nhan vien",
    "Quan ly Hoa don",
    "Thong ke"
};
const int SO_MUC = sizeof(MENU_CHINH) / sizeof(MENU_CHINH[0]);
//a112222
//123123
int main() {
    PTRVATTU dsvt; 
    KhoiTaoCay(dsvt); 
    
	DS_NHANVIEN dsnv;
    dsnv.soluong = 0;
    
    DocFileVatTu(dsvt);
    DocFileNhanVien(dsnv);
    
    int chon;
    do{
    	system("cls");
        cout << "\n===============================";
        cout << "\n          MENU CHINH            ";
        cout << "\n===============================\n";
        
        for (int i = 1; i < SO_MUC; i++) {
            cout << i << ". " << MENU_CHINH[i] << endl;
        }
        cout << "0. " << MENU_CHINH[0] << endl;
        cout << "-------------------------------\n";
        
        cout << "Chon chuc nang (0-" << SO_MUC - 1 << "): "; 
        cin >> chon;
        
        if (cin.fail()){
            cin.clear(); cin.ignore(1000, '\n'); 
            cout << "=> Loi: Vui long nhap so!\n"; 
            system("pause");
            continue;
        }
//a1
        switch(chon){
            case 1: MenuVatTu(dsvt, dsnv); break;
            case 2: MenuNhanVien(dsnv); break;
            case 3: MenuHoaDon(dsnv, dsvt); break;
            case 4: MenuThongKe(dsnv, dsvt); break;
            case 0: cout << "Thoat chuong trinh\n"; break;
            default: 
                cout << "=> Lua chon sai! Vui long chon tu 0 - " << SO_MUC - 1 << endl;
                system("pause"); 
        }
    }while(chon != 0);
    
    GhiFileVatTu(dsvt);
    GhiFileNhanVien(dsnv);//
    
    return 0;
}
