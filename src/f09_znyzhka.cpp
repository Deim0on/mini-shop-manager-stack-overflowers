// Функція 9: Знижка X% на всю категорію. Власник: Олег
// Що зробити: chytatyKat() для категорії, chytatyInt("Discount %",1,90), зменшити ціну кожного товару цієї категорії,
// сказати, скільки товарів змінено. Кожен раз рахується від поточної ціни.
#include <cmath>
#include "sklad.h"
using namespace std;

void f9_znyzhka(){
    Kategoriya kat = chytatyKat();
    int x = chytatyInt("Discount %", 1, 90);
    
    int changed = 0; //Кількість змінених товарів
    for (int i = 0; i < kilkistTovariv; i++) {
        if (tovary[i].kat == kat) {
            double v = tovary[i].cina * (100 - x) / 100;
            tovary[i].cina = floor(v * 100 + 0.5) / 100;
            changed++;
        }
    }

    //Результат
    if (changed == 0)
        cout << "Немає товарів у цій категорії" << endl;
    else
        cout << "Товарів змінено: " << changed << endl;
}