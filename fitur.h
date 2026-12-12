#ifndef FITUR_H
#define FITUR_H

#include <string>
#include "papyrus.h"

extern bool inputHabis;

std::string inputTeks(const std::string &prompt);
bool inputAngka(const std::string &prompt, int &hasil);
bool samaString(const std::string &a, const std::string &b);

adrPapyrus cariPapyrusID(const ListPapyrus &L, int id);
adrPapyrus cariPapyrusJudul(const ListPapyrus &L, const std::string &judul);
adrClue clueTerbuka(adrPapyrus p);
int hitungClue(adrPapyrus p);

void isiDataAwal(ListPapyrus &L);

void tampilSemuaPapyrus(const ListPapyrus &L, const Pemain &pemain);
void cariPapyrus(const ListPapyrus &L);
void ambilPapyrus(const ListPapyrus &L, Queue &Q, int id);
void bacaPapyrusBerikutnya(Queue &Q, Stack &S, Pemain &pemain);
void tampilHuntAktif(const Pemain &pemain);
void periksaLokasi(Stack &S, Pemain &pemain, const std::string &tebakan);
void tampilAntrianTumpukan(const Queue &Q, const Stack &S);
void kelolaData(ListPapyrus &L);
void tampilHartaDitemukan(const ListPapyrus &L, const Pemain &pemain);

#endif
