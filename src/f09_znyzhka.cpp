// Функція 9: Знижка X% на всю категорію. Власник: Олег
// Що зробити: chytatyKat() для категорії, chytatyInt("Discount %",1,90), зменшити ціну кожного товару цієї категорії,
// сказати, скільки товарів змінено. Кожен раз рахується від поточної ціни.
// Додає запис DISCOUNT у стек історії (verkh) для можливості скасування.
#include "sklad.h"

void f9_znyzhka(){
    Kategoriya kat = chytatyKat();
    int x = chytatyInt("Discount %", 1, 90);

    int changed = 0; //Кількість змінених товарів
    for (int i = 0; i < kilkistTovariv; i++) {
        if (tovary[i].kat == kat) {
            changed++;
        }
    }

    //Результат
    if (changed == 0) {
        std::cout << "No products in this category" << std::endl;
        return;
    }

    Vuzol *node = new Vuzol;
    node->discount = x;
    node->p.kat = kat;
    node->type = log_type::DISCOUNT;
    node->zminyCin = new ZminaCiny[changed];
    node->kilkistZmin = changed;

    int zIdx = 0;
    for (int i = 0; i < kilkistTovariv; i++) {
        if (tovary[i].kat == kat) {
            node->zminyCin[zIdx].nazva = tovary[i].nazva;
            node->zminyCin[zIdx].staraCina = tovary[i].cina;
            zIdx++;

            long long cents = (long long)(tovary[i].cina * 100.0 + 0.5);
            long long newCents = (cents * (100 - x) + 50) / 100;
            if (newCents < 1)
                newCents = 1; //Мінімальна ціна
            tovary[i].cina = newCents / 100.0;
        }
    }

    std::cout << "Products changed: " << changed << std::endl;
    node->next = verkh;
    verkh = node;
}