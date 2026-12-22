#include "turnamen.h"

void createListTurnamen(ListTurnamen &L) {
    L.first = NULL;
}

bool isEmptyTurnamen(ListTurnamen L) {
    return L.first == NULL;
}

adrTurnamen createElmTurnamen(Turnamen data) {
    adrTurnamen P = new elmTurnamen;
    P->info = data;
    P->next = NULL;
    return P;
}

void insertTurnamen(ListTurnamen &L, adrTurnamen P) {      // insert last
    if (isEmptyTurnamen(L)) {
        L.first = P;
    } else {
        adrTurnamen Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrTurnamen findTurnamen(ListTurnamen L, string idTurnamen) {
    adrTurnamen P = L.first;
    while (P != NULL && P->info.idTurnamen != idTurnamen) {
        P = P->next;
    }
    return P;
}

void deleteTurnamen(ListTurnamen &L, string idTurnamen) {
    adrTurnamen P = findTurnamen(L, idTurnamen);
    if (P == NULL) {
        cout << "Turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
        return;
    }

    if (P == L.first) {
        L.first = P->next;
    } else {
        adrTurnamen prec = L.first;
        while (prec->next != P) {
            prec = prec->next;
        }
        prec->next = P->next;
    }

    P->next = NULL;
    cout << "Turnamen " << P->info.namaTurnamen << " berhasil dihapus." << endl;
    delete P;
}

void showInfoTurnamen(Turnamen data) {
    cout << "ID Turnamen   : " << data.idTurnamen << endl;
    cout << "Nama Turnamen : " << data.namaTurnamen << endl;
    cout << "Game          : " << data.game << endl;
    cout << "Maksimal Tim  : " << data.maksTim << endl;
}

void showAllTurnamen(ListTurnamen L) {
    if (isEmptyTurnamen(L)) {
        cout << "Data turnamen masih kosong." << endl;
        return;
    }

    adrTurnamen P = L.first;
    int i = 1;
    while (P != NULL) {
        cout << "[" << i << "]" << endl;
        showInfoTurnamen(P->info);
        cout << endl;
        P = P->next;
        i++;
    }
}