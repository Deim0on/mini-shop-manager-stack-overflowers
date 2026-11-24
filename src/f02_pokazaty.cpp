// Функція 2: Показати всі товари рівною таблицею. Власник: Дмитро Н. (TL)
#include "sklad.h"
#include <iomanip>

void f2_pokazaty(){
    if(kilkistTovariv==0){
        cout<<"Warehouse is empty\n";
        return;
    }
    cout<<left<<setw(4)<<"#"<<setw(22)<<"Name";
    cout<<right<<setw(10)<<"Price"<<setw(8)<<"Qty"<<"  ";
    cout<<left<<setw(8)<<"Category"<<right<<"\n";
    cout<<string(54,'-')<<"\n";
    for(int i=0;i<kilkistTovariv;i++){
        cout<<setw(3)<<i+1<<" "<<tovary[i]<<"\n";
    }
}
