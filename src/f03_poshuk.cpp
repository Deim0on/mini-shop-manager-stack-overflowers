// Функція 3: Знайти товар за частиною назви без урахування регістру. Власник: Василь
// Готове: tovary[], kilkistTovariv, operator<< для Tovar, chytatyNazvu() (але вона вимагає повну назву, для пошуку
// вистачить getline(cin,s)).
// Що зробити: допоміжна функція "рядок у малі літери", перебір усіх товарів, string::find, вивід знайдених.
// Якщо нічого не знайшли, написати про це. Приклад: "NOTE" знаходить "Notebook A5".
#include "sklad.h"
#include <iomanip>

static string naMali(string s){
    for(size_t i=0;i<s.size();i++){
        if(s[i]>='A'&&s[i]<='Z'){s[i]=s[i]-'A'+'a';}
    }
    return s;
}

void f3_poshuk(){
    string zapyt;
    while(true){
        cout<<"Search query: ";
        if(!getline(cin,zapyt)){throw EofExit{};}
        size_t l = zapyt.find_first_not_of(" \t\r\n");
        if (l == string::npos) {
            cout<<"Query must not be empty\n";
            continue;
        }
        size_t r = zapyt.find_last_not_of(" \t\r\n");
        zapyt = zapyt.substr(l, r - l + 1);
        break;
    }

    string shukane=naMali(zapyt);
    bool znajdeno=false;

    for(int i=0;i<kilkistTovariv;i++){
        if(naMali(tovary[i].nazva).find(shukane)!=string::npos){
            if(!znajdeno){
                drukZagolovokTablyci();
                znajdeno=true;
            }
            cout<<setw(3)<<i+1<<" "<<tovary[i]<<"\n";
        }
    }

    if(!znajdeno){
        cout<<"No products found\n";
    }
}