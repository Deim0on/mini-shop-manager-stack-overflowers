// Функція 6: Змінити ціну товару. Власник: Василь
// Що зробити: ввести назву, знайти товар (znajtyIndeks), ввести нову додатну ціну (chytatyDouble), змінити, показати результат,
// зберегти стару ціну як PRICE_CHANGE у стек історії (verkh).
#include "sklad.h"

void f6_zminytyCinu(){
    string nazva=chytatyNazvu("Product name");

    int i=znajtyIndeks(nazva);
    if(i==-1){
        cout<<"Product not found\n";
        return;
    }

    double nova=chytatyDouble("New price",0.01,1000000);
    double old_cina=tovary[i].cina;
    tovary[i].cina=nova;

    Vuzol *node = new Vuzol;
    node->p.nazva = tovary[i].nazva;
    node->p.cina = old_cina;
    node->type = log_type::PRICE_CHANGE;
    node->next = verkh;
    verkh = node;

    cout<<"Price updated:\n"<<tovary[i]<<"\n";
}