// Функція 5: Поповнити склад. Власник: Маркіян
// Що зробити: ввести назву, знайти товар (znajtyIndeks), ввести кількість більше нуля, додати до наявної,
// додати запис RESTOCK у стек історії (verkh).
#include "sklad.h"
#include <limits>

void f5_popovnyty() {
    string nazva = chytatyNazvu("Product name");

    int i = znajtyIndeks(nazva);
    if (i == -1) {
        cout << "Product not found\n";
        return;
    }

    int k = chytatyInt("Quantity to add", 1, 1000000);

    if (tovary[i].kilkist > numeric_limits<int>::max() - k) {
        cout << "Error: quantity overflow\n";
        return;
    }
    
    tovary[i].kilkist += k;

    Vuzol *node = new Vuzol;
    node->p.nazva = tovary[i].nazva;
    node->p.kilkist = k;
    node->type = log_type::RESTOCK;
    node->next = verkh;
    verkh = node;

    cout << "Restocked: " << tovary[i].nazva << ", new quantity: " << tovary[i].kilkist << "\n";
}
