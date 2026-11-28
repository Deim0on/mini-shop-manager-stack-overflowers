// Функція 8: Звіт. Власник: Олег
// Що зробити: рекурсивна функція загальної вартості складу (ціна*кількість), умова зупинки: товарів не залишилось.
// Вивести вартість з двома цифрами після коми і список товарів, яких менше 5 штук.
#include <iomanip>
#include "sklad.h"

 static double vartist(int i){
        if(i==kilkistTovariv) return 0;
        return (tovary[i].cina*tovary[i].kilkist)+vartist(i+1);
    }
void f8_zvit(){
   if(kilkistTovariv==0){   //Немає товарів на складі
        std::cout <<"Warehouse is empty" <<std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total value: " << vartist(0) <<std::endl;
    std::cout << "Products with less than 5 items: " <<std::endl;

    bool found=false; //Товари, яких менше 5 штук
    for(int i=0;i<kilkistTovariv;i++){
        if(tovary[i].kilkist<5){
            std::cout<<tovary[i]<< std::endl;
            found=true;
        }
    }

    if(!found){ //Якщо немає товару
        std::cout << "None" << std::endl;
    }
}