// Realisasi subprogram fitur. Semua masih kosong (stub).
#include "fitur.h"

bool inputHabis = false;

// ---------- utilitas ----------
string inputTeks(const string & /*prompt*/) {
  // TODO (James)
  return "";
}

bool inputAngka(const string & /*prompt*/, int & /*hasil*/) {
  // TODO (James)
  return false;
}

bool samaString(const string & /*a*/, const string & /*b*/) {
  // TODO (James)
  return false;
}

// ---------- function ----------
adrPapyrus cariPapyrusID(const ListPapyrus & /*L*/, int /*id*/) {
  // TODO (James)
  return NIL;
}

adrPapyrus cariPapyrusJudul(const ListPapyrus & /*L*/,
                            const string & /*judul*/) {
  // TODO (James)
  return NIL;
}

adrClue clueTerbuka(adrPapyrus /*p*/) {
  // TODO (James)
  return NIL;
}

int hitungClue(adrPapyrus /*p*/) {
  // TODO (James)
  return 0;
}

// ---------- data awal ----------
void isiDataAwal(ListPapyrus & /*L*/) {
  // TODO (James)
}

// ---------- fitur menu ----------
void tampilSemuaPapyrus(const ListPapyrus & /*L*/, const Pemain & /*pemain*/) {
  // TODO (James) fitur 1
}

void cariPapyrus(const ListPapyrus & /*L*/) {
  // TODO (James) fitur 2
}

void ambilPapyrus(const ListPapyrus & /*L*/, Queue & /*Q*/, int /*id*/) {
  // TODO (James) fitur 3
}

void bacaPapyrusBerikutnya(Queue & /*Q*/, Stack & /*S*/, Pemain & /*pemain*/) {
  // TODO (Adrian) fitur 4
}

void tampilHuntAktif(const Pemain & /*pemain*/) {
  // TODO (Adrian) fitur 5
}

void periksaLokasi(Stack & /*S*/, Pemain & /*pemain*/,
                   const string & /*tebakan*/) {
  // TODO (Adrian) fitur 6
}

void tampilAntrianTumpukan(const Queue & /*Q*/, const Stack & /*S*/) {
  // TODO (Adrian) fitur 7
}

void kelolaData(ListPapyrus & /*L*/) {
  // TODO (Adrian) fitur 8
}

void tampilHartaDitemukan(const ListPapyrus & /*L*/,
                          const Pemain & /*pemain*/) {
  // TODO (Adrian) fitur 9
}

// ---------- pendukung ----------
void selesaikanHunt(Stack & /*S*/, Pemain & /*pemain*/) {
  // TODO (Adrian)
}

void tampilClue(adrPapyrus /*p*/, adrClue /*c*/) {
  // TODO (Adrian)
}

void tampilDetailPapyrus(adrPapyrus /*p*/) {
  // TODO (James)
}

void hapusPapyrus(ListPapyrus & /*L*/, int /*id*/) {
  // TODO (Adrian)
}