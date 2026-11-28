// Функція 10: Скасувати останній продаж. Власник: Іван
// Що зробити: pop верхнього вузла стека verkh, повернути кількість на склад (ціна лишається поточною, не міняється).
// Історія порожня, то сказати про це. Скасовувати можна послідовно до порожнього стека.
// Якщо товар уже видалили, то відновити його через dodajTovar з даних запису Prodazh.
#include "sklad.h"

void f10_skasuvaty(){
    if(!verkh){
        cout << "Nothig to undo\n";
        return;
    }
    Vuzol *curr = verkh;
    verkh = verkh->next;
    int idx = znajtyIndeks(curr->p.nazva);
    if(idx == -1){
        Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
        dodajTovar(to_add);
    }
    else{
        tovary[idx].kilkist += curr->p.kilkist;
    }
    cout << "The last action wan undone succesfully\n";
    delete curr;
}
