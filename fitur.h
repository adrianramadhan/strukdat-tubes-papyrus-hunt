// fitur.h
// Prototipe subprogram fitur (function dan procedure di luar primitif)
#ifndef FITUR_H
#define FITUR_H

#include "papyrus.h"

// ---------- utilitas input dan string ----------
extern bool inputHabis;
string inputTeks(const string &prompt);
bool   inputAngka(const string &prompt, int &hasil);
bool   samaString(const string &a, const string &b);

// ---------- function ----------
adrPapyrus cariPapyrusID(const ListPapyrus &L, int id);
adrPapyrus cariPapyrusJudul(const ListPapyrus &L, const string &judul);
adrClue    clueTerbuka(adrPapyrus p);
int        hitungClue(adrPapyrus p);

// ---------- data awal ----------
void isiDataAwal(ListPapyrus &L);

// ---------- fitur menu ----------
void tampilSemuaPapyrus(const ListPapyrus &L, const Pemain &pemain);
void cariPapyrus(const ListPapyrus &L);
void ambilPapyrus(const ListPapyrus &L, Queue &Q, int id);
void bacaPapyrusBerikutnya(Queue &Q, Stack &S, Pemain &pemain);
void tampilHuntAktif(const Pemain &pemain);
void periksaLokasi(Stack &S, Pemain &pemain, const string &tebakan);
void tampilAntrianTumpukan(const Queue &Q, const Stack &S);
void kelolaData(ListPapyrus &L);
void tampilHartaDitemukan(const ListPapyrus &L, const Pemain &pemain);

// ---------- pendukung ----------
void selesaikanHunt(Stack &S, Pemain &pemain);
void tampilClue(adrPapyrus p, adrClue c);
void tampilDetailPapyrus(adrPapyrus p);
void hapusPapyrus(ListPapyrus &L, int id);

#endif