// Функція 6: Змінити ціну товару. Власник: Василь
// Що зробити: ввести назву, знайти товар (znajtyIndeks), ввести нову додатну ціну (chytatyDouble), змінити, показати результат.
#include "sklad.h"

static bool pustyj(const string&s){
    for(size_t i=0;i<s.size();i++){
        if(s[i]!=' '&&s[i]!='\t'){return false;}
    }
    return true;
}

void f6_zminytyCinu(){
    string nazva;
    while(true){
        cout<<"Product name: ";
        if(!getline(cin,nazva)){return;}
        if(!nazva.empty()&&nazva[nazva.size()-1]=='\r'){nazva.erase(nazva.size()-1);}
        if(pustyj(nazva)){
            cout<<"Name must not be empty\n";
            continue;
        }
        break;
    }

    int i=znajtyIndeks(nazva);
    if(i==-1){
        cout<<"Product not found\n";
        return;
    }

    double nova=chytatyDouble("New price",0.01,1000000);
    tovary[i].cina=nova;

    cout<<"Price updated:\n"<<tovary[i]<<"\n";
}