// ЗАГЛУШКА, яка вже працює. Власник: Маркіян, він доробляє і замінює.
// TODO (Маркіян): не приймати "12abc" і "2.5" як ціле число, порожній рядок, кому замість крапки,
//                 надто довгий ввід, і щоб Ctrl+D / кінець вводу не зациклювали програму.
#include "sklad.h"
#include <cstdlib>

int chytatyInt(const string&pidkazka,int min,int max){
    int x;
    while(true){
        cout<<pidkazka<<" ["<<min<<".."<<max<<"]: ";
        if(cin>>x&&x>=min&&x<=max){
            cin.ignore(1000,'\n');
            return x;
        }
        if(cin.eof()){exit(0);}
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Error: enter an integer from "<<min<<" to "<<max<<"\n";
    }
}

double chytatyDouble(const string&pidkazka,double min,double max){
    double x;
    while(true){
        cout<<pidkazka<<" ["<<min<<".."<<max<<"]: ";
        if(cin>>x&&x>=min&&x<=max){
            cin.ignore(1000,'\n');
            return x;
        }
        if(cin.eof()){exit(0);}
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Error: enter a number from "<<min<<" to "<<max<<"\n";
    }
}

// Назва: латиниця, цифри, пробіли, від 1 до 22 символів (довше не влізе в таблицю)
string chytatyNazvu(const string&pidkazka){
    string s;
    while(true){
        cout<<pidkazka<<": ";
        if(!getline(cin,s)){exit(0);}
        int pogano=0;
        for(size_t i=0;i<s.size();i++){
            char c=s[i];
            int bukva=(c>='a'&&c<='z')||(c>='A'&&c<='Z');
            int cyfra=(c>='0'&&c<='9');
            if(!bukva&&!cyfra&&c!=' '){pogano=1;}
        }
        if(s.empty()||s.size()>22||pogano){
            cout<<"Error: 1-22 characters, Latin letters, digits and spaces only\n";
        } else {
            return s;
        }
    }
}

Kategoriya chytatyKat(){
    int k=chytatyInt("Category (1=PAPER 2=WRITING 3=OTHER)",1,3);
    if(k==1){return PAPER;}
    if(k==2){return WRITING;}
    return OTHER;
}
