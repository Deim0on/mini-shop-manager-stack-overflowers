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
        case log_type::ADD:{
            if(idx == -1){
                cout << "Product no longer exists: " << curr->p.nazva << "\n";
            }
            else{
                for(int j = idx; j < kilkistTovariv - 1; j++){
                    tovary[j] = tovary[j + 1];
                }
                kilkistTovariv--;
                cout << "Add undone, removed: " << curr->p.nazva << "\n";
            }
            break;
        }
        case log_type::DELETE:{
            if(idx != -1){
                cout << "Cannot restore deleted product (name already exists): " << curr->p.nazva << "\n";
            }
            else{
                Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
                dodajTovar(to_add);
                cout << "Delete undone, product restored: " << curr->p.nazva << "\n";
            }
            break;
        }
        case log_type::SELL:{
            if(idx == -1){
                Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
                dodajTovar(to_add);
                cout << "Product restored: " << curr->p.nazva << "\n";
            }
            else{
                if(curr->p.kilkist > std::numeric_limits<int>::max() - tovary[idx].kilkist){
                    tovary[idx].kilkist = std::numeric_limits<int>::max();
                    cout << "Warning: quantity clamped to maximum (" << std::numeric_limits<int>::max() << ")\n";
                }
                else{
                    tovary[idx].kilkist += curr->p.kilkist;
                }
                cout << "The sale of the product " << curr->p.nazva << " was reverted successfully\n";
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
                    cout << "Restock undone for: " << curr->p.nazva << " (clamped to 0)\n";
                }
                else{
                    tovary[idx].kilkist -= curr->p.kilkist;
                    cout << "Restock undone for: " << curr->p.nazva << "\n";
                }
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
            int restoredCount = 0;
            for (int i = 0; i < curr->kilkistZmin; i++) {
                int zIdx = znajtyIndeks(curr->zminyCin[i].nazva);
                if (zIdx != -1) {
                    tovary[zIdx].cina = curr->zminyCin[i].staraCina;
                    restoredCount++;
                }
            }
            if (restoredCount > 0) {
                cout << "Discount undone for category: " << nazvaKat(kat) << "\n";
            }
            else {
                cout << "No products to restore for category: " << nazvaKat(kat) << "\n";
            }
            break;
        }
        case log_type::RESTORED:
            break;
    }
    delete curr;
}
