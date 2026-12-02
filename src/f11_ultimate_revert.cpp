// Функція 11: Скасувати останню операцію (SELL, DELETE, RESTOCK, PRICE_CHANGE, DISCOUNT). Власник: Іван
#include "sklad.h"
#include <limits>

void f11_ultimate_revert(){
    if(!verkh){
        cout << "Nothing to undo\n";
        return;
    }
    Vuzol *curr = verkh;
    verkh = verkh->next;
    int idx = znajtyIndeks(curr->p.nazva);
    switch(curr->type){
        case log_type::SELL:{
            if(idx == -1){
                Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
                dodajTovar(to_add);
                cout << "Product restored: " << curr->p.nazva << "\n";
            }
            else{
                if(curr->p.kilkist > std::numeric_limits<int>::max() - tovary[idx].kilkist){
                    tovary[idx].kilkist = std::numeric_limits<int>::max();
                }
                else{
                    tovary[idx].kilkist += curr->p.kilkist;
                }
                cout << "The sale of the product " << curr->p.nazva << " was reverted succesfully\n";
            }
            break;
        }
        case log_type::DELETE:{
            if(idx == -1){
                Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
                dodajTovar(to_add);
                cout << "Product restored: " << curr->p.nazva << "\n";
            }
            else{
                cout << "Product already exists: " << curr->p.nazva << "\n";
            }
            break;
        }
        case log_type::RESTOCK:
            if(idx == -1){
                cout << "Product no longer exists: " << curr->p.nazva << "\n";
            }
            else{
                if(tovary[idx].kilkist < curr->p.kilkist){
                    tovary[idx].kilkist = 0;
                }
                else{
                    tovary[idx].kilkist -= curr->p.kilkist;
                }
                cout << "Restock undone for: " << curr->p.nazva << "\n";
            }
            break;
        case log_type::PRICE_CHANGE:
            if(idx == -1){
                cout << "Product no longer exists: " << curr->p.nazva << "\n";
            }
            else{
                tovary[idx].cina = curr->p.cina;
                cout << "Price restored for: " << curr->p.nazva << "\n";
            }
            break;
        case log_type::DISCOUNT:{
            Kategoriya kat = curr->p.kat;
            int x = curr->discount;
            for (int i = 0; i < kilkistTovariv; i++) {
                if (tovary[i].kat == kat) {
                    double v = tovary[i].cina * 100 /(100 - x);
                    double rounded = (long long)(v * 100 + 0.5) / 100.0;
                    if (rounded < 0.01)
                        rounded = 0.01; //Мінімальна ціна
                    if (rounded > 1000000.0)
                        rounded = 1000000.0;
                    tovary[i].cina = rounded;
                }
            }
            cout << "Discount undone for category: " << nazvaKat(kat) << "\n";
            break;
        }
        case log_type::ADD:
        case log_type::RESTORED:
            break;
    }
    delete curr;
}
