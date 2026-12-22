#ifndef TIM_H
#define TIM_H
#include <iostream>
#include <string>

using namespace std;

// List Child: Tim (SLL) - Tian Nugraha (103062500182)

struct Tim {
    string idTim;
    string namaTim;
    string kapten;
    string asalKota;
    int jumlahPemain;
};

typedef struct elmTim *adrTim;

struct elmTim {
    Tim info;
    adrTim next;
};

struct ListTim {
    adrTim first;
};

void createListTim(ListTim &L);
bool isEmptyTim(ListTim L);
adrTim createElmTim(Tim data);

void insertTim(ListTim &L, adrTim p);
void deleteTim(ListTim &L, string idTim);
adrTim findTim(ListTim L, string idTim);
void showAllTim(ListTim L);
void showInfoTim(Tim data);

#endif