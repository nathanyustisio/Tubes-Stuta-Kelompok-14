#include <iostream>
#include <string>
#include "turnamen.h"
#include "tim.h"
#include "relasi.h"

using namespace std;

void daftarAwal(ListRelasi &LRelasi, ListTurnamen LTurnamen, ListTim LTim,
                int no, string idT, string idM, string tanggal, string status) {
    Pendaftaran data = {no, tanggal, status};
    adrTurnamen T = findTurnamen(LTurnamen, idT);
    adrTim M = findTim(LTim, idM);
    insertRelasi(LRelasi, createElmRelasi(data, T, M));
}

void isiDataAwal(ListTurnamen &LTurnamen, ListTim &LTim, ListRelasi &LRelasi) {
    Turnamen t1 = {"TN01", "Kampus Cup", "Mobile Legends", 8};
    Turnamen t2 = {"TN02", "Liga Mahasiswa", "Valorant", 4};
    Turnamen t3 = {"TN03", "PMCC", "PUBG Mobile", 16};
    insertTurnamen(LTurnamen, createElmTurnamen(t1));
    insertTurnamen(LTurnamen, createElmTurnamen(t2));
    insertTurnamen(LTurnamen, createElmTurnamen(t3));

    Tim m1 = {"TM01", "Cihuy", "Budi", "Bandung", 5};
    Tim m2 = {"TM02", "PRX", "Udin", "Banten", 6};
    Tim m3 = {"TM03", "Tel-U Jakarta", "Jordan", "Jakarta", 5};
    Tim m4 = {"TM04", "Pinggir Jurang", "Dedi", "Medan", 7};
    insertTim(LTim, createElmTim(m1));
    insertTim(LTim, createElmTim(m2));
    insertTim(LTim, createElmTim(m3));
    insertTim(LTim, createElmTim(m4));

    daftarAwal(LRelasi, LTurnamen, LTim, 1, "TN01", "TM01", "01-12-2025", "Lunas");
    daftarAwal(LRelasi, LTurnamen, LTim, 2, "TN01", "TM02", "02-12-2025", "Lunas");
    daftarAwal(LRelasi, LTurnamen, LTim, 3, "TN02", "TM02", "03-12-2025", "Belum");
    daftarAwal(LRelasi, LTurnamen, LTim, 4, "TN02", "TM03", "04-12-2025", "Lunas");
    daftarAwal(LRelasi, LTurnamen, LTim, 5, "TN03", "TM04", "05-12-2025", "Lunas");
    daftarAwal(LRelasi, LTurnamen, LTim, 6, "TN03", "TM03", "06-12-2025", "Belum");
}

Turnamen inputTurnamen() {
    Turnamen data;
    cout << "ID Turnamen   : ";
    cin >> data.idTurnamen;
    cin.ignore();
    cout << "Nama Turnamen : ";
    getline(cin, data.namaTurnamen);
    cout << "Game          : ";
    getline(cin, data.game);
    cout << "Maksimal Tim  : ";
    cin >> data.maksTim;
    while (cin.fail() || data.maksTim <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Maksimal tim harus angka lebih dari 0. Input ulang: ";
        cin >> data.maksTim;
    }
    return data;
}

Tim inputTim() {
    Tim data;
    cout << "ID Tim        : ";
    cin >> data.idTim;
    cin.ignore();
    cout << "Nama Tim      : ";
    getline(cin, data.namaTim);
    cout << "Kapten        : ";
    getline(cin, data.kapten);
    cout << "Asal Kota     : ";
    getline(cin, data.asalKota);
    cout << "Jumlah Pemain : ";
    cin >> data.jumlahPemain;
    while (cin.fail() || data.jumlahPemain <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Jumlah pemain harus angka lebih dari 0. Input ulang: ";
        cin >> data.jumlahPemain;
    }
    return data;
}

bool pilihTurnamenTim(ListTurnamen LTurnamen, ListTim LTim, adrTurnamen &T, adrTim &M) {        // minta ID turnamen dan ID tim, lalu cari alamatnya
    string idT, idM;
    cout << "ID Turnamen : ";
    cin >> idT;
    cout << "ID Tim      : ";
    cin >> idM;
    T = findTurnamen(LTurnamen, idT);
    M = findTim(LTim, idM);
    if (T == NULL) {
        cout << "Turnamen tidak ditemukan." << endl;
        return false;
    }
    if (M == NULL) {
        cout << "Tim tidak ditemukan." << endl;
        return false;
    }
    return true;
}

void tampilMenu() {
    cout << endl;
    cout << "=== PENDAFTARAN TURNAMEN E-SPORTS ===" << endl;
    cout << "1. Tambah turnamen" << endl;
    cout << "2. Hapus turnamen" << endl;
    cout << "3. Cari turnamen" << endl;
    cout << "4. Tampilkan semua turnamen" << endl;
    cout << "5. Tambah tim" << endl;
    cout << "6. Hapus tim" << endl;
    cout << "7. Cari tim" << endl;
    cout << "8. Tampilkan semua tim" << endl;
    cout << "9. Daftarkan tim ke turnamen" << endl;
    cout << "10. Batalkan pendaftaran" << endl;
    cout << "11. Cek pendaftaran tim di turnamen" << endl;
    cout << "12. Tampilkan tim dari turnamen tertentu" << endl;
    cout << "13. Tampilkan turnamen dari tim tertentu" << endl;
    cout << "14. Tampilkan semua turnamen beserta timnya" << endl;
    cout << "15. Tampilkan semua tim beserta turnamennya" << endl;
    cout << "16. Hitung jumlah tim di turnamen tertentu" << endl;
    cout << "17. Hitung jumlah turnamen dari tim tertentu" << endl;
    cout << "18. Hitung tim yang belum ikut turnamen" << endl;
    cout << "19. Hitung turnamen yang belum punya tim" << endl;
    cout << "20. Ganti tim di turnamen tertentu" << endl;
    cout << "21. Ganti turnamen dari tim tertentu" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih: ";
}

