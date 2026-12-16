#include "sklad.h"
#include <iomanip>

Tovar*tovary=new Tovar[2];
int kilkistTovariv=0;
int mistkist=2;
Vuzol*verkh=nullptr;

string nazvaKat(Kategoriya k){
    if(k==PAPER){return "PAPER";}
    if(k==WRITING){return "WRITING";}
    return "OTHER";
}

// Один рядок таблиці: назва, ціна, кількість, категорія
ostream&operator<<(ostream&out,const Tovar&t){
    out<<left<<setw(22)<<t.nazva<<" ";
    out<<right<<fixed<<setprecision(2)<<setw(10)<<t.cina<<" ";
    out<<setw(10)<<t.kilkist<<"  ";
    out<<left<<setw(8)<<nazvaKat(t.kat)<<right;
    return out;
}

void drukZagolovokTablyci(){
    cout<<left<<setw(4)<<"#"<<setw(22)<<"Name"<<" ";
    cout<<right<<setw(10)<<"Price"<<" "<<setw(10)<<"Qty"<<"  ";
    cout<<left<<setw(8)<<"Category"<<right<<"\n";
    cout<<string(58,'-')<<"\n";
}

void dodajTovar(const Tovar&t){
    if(kilkistTovariv==mistkist){
        int novaMistkist=(mistkist==0)?2:mistkist*2;
        Tovar*novyj=new Tovar[novaMistkist];
        for(int i=0;i<kilkistTovariv;i++){novyj[i]=tovary[i];}
        delete[]tovary;
        tovary=novyj;
        mistkist=novaMistkist;
        cout<<"[array grown to "<<mistkist<<" slots]\n";
    }
    tovary[kilkistTovariv]=t;
    kilkistTovariv++;
}

// малі літери лише для порівняння, локальна допоміжна функція
static string malenki(string s){
    for(size_t i=0;i<s.size();i++){
        if(s[i]>='A'&&s[i]<='Z'){s[i]=s[i]-'A'+'a';}
    }
    return s;
}

int znajtyIndeks(const string&nazva){
    string shukane=malenki(nazva);
    for(int i=0;i<kilkistTovariv;i++){
        if(malenki(tovary[i].nazva)==shukane){return i;}
    }
    return -1;
}

void ochystyty(){
    delete[]tovary;
    tovary=nullptr;
    kilkistTovariv=0;
    mistkist=0;
    while(verkh!=nullptr){
        Vuzol*staryj=verkh;
        verkh=verkh->next;
        delete staryj;
    }
}
