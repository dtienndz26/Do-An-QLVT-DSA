#include "khaibao.h"
#include "XuLiVat_Tu.h" 

const char* MENU_CHINH[] = {
    "Luu va Thoat chuong trinh",
    "Quan ly Vat tu",
    "Quan ly Nhan vien",
    "Quan ly Hoa don"
};
const int SO_MUC = sizeof(MENU_CHINH) / sizeof(MENU_CHINH[0]);
//a
//A1
int main() {
    PTRVATTU dsvt; 
    KhoiTaoCay(dsvt); 

    int chon;
    do{
    	system("cls");
        cout << "\n===============================";
        cout << "\n          MENU CHINH           ";
        cout << "\n===============================\n";
        
        for (int i = 1; i < SO_MUC; i++) {
            cout << i << ". " << MENU_CHINH[i] << endl;
        }
        cout << "0. " << MENU_CHINH[0] << endl;
        cout << "-------------------------------\n";
        
        cout << "Chon chuc nang (0-" << SO_MUC - 1 << "): "; 
        cin >> chon;
        
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n'); continue;
        }

        switch(chon) {
            case 1: MenuVatTu(dsvt); break;
            case 2: cout << "Dang xay dung Nhan Vien...\n"; break;
            case 3: cout << "Dang xay dung Hoa Don...\n"; break;
            case 0: cout << "Thoat chuong trinh...\n"; break;
            default: cout << "Lua chon sai!\n";
        }
    }while (chon != 0);
    
    return 0;
}
