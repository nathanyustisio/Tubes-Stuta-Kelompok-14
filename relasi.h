#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "turnamen.h"
#include "tim.h"

using namespace std;

// List Relasi: Pendaftaran (SLL) - Nathan & Tian

struct Pendaftaran {
    int noDaftar;
    string tanggalDaftar;
    string statusBayar;
};

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    Pendaftaran info;
    adrTurnamen turnamen;
    adrTim tim;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
bool isEmptyRelasi(ListRelasi L);
adrRelasi createElmRelasi(Pendaftaran data, adrTurnamen T, adrTim M);

void insertRelasi(ListRelasi &L, adrRelasi R);
void deleteRelasi(ListRelasi &L, adrTurnamen T, adrTim M);
adrRelasi findRelasi(ListRelasi L, adrTurnamen T, adrTim M);

void deleteRelasiTurnamen(ListRelasi &L, adrTurnamen T);
void deleteRelasiTim(ListRelasi &L, adrTim M);

void showInfoRelasi(Pendaftaran data);
void showTimDariTurnamen(ListRelasi L, adrTurnamen T);
void showTurnamenDariTim(ListRelasi L, adrTim M);
void showTurnamenBesertaTim(ListTurnamen LT, ListRelasi LR);
void showTimBesertaTurnamen(ListTim LM, ListRelasi LR);

int countTimDariTurnamen(ListRelasi L, adrTurnamen T);
int countTurnamenDariTim(ListRelasi L, adrTim M);
int countTimTanpaTurnamen(ListTim LM, ListRelasi LR);
int countTurnamenTanpaTim(ListTurnamen LT, ListRelasi LR);

void gantiTim(adrRelasi R, adrTim Mbaru);
void gantiTurnamen(adrRelasi R, adrTurnamen Tbaru);

#endif
