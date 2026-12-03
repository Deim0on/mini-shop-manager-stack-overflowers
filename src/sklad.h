#pragma once
#include <iostream>
#include <string>
using namespace std;

// ===== Спільні типи (пише TL, інші не змінюють без домовленості) =====

enum Kategoriya{PAPER,WRITING,OTHER};

enum class log_type{
   ADD, SELL, RESTOCK, PRICE_CHANGE, DELETE, DISCOUNT, RESTORED
};

struct Tovar{
    string nazva;
    double cina;
    int kilkist;
    Kategoriya kat;
};

// Дані про операцію для стека історії (продаж, поповнення, зміна ціни, видалення, знижка).
struct Prodazh{
    string nazva;
    int kilkist = 0;
    double cina = 0.0;      // ціна одиниці на момент операції (або стара ціна)
    Kategoriya kat = PAPER; // категорія товару (для відновлення або знижки)
};

struct ZminaCiny{
    string nazva;
    double staraCina = 0.0;
};

struct Vuzol{
    Prodazh p;
    Vuzol*next = nullptr;
    log_type type = log_type::ADD;
    int discount = 0;       // відсоток знижки (для DISCOUNT)
    ZminaCiny* zminyCin = nullptr;
    int kilkistZmin = 0;
    ~Vuzol(){ delete[] zminyCin; }
};

// ===== Склад: динамічний масив (new[], росте вдвічі) =====
extern Tovar*tovary;
extern int kilkistTovariv;   // скільки товарів зараз
extern int mistkist;         // на скільки місць виділено пам'ять

// ===== Історія операцій: стек на зв'язному списку =====
extern Vuzol*verkh;          // вершина стека, nullptr якщо історія порожня

// ===== sklad.cpp (TL) =====
string nazvaKat(Kategoriya k);
ostream&operator<<(ostream&out,const Tovar&t);
void dodajTovar(const Tovar&t);                 // додає в кінець, збільшує масив вдвічі, коли місця немає
int znajtyIndeks(const string&nazva);           // індекс товару за точною назвою (без урахування регістру) або -1
void ochystyty();                               // delete[] масиву і всіх вузлів стека, викликається при виході

// ===== vvid.cpp (Маркіян): безпечний ввід, помилка не ламає програму =====
int chytatyInt(const string&pidkazka,int min,int max);
double chytatyDouble(const string&pidkazka,double min,double max);
string chytatyNazvu(const string&pidkazka);
Kategoriya chytatyKat();

// ===== 11 функцій меню, кожна у своєму файлі =====
void f1_dodaty();         // TL
void f2_pokazaty();       // TL
void f3_poshuk();         // Василь
void f4_prodaty();        // Іван
void f5_popovnyty();      // Маркіян
void f6_zminytyCinu();    // Василь
void f7_vydalyty();       // Маркіян
void f8_zvit();           // Олег
void f9_znyzhka();        // Олег
void f10_skasuvaty();     // Іван
void f11_ultimate_revert(); // Іван
