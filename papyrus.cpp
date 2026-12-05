// Realisasi operasi primitif. Semua masih kosong (stub), diisi oleh james.
#include "papyrus.h"

// ---------- Multi Linked List ----------
adrPapyrus alokasiPapyrus(int /*id*/, const string & /*judul*/,
                          const string & /*region*/,
                          const string & /*namaHarta*/, int /*xp*/) {
  // TODO (James)
  return NIL;
}

adrClue alokasiClue(const string & /*teks*/, const string & /*lokasi*/) {
  // TODO (James)
  return NIL;
}

void createList(ListPapyrus & /*L*/) {
  // TODO (James)
}

void insertPapyrus(ListPapyrus & /*L*/, adrPapyrus /*p*/) {
  // TODO (James)
}

void insertClue(adrPapyrus /*p*/, adrClue /*c*/) {
  // TODO (James)
}

bool deleteClue(adrPapyrus /*p*/, int /*noLangkah*/) {
  // TODO (James)
  return false;
}

void deletePapyrus(ListPapyrus & /*L*/, adrPapyrus /*p*/) {
  // TODO (James)
}

void destroyList(ListPapyrus & /*L*/) {
  // TODO (James)
}

// ---------- Queue ----------
void createQueue(Queue & /*Q*/) {
  // TODO (James)
}

bool isEmptyQueue(const Queue & /*Q*/) {
  // TODO (James)
  return true;
}

void enqueue(Queue & /*Q*/, adrPapyrus /*p*/) {
  // TODO (James)
}

adrPapyrus dequeue(Queue & /*Q*/) {
  // TODO (James)
  return NIL;
}

// ---------- Stack ----------
void createStack(Stack & /*S*/) {
  // TODO (James)
}

bool isEmptyStack(const Stack & /*S*/) {
  // TODO (James)
  return true;
}

void push(Stack & /*S*/, adrPapyrus /*p*/) {
  // TODO (James)
}

adrPapyrus pop(Stack & /*S*/) {
  // TODO (James)
  return NIL;
}