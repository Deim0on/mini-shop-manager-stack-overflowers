// Функція 7: Видалити товар повністю. Власник: Маркіян
// Що зробити: ввести назву, знайти індекс (znajtyIndeks), зсунути всі наступні елементи масиву вліво,
// зменшити kilkistTovariv. Перевір: перший, середній, останній, єдиний товар.
#include "sklad.h"

void f7_vydalyty(){
    string nazva = chytatyNazvu("Product name");

    int i = znajtyIndeks(nazva);
    if (i == -1) {
        cout << "Product not found\n";
        return;
    }

    string vydalena = tovary[i].nazva;

    Vuzol *node = new Vuzol;
    node->p.nazva = tovary[i].nazva;
    node->p.cina = tovary[i].cina;
    node->p.kilkist = tovary[i].kilkist;
    node->p.kat = tovary[i].kat;
    node->type = log_type::DELETE;
    node->next = verkh;
    verkh = node;

    for (int j = i; j < kilkistTovariv - 1; j++) {
        tovary[j] = tovary[j + 1];
    }
    kilkistTovariv--;
    cout << "Deleted: " << vydalena << "\n";
}
