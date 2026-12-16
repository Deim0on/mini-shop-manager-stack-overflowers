// Функція 1: Додати товар. Власник: Дмитро Н. (TL)
#include "sklad.h"

void f1_dodaty(){
    Tovar t;
    t.nazva=chytatyNazvu("Product name");
    if(znajtyIndeks(t.nazva)!=-1){
        cout<<"Error: a product with this name already exists\n";
        return;
    }
    t.cina=chytatyDouble("Price",0.01,1000000);
    t.kilkist=chytatyInt("Quantity",0,1000000);
    t.kat=chytatyKat();
    dodajTovar(t);
    Vuzol *node = new Vuzol;
    node->p.nazva = tovary[kilkistTovariv - 1].nazva;
    node->type = log_type::ADD;
    node->next = verkh;
    verkh = node;
    cout<<"Added: "<<t.nazva<<"\n";
}