int main() {
    ListTurnamen LTurnamen;
    ListTim LTim;
    ListRelasi LRelasi;
    createListTurnamen(LTurnamen);
    createListTim(LTim);
    createListRelasi(LRelasi);

    isiDataAwal(LTurnamen, LTim, LRelasi);

    int pilihan;
    int nomorDaftar = 7;
    string id;

    do {
        tampilMenu();
        cin >> pilihan;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }
        cout << endl;

        switch (pilihan) {
            case 1: {
                Turnamen data = inputTurnamen();
                if (findTurnamen(LTurnamen, data.idTurnamen) != NULL) {
                    cout << "ID turnamen sudah ada." << endl;
                } else {
                    insertTurnamen(LTurnamen, createElmTurnamen(data));
                    cout << "Turnamen berhasil ditambahkan." << endl;
                }
                break;
            }
            case 2: {
                cout << "Masukkan ID turnamen yang mau dihapus: ";
                cin >> id;
                adrTurnamen P = findTurnamen(LTurnamen, id);
                if (P != NULL) {
                    deleteRelasiTurnamen(LRelasi, P);
                }
                deleteTurnamen(LTurnamen, id);
                break;
            }
            case 3: {
                cout << "Masukkan ID turnamen yang dicari: ";
                cin >> id;
                adrTurnamen P = findTurnamen(LTurnamen, id);
                if (P != NULL) {
                    showInfoTurnamen(P->info);
                } else {
                    cout << "Turnamen tidak ditemukan." << endl;
                }
                break;
            }
            case 4:
                showAllTurnamen(LTurnamen);
                break;

            case 5: {
                Tim data = inputTim();
                if (findTim(LTim, data.idTim) != NULL) {
                    cout << "ID tim sudah ada." << endl;
                } else {
                    insertTim(LTim, createElmTim(data));
                    cout << "Tim berhasil ditambahkan." << endl;
                }
                break;
            }
            case 6: {
                cout << "Masukkan ID tim yang mau dihapus: ";
                cin >> id;
                adrTim Q = findTim(LTim, id);
                if (Q != NULL) {
                    deleteRelasiTim(LRelasi, Q);
                }
                deleteTim(LTim, id);
                break;
            }
            case 7: {
                cout << "Masukkan ID tim yang dicari: ";
                cin >> id;
                adrTim Q = findTim(LTim, id);
                if (Q != NULL) {
                    showInfoTim(Q->info);
                } else {
                    cout << "Tim tidak ditemukan." << endl;
                }
                break;
            }
            case 8:
                showAllTim(LTim);
                break;

            case 9: {
                adrTurnamen T;
                adrTim M;
                if (pilihTurnamenTim(LTurnamen, LTim, T, M)) {
                    if (findRelasi(LRelasi, T, M) != NULL) {
                        cout << "Tim sudah terdaftar di turnamen ini." << endl;
                    } else if (countTimDariTurnamen(LRelasi, T) >= T->info.maksTim) {
                        cout << "Kuota turnamen sudah penuh." << endl;
                    } else {
                        Pendaftaran data;
                        data.noDaftar = nomorDaftar;
                        cout << "Tanggal Daftar (dd-mm-yyyy) : ";
                        cin >> data.tanggalDaftar;
                        cout << "Status Bayar (Lunas/Belum)  : ";
                        cin >> data.statusBayar;
                        insertRelasi(LRelasi, createElmRelasi(data, T, M));
                        nomorDaftar++;
                        cout << "Tim berhasil didaftarkan." << endl;
                    }
                }
                break;
            }
            case 10: {
                adrTurnamen T;
                adrTim M;
                if (pilihTurnamenTim(LTurnamen, LTim, T, M)) {
                    deleteRelasi(LRelasi, T, M);
                }
                break;
            }
            case 11: {
                adrTurnamen T;
                adrTim M;
                if (pilihTurnamenTim(LTurnamen, LTim, T, M)) {
                    adrRelasi R = findRelasi(LRelasi, T, M);
                    if (R != NULL) {
                        cout << "Terdaftar: ";
                        showInfoRelasi(R->info);
                        cout << endl;
                    } else {
                        cout << "Tim tidak terdaftar di turnamen ini." << endl;
                    }
                }
                break;
            }
            case 12: {
                cout << "Masukkan ID turnamen: ";
                cin >> id;
                adrTurnamen P = findTurnamen(LTurnamen, id);
                if (P != NULL) {
                    showTimDariTurnamen(LRelasi, P);
                } else {
                    cout << "Turnamen tidak ditemukan." << endl;
                }
                break;
            }
            case 13: {
                cout << "Masukkan ID tim: ";
                cin >> id;
                adrTim Q = findTim(LTim, id);
                if (Q != NULL) {
                    showTurnamenDariTim(LRelasi, Q);
                } else {
                    cout << "Tim tidak ditemukan." << endl;
                }
                break;
            }
            case 14:
                showTurnamenBesertaTim(LTurnamen, LRelasi);
                break;

            case 15:
                showTimBesertaTurnamen(LTim, LRelasi);
                break;

            case 16: {
                cout << "Masukkan ID turnamen: ";
                cin >> id;
                adrTurnamen P = findTurnamen(LTurnamen, id);
                if (P != NULL) {
                    cout << "Jumlah tim di " << P->info.namaTurnamen << ": "
                         << countTimDariTurnamen(LRelasi, P) << " dari "
                         << P->info.maksTim << endl;
                } else {
                    cout << "Turnamen tidak ditemukan." << endl;
                }
                break;
            }
            case 17: {
                cout << "Masukkan ID tim: ";
                cin >> id;
                adrTim Q = findTim(LTim, id);
                if (Q != NULL) {
                    cout << "Jumlah turnamen yang diikuti " << Q->info.namaTim
                         << ": " << countTurnamenDariTim(LRelasi, Q) << endl;
                } else {
                    cout << "Tim tidak ditemukan." << endl;
                }
                break;
            }
            case 18:
                cout << "Jumlah tim yang belum ikut turnamen: "
                     << countTimTanpaTurnamen(LTim, LRelasi) << endl;
                break;

            case 19:
                cout << "Jumlah turnamen yang belum punya tim: "
                     << countTurnamenTanpaTim(LTurnamen, LRelasi) << endl;
                break;

            case 20: {
                adrTurnamen T;
                adrTim M;
                if (pilihTurnamenTim(LTurnamen, LTim, T, M)) {
                    adrRelasi R = findRelasi(LRelasi, T, M);
                    if (R == NULL) {
                        cout << "Tim tidak terdaftar di turnamen ini." << endl;
                    } else {
                        cout << "ID Tim pengganti : ";
                        cin >> id;
                        adrTim Mbaru = findTim(LTim, id);
                        if (Mbaru == NULL) {
                            cout << "Tim pengganti tidak ditemukan." << endl;
                        } else if (findRelasi(LRelasi, T, Mbaru) != NULL) {
                            cout << "Tim pengganti sudah terdaftar di turnamen ini." << endl;
                        } else {
                            gantiTim(R, Mbaru);
                            cout << "Tim berhasil diganti." << endl;
                        }
                    }
                }
                break;
            }
            case 21: {
                adrTurnamen T;
                adrTim M;
                if (pilihTurnamenTim(LTurnamen, LTim, T, M)) {
                    adrRelasi R = findRelasi(LRelasi, T, M);
                    if (R == NULL) {
                        cout << "Tim tidak terdaftar di turnamen ini." << endl;
                    } else {
                        cout << "ID Turnamen pengganti : ";
                        cin >> id;
                        adrTurnamen Tbaru = findTurnamen(LTurnamen, id);
                        if (Tbaru == NULL) {
                            cout << "Turnamen pengganti tidak ditemukan." << endl;
                        } else if (findRelasi(LRelasi, Tbaru, M) != NULL) {
                            cout << "Tim sudah terdaftar di turnamen pengganti." << endl;
                        } else if (countTimDariTurnamen(LRelasi, Tbaru) >= Tbaru->info.maksTim) {
                            cout << "Kuota turnamen pengganti sudah penuh." << endl;
                        } else {
                            gantiTurnamen(R, Tbaru);
                            cout << "Turnamen berhasil diganti." << endl;
                        }
                    }
                }
                break;
            }
            case 0:
                cout << "Program selesai." << endl;
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
                break;
        }
    } while (pilihan != 0);

    return 0;
}
