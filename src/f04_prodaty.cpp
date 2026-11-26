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
