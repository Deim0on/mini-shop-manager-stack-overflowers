#include "sklad.h"
#include <limits>

void f10_skasuvaty(){
    if(!verkh){
        cout << "Nothing to undo\n";
        return;
    }
    Vuzol *curr = verkh;
    verkh = verkh->next;
    int idx = znajtyIndeks(curr->p.nazva);
    if(idx == -1){
        Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
        dodajTovar(to_add);
        cout << "Product restored: " << curr->p.nazva << "\n";
    }
    else{
        if(curr->p.kilkist > std::numeric_limits<int>::max() - tovary[idx].kilkist){
            tovary[idx].kilkist = std::numeric_limits<int>::max();
        }
        else{
            tovary[idx].kilkist += curr->p.kilkist;
        }
        cout << "The last action was undone successfully\n";
    }
    delete curr;
}