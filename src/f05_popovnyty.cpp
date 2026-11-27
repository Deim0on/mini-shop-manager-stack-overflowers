// Функція 5: Поповнити склад. Власник: Маркіян
// Що зробити: ввести назву, знайти товар (znajtyIndeks), ввести кількість більше нуля, додати до наявної.
#include "sklad.h"

void f5_popovnyty(){
    string nazva = chytatyNazvu("Product name");

    int i = znajtyIndeks(nazva);
    if (i == -1) {
        cout << "Product not found\n";
        return;
    }

    int k = chytatyInt("Quantity to add", 1, 1000000);

    tovary[i].kilkist += k;

    cout << "Restocked: " << tovary[i].nazva << ", new quantity: " << tovary[i].kilkist << "\n";
}
