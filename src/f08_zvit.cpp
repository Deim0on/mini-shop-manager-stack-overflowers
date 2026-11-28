// Функція 8: Звіт. Власник: Олег
// Що зробити: рекурсивна функція загальної вартості складу (ціна*кількість), умова зупинки: товарів не залишилось.
// Вивести вартість з двома цифрами після коми і список товарів, яких менше 5 штук.
#include <iomanip>
#include "sklad.h"
using namespace std;

 double vartist(int i){
        if(i==kilkistTovariv) return 0;
        return (tovary[i].cina*tovary[i].kilkist)+vartist(i+1);
    }
void f8_zvit(){
   if(kilkistTovariv==0){   //Немає товарів на складі
        cout <<"Склад порожній" <<endl;
        return;
    }

    cout<<fixed<<setprecision(2);
    cout <<"Звіт: " <<endl;
    cout <<"Загальна вартість: " << vartist(0) <<endl;
    cout <<"Товари, яких менше 5 штук: " <<endl;

    int count=0; //Товари, яких менше 5 штук
    for(int i=0;i<kilkistTovariv;i++){ 
        if(tovary[i].kilkist<5){
            cout<<tovary[i]<<endl;
            count++;
        }
    }

    if(count==0){ //Якщо немає товару
        cout <<"Товарів немає " <<endl;
    }
}