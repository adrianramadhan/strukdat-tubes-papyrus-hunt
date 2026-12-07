// ============================================================
//  fitur.h - subprogram fitur (function & procedure) di luar primitif
// ============================================================
#ifndef FITUR_H
#define FITUR_H

#include "papyrus.h"

// ---------- utilitas input / string (dibuat sendiri, tanpa library pencarian) ----------
extern bool inputHabis;                                  // true jika input berakhir (EOF)
string inputTeks(const string &prompt);
bool   inputAngka(const string &prompt, int &hasil);     // false jika bukan angka valid
bool   samaString(const string &a, const string &b);     // tanpa membedakan huruf besar/kecil

// ---------- function ----------
adrPapyrus cariPapyrusID(const ListPapyrus &L, int id);
adrPapyrus cariPapyrusJudul(const ListPapyrus &L, const string &judul);
adrClue    clueTerbuka(adrPapyrus p);
int        hitungClue(adrPapyrus p);

// ---------- procedure: data awal ----------
void isiDataAwal(ListPapyrus &L);

// ---------- procedure: fitur menu ----------
void tampilSemuaPapyrus(const ListPapyrus &L, const Pemain &pemain);           // fitur 1
void cariPapyrus(const ListPapyrus &L);                                        // fitur 2
void ambilPapyrus(const ListPapyrus &L, Queue &Q, int id);                     // fitur 3
void bacaPapyrusBerikutnya(Queue &Q, Stack &S, Pemain &pemain);                // fitur 4
void tampilHuntAktif(const Pemain &pemain);                                    // fitur 5
void periksaLokasi(Stack &S, Pemain &pemain, const string &tebakan);           // fitur 6
void tampilAntrianTumpukan(const Queue &Q, const Stack &S);                    // fitur 7
void kelolaData(ListPapyrus &L);                                               // fitur 8
void tampilHartaDitemukan(const ListPapyrus &L, const Pemain &pemain);         // fitur 9

// ---------- procedure: pendukung ----------
void selesaikanHunt(Stack &S, Pemain &pemain);
void tampilClue(adrPapyrus p, adrClue c);
void tampilDetailPapyrus(adrPapyrus p);
void hapusPapyrus(ListPapyrus &L, int id);

#endif
