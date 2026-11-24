// Функція 3: Знайти товар за частиною назви без урахування регістру. Власник: Василь
// Приклад: "NOTE" знаходить "Notebook A5".
#include "sklad.h"
#include <iomanip>
#include <cstdlib>

// малі літери лише для порівняння
static string malenki(string s){
    for(size_t i=0;i<s.size();i++){
        if(s[i]>='A'&&s[i]<='Z'){s[i]=s[i]-'A'+'a';}
    }
    return s;
}

void f3_poshuk(){
    string shukane;
    while(true){
        cout<<"Search text: ";
        if(!getline(cin,shukane)){exit(0);}
        if(!shukane.empty()){break;}
        cout<<"Error: enter a search text\n";
    }
    shukane=malenki(shukane);

    int znajdeno=0;
    for(int i=0;i<kilkistTovariv;i++){
        if(malenki(tovary[i].nazva).find(shukane)==string::npos){continue;}
        if(znajdeno==0){
            cout<<left<<setw(4)<<"#"<<setw(22)<<"Name";
            cout<<right<<setw(10)<<"Price"<<setw(8)<<"Qty"<<"  ";
            cout<<left<<setw(8)<<"Category"<<right<<"\n";
            cout<<string(54,'-')<<"\n";
        }
        cout<<setw(3)<<i+1<<" "<<tovary[i]<<"\n";
        znajdeno++;
    }
    if(znajdeno==0){
        cout<<"No products found\n";
    } else {
        cout<<"Found: "<<znajdeno<<"\n";
    }
}
