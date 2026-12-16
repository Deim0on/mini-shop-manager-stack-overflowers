#include "sklad.h"
#include <limits>

void f10_skasuvaty(){
    if(!verkh){
        cout << "Nothing to undo\n";
        return;
    }
    Vuzol *prev = nullptr;
    Vuzol *curr = verkh;
    while(curr && curr->type != log_type::SELL){
        prev = curr;
        curr = curr->next;
    }
    if(!curr){
        cout << "Nothing to undo\n";
        return;
    }
    if(prev){
        prev->next = curr->next;
    }
    else{
        verkh = curr->next;
    }
    int idx = znajtyIndeks(curr->p.nazva);
    if(idx == -1){
        Tovar to_add = {curr->p.nazva, curr->p.cina, curr->p.kilkist, curr->p.kat};
        dodajTovar(to_add);
        cout << "Product restored: " << curr->p.nazva << "\n";
    }
    else{
        if(curr->p.kilkist > std::numeric_limits<int>::max() - tovary[idx].kilkist){
            tovary[idx].kilkist = std::numeric_limits<int>::max();
            cout << "Warning: quantity clamped to maximum (" << std::numeric_limits<int>::max() << ")\n";
        }
        else{
            tovary[idx].kilkist += curr->p.kilkist;
        }
        cout << "Sale undone: " << curr->p.nazva << "\n";
    }
    delete curr;
}