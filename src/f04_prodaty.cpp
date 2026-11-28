// Функція 4: Продати товар. Власник: Іван
// Готове: znajtyIndeks(), chytatyInt(), структури Prodazh і Vuzol, глобальна вершина стека verkh.
// Що зробити: ввести назву і кількість, знайти товар (немає, то повідомити), перевірити залишок
// (мало, то відмовити з поясненням), зменшити кількість, вивести виручку, додати Prodazh у стек (push).
// Стек-функції (push) пиши тут, у цьому файлі, без STL. Скасування (pop) у f10_skasuvaty.cpp.
#include "sklad.h"

void f4_prodaty() {
    string product_name = chytatyNazvu("Product name");
    int index = znajtyIndeks(product_name);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }
    Tovar *curr = tovary + index;
    if (curr->kilkist == 0) {
        cout << "Out of stock (0 available).\n";
        return;
    }
    int number_of_products = chytatyInt("Quantity", 1, 1000000);
    if (number_of_products < 1) {
        cout << "Quantity must be at least 1.\n";
        return;
    }
    if (curr->kilkist < number_of_products) {
        cout << "Not enough in stock. Available: " << curr->kilkist << "\n";
        return;
    }
    cout << "Revenue: " << number_of_products * curr->cina << "\n";
    curr->kilkist -= number_of_products;
    Vuzol *new_order = new Vuzol;
    new_order->p.nazva = curr->nazva;
    new_order->p.cina = curr->cina;
    new_order->p.kat = curr->kat;
    new_order->p.kilkist = number_of_products;
    new_order->next = verkh;
    verkh = new_order;
}
