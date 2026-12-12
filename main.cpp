/*
 * Papyrus Treasure Hunt Simulator
 * Tugas Besar Struktur Data 2026/2027 - Kelompok 8
 * Anggota: Adrian Putra Ramadhan (103042680012), James Briliand Galela (103042400051)
 */
#include <iostream>
#include "papyrus.h"
#include "fitur.h"

using std::cout;
using std::endl;
using std::string;

static void tampilMenu() {
    cout << endl;
    cout << "=== Papyrus Treasure Hunt ===" << endl;
    cout << "1. Lihat Semua Papyrus        6. Periksa Lokasi" << endl;
    cout << "2. Cari Papyrus               7. Lihat Antrian & Tumpukan" << endl;
    cout << "3. Ambil Papyrus              8. Kelola Data" << endl;
    cout << "4. Baca Papyrus Berikutnya    9. Daftar Harta Ditemukan" << endl;
    cout << "5. Lihat Hunt Aktif           0. Keluar" << endl;
}

int main() {
    ListPapyrus L;
    Queue Q;
    Stack S;
    Pemain pemain;

    createList(L);
    createQueue(Q);
    createStack(S);
    pemain.namaPemain = "James Adrian";
    pemain.totalXP = 0;
    pemain.jumlahHarta = 0;
    pemain.huntAktif = NIL;

    isiDataAwal(L);

    int pilihan = -1;
    while (pilihan != 0 && !inputHabis) {
        tampilMenu();
        if (!inputAngka("Pilihan: ", pilihan)) {
            if (!inputHabis) {
                cout << "Pilihan tidak valid." << endl;
            }
            pilihan = -1;
            continue;
        }

        cout << endl;
        switch (pilihan) {
            case 1:
                tampilSemuaPapyrus(L, pemain);
                break;
            case 2:
                cariPapyrus(L);
                break;
            case 3: {
                int id;
                if (inputAngka("ID Papyrus: ", id)) {
                    ambilPapyrus(L, Q, id);
                } else {
                    cout << "ID harus berupa angka." << endl;
                }
                break;
            }
            case 4:
                bacaPapyrusBerikutnya(Q, S, pemain);
                break;
            case 5:
                tampilHuntAktif(pemain);
                break;
            case 6: {
                if (pemain.huntAktif == NIL) {
                    cout << "Tidak ada hunt aktif." << endl;
                } else {
                    string tebakan = inputTeks("Nama lokasi: ");
                    periksaLokasi(S, pemain, tebakan);
                }
                break;
            }
            case 7:
                tampilAntrianTumpukan(Q, S);
                break;
            case 8:
                kelolaData(L);
                break;
            case 9:
                tampilHartaDitemukan(L, pemain);
                break;
            case 0:
                cout << "Terima kasih telah bermain." << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    }

    while (!isEmptyQueue(Q)) {
        dequeue(Q);
    }
    while (!isEmptyStack(S)) {
        pop(S);
    }
    destroyList(L);
    return 0;
}
