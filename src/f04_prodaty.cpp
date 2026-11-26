// Функція 4: Продати товар. Власник: Іван
// Готове: znajtyIndeks(), chytatyInt(), структури Prodazh і Vuzol, глобальна вершина стека verkh.
// Що зробити: ввести назву і кількість, знайти товар (немає, то повідомити), перевірити залишок
// (мало, то відмовити з поясненням), зменшити кількість, вивести виручку, додати Prodazh у стек (push).
// Стек-функції (push) пиши тут, у цьому файлі, без STL. Скасування (pop) у f10_skasuvaty.cpp.
#include "sklad.h"
#include<climits>
void f4_prodaty(){
    string product_name = chytatyNazvu("Введіть назву товару\n");
    int number_of_products = chytatyInt("Введіть кількість товару\n", 1, INT_MAX);
    int index = znajtyIndeks(product_name);
    if(index == -1){
        cout<<"Не знайдено товар з такою назвою.\n";
        return;
    }
    Tovar *curr = tovary + index;
    if(curr->kilkist < number_of_products){
        cout << "На складі немає достатньої кількості відповідного товару\n";
        return;;
    }
    cout <<"Виручка: " << number_of_products * curr->cina;
    curr->kilkist -= number_of_products;
    Vuzol *new_order = new Vuzol;
    new_order->p.nazva = product_name;
    new_order->p.cina = curr->cina;
    new_order->p.kat = curr->kat;
    new_order->p.kilkist = number_of_products;
    new_order->next = verkh;
    verkh = new_order;
}
