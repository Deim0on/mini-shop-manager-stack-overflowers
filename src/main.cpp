// Mini Shop Manager 2.0 для магазину "Zoshyt". Команда Stack Overflowers.
#include "sklad.h"
#include <iomanip>

void pokazatyMenu(){
    cout<<"\n===== Zoshyt: Mini Shop Manager 2.0 =====\n";
    cout<<" 1. Add product\n";
    cout<<" 2. Show warehouse\n";
    cout<<" 3. Search product\n";
    cout<<" 4. Sell product\n";
    cout<<" 5. Restock\n";
    cout<<" 6. Change price\n";
    cout<<" 7. Delete product\n";
    cout<<" 8. Warehouse report\n";
    cout<<" 9. Category discount\n";
    cout<<"10. Undo last sale\n";
    cout<<"11. Undo last action\n";
    cout<<" 0. Exit\n";
}

int main(){
    cout<<fixed<<setprecision(2);
    int vybir=-1;
    try{
        while(vybir!=0){
            pokazatyMenu();
            vybir=chytatyInt("Your choice",0,11);
            switch(vybir){
                case 1: f1_dodaty(); break;
                case 2: f2_pokazaty(); break;
                case 3: f3_poshuk(); break;
                case 4: f4_prodaty(); break;
                case 5: f5_popovnyty(); break;
                case 6: f6_zminytyCinu(); break;
                case 7: f7_vydalyty(); break;
                case 8: f8_zvit(); break;
                case 9: f9_znyzhka(); break;
                case 10: f10_skasuvaty(); break;
                case 11: f11_ultimate_revert(); break;
                default: break;
            }
        }
    }catch(const EofExit&){
        ochystyty();
        return 0;
    }
    ochystyty();
    cout<<"Bye!\n";
    return 0;
}
