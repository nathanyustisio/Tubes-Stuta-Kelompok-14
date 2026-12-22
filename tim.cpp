#include "tim.h"

void createListTim(ListTim &L) {
    L.first = NULL;
}

bool isEmptyTim(ListTim L) {
    return L.first == NULL;
}

adrTim createElmTim(Tim data) {
    adrTim p = new elmTim;
    p->info = data;
    p->next = NULL;
    return p;
}

void insertTim(ListTim &L, adrTim p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrTim q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

adrTim findTim(ListTim L, string idTim) {
    adrTim p = L.first;
    while (p != NULL) {
        if (p->info.idTim == idTim) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

void deleteTim(ListTim &L, string idTim) {
    if (L.first == NULL) {
        cout << "List tim kosong." << endl;
        return;
    }

    adrTim p = L.first;
    adrTim prev = NULL;

    while (p != NULL && p->info.idTim != idTim) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
        return;
    }

    if (prev == NULL) {
        L.first = p->next;
    } else {
        prev->next = p->next;
    }

    cout << "Tim " << p->info.namaTim << " berhasil dihapus." << endl;
    delete p;
}

void showInfoTim(Tim data) {
    cout << "ID Tim        : " << data.idTim << endl;
    cout << "Nama Tim      : " << data.namaTim << endl;
    cout << "Kapten        : " << data.kapten << endl;
    cout << "Asal Kota     : " << data.asalKota << endl;
    cout << "Jumlah Pemain : " << data.jumlahPemain << endl;
}

void showAllTim(ListTim L) {
    if (isEmptyTim(L)) {
        cout << "Data tim masih kosong." << endl;
        return;
    }

    adrTim p = L.first;
    int no = 1;
    while (p != NULL) {
        cout << "Tim #" << no << endl;
        showInfoTim(p->info);
        cout << "------------------------" << endl;
        p = p->next;
        no++;
    }
}