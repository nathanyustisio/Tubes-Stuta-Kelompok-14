#include "relasi.h"

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

bool isEmptyRelasi(ListRelasi L) {
    return L.first == NULL;
}

adrRelasi createElmRelasi(Pendaftaran data, adrTurnamen T, adrTim M) {
    adrRelasi R = new elmRelasi;
    R->info = data;
    R->turnamen = T;
    R->tim = M;
    R->next = NULL;
    return R;
}

void insertRelasi(ListRelasi &L, adrRelasi R) {     // c. insert last
    if (isEmptyRelasi(L)) {
        L.first = R;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

adrRelasi findRelasi(ListRelasi L, adrTurnamen T, adrTim M) {       // i. cek apakah turnamen T dan tim M punya relasi
    adrRelasi R = L.first;
    while (R != NULL && !(R->turnamen == T && R->tim == M)) {
        R = R->next;
    }
    return R;
}

void deleteRelasi(ListRelasi &L, adrTurnamen T, adrTim M) {     // f. hapus satu relasi (batal daftar)
    adrRelasi R = L.first;
    adrRelasi prev = NULL;

    while (R != NULL && !(R->turnamen == T && R->tim == M)) {
        prev = R;
        R = R->next;
    }

    if (R == NULL) {
        cout << "Tim " << M->info.namaTim << " tidak terdaftar di "
             << T->info.namaTurnamen << "." << endl;
        return;
    }

    if (prev == NULL) {
        L.first = R->next;
    } else {
        prev->next = R->next;
    }

    cout << "Pendaftaran " << M->info.namaTim << " di "
         << T->info.namaTurnamen << " dibatalkan." << endl;
    delete R;
}

void deleteRelasiTurnamen(ListRelasi &L, adrTurnamen T) {       // dipanggil sebelum turnamen dihapus (spek d)
    adrRelasi R = L.first;
    adrRelasi prev = NULL;

    while (R != NULL) {
        if (R->turnamen == T) {
            adrRelasi hapus = R;
            if (prev == NULL) {
                L.first = R->next;
            } else {
                prev->next = R->next;
            }
            R = R->next;
            delete hapus;
        } else {
            prev = R;
            R = R->next;
        }
    }
}

void deleteRelasiTim(ListRelasi &L, adrTim M) {     // dipanggil sebelum tim dihapus (spek e)
    adrRelasi R = L.first;
    adrRelasi prev = NULL;

    while (R != NULL) {
        if (R->tim == M) {
            adrRelasi hapus = R;
            if (prev == NULL) {
                L.first = R->next;
            } else {
                prev->next = R->next;
            }
            R = R->next;
            delete hapus;
        } else {
            prev = R;
            R = R->next;
        }
    }
}

void showInfoRelasi(Pendaftaran data) {
    cout << "No. " << data.noDaftar << " | " << data.tanggalDaftar
         << " | " << data.statusBayar;
}

void showTimDariTurnamen(ListRelasi L, adrTurnamen T) {     // l. tim yang ikut turnamen T
    cout << "Tim di turnamen " << T->info.namaTurnamen << ":" << endl;
    adrRelasi R = L.first;
    int no = 0;
    while (R != NULL) {
        if (R->turnamen == T) {
            no++;
            cout << no << ". " << R->tim->info.idTim << " - "
                 << R->tim->info.namaTim << endl;
        }
        R = R->next;
    }
    if (no == 0) {
        cout << "Belum ada tim yang mendaftar." << endl;
    }
}

void showTurnamenDariTim(ListRelasi L, adrTim M) {      // m. turnamen yang diikuti tim M
    cout << "Turnamen yang diikuti " << M->info.namaTim << ":" << endl;
    adrRelasi R = L.first;
    int no = 0;
    while (R != NULL) {
        if (R->tim == M) {
            no++;
            cout << no << ". " << R->turnamen->info.idTurnamen << " - "
                 << R->turnamen->info.namaTurnamen << endl;
        }
        R = R->next;
    }
    if (no == 0) {
        cout << "Tim ini belum mengikuti turnamen." << endl;
    }
}

void showTurnamenBesertaTim(ListTurnamen LT, ListRelasi LR) {       // n. setiap turnamen beserta tim dan info relasinya
    if (isEmptyTurnamen(LT)) {
        cout << "Data turnamen masih kosong." << endl;
        return;
    }

    adrTurnamen P = LT.first;
    while (P != NULL) {
        cout << P->info.idTurnamen << " - " << P->info.namaTurnamen
             << " (" << countTimDariTurnamen(LR, P) << "/"
             << P->info.maksTim << " tim)" << endl;

        adrRelasi R = LR.first;
        bool ada = false;
        while (R != NULL) {
            if (R->turnamen == P) {
                cout << "   - " << R->tim->info.namaTim << " [";
                showInfoRelasi(R->info);
                cout << "]" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "   (belum ada tim)" << endl;
        }
        P = P->next;
    }
}

void showTimBesertaTurnamen(ListTim LM, ListRelasi LR) {        // o. setiap tim beserta turnamen dan info relasinya
    if (isEmptyTim(LM)) {
        cout << "Data tim masih kosong." << endl;
        return;
    }

    adrTim p = LM.first;
    while (p != NULL) {
        cout << p->info.idTim << " - " << p->info.namaTim << endl;

        adrRelasi R = LR.first;
        bool ada = false;
        while (R != NULL) {
            if (R->tim == p) {
                cout << "   - " << R->turnamen->info.namaTurnamen << " [";
                showInfoRelasi(R->info);
                cout << "]" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "   (belum ikut turnamen)" << endl;
        }
        p = p->next;
    }
}

int countTimDariTurnamen(ListRelasi L, adrTurnamen T) {     // p. jumlah tim di turnamen T
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->turnamen == T) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countTurnamenDariTim(ListRelasi L, adrTim M) {      // q. jumlah turnamen yang diikuti tim M
    int jumlah = 0;
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->tim == M) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countTimTanpaTurnamen(ListTim LM, ListRelasi LR) {      // r. jumlah tim yang belum ikut turnamen

    int jumlah = 0;
    adrTim p = LM.first;
    while (p != NULL) {
        if (countTurnamenDariTim(LR, p) == 0) {
            jumlah++;
        }
        p = p->next;
    }
    return jumlah;
}

int countTurnamenTanpaTim(ListTurnamen LT, ListRelasi LR) {     // s. jumlah turnamen yang belum punya tim
    int jumlah = 0;
    adrTurnamen P = LT.first;
    while (P != NULL) {
        if (countTimDariTurnamen(LR, P) == 0) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

void gantiTim(adrRelasi R, adrTim Mbaru) {      // t. ganti tim pada relasi R
    R->tim = Mbaru;
}

void gantiTurnamen(adrRelasi R, adrTurnamen Tbaru) {        // t. ganti turnamen pada relasi R
    R->turnamen = Tbaru;
}
