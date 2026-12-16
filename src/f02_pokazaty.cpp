// Функція 2: Показати всі товари рівною таблицею. Власник: Дмитро Н. (TL)
#include "sklad.h"
#include <iomanip>

void f2_pokazaty(){
    if(kilkistTovariv==0){
        cout<<"Warehouse is empty\n";
        return;
    }
    drukZagolovokTablyci();
    for(int i=0;i<kilkistTovariv;i++){
        cout<<setw(3)<<i+1<<" "<<tovary[i]<<"\n";
    }
}
