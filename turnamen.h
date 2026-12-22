#ifndef TURNAMEN_H
#define TURNAMEN_H
#include <iostream>
#include <string>
using namespace std;

// List Parent: Turnamen (SLL) - Nathan Yustisio Haertanto (103062500127)

struct Turnamen {
    string idTurnamen;
    string namaTurnamen;
    string game;
    int maksTim;
};

typedef struct elmTurnamen *adrTurnamen;

struct elmTurnamen {
    Turnamen info;
    adrTurnamen next;
};

struct ListTurnamen {
    adrTurnamen first;
};

void createListTurnamen(ListTurnamen &L);
bool isEmptyTurnamen(ListTurnamen L);
adrTurnamen createElmTurnamen(Turnamen data);

void insertTurnamen(ListTurnamen &L, adrTurnamen P);
void deleteTurnamen(ListTurnamen &L, string idTurnamen);
adrTurnamen findTurnamen(ListTurnamen L, string idTurnamen);
void showAllTurnamen(ListTurnamen L);
void showInfoTurnamen(Turnamen data);

#endif