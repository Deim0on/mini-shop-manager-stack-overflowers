// Функція 6: Змінити ціну товару. Власник: Василь
// Що зробити: ввести назву, знайти товар (znajtyIndeks), ввести нову додатну ціну (chytatyDouble), змінити, показати результат.
#include "sklad.h"

void f6_zminytyCinu(){
    string nazva=chytatyNazvu("Product name");

    int i=znajtyIndeks(nazva);
    if(i==-1){
        cout<<"Product not found\n";
        return;
    }

    double nova=chytatyDouble("New price",0.01,1000000);
    tovary[i].cina=nova;

    cout<<"Price updated:\n"<<tovary[i]<<"\n";
}