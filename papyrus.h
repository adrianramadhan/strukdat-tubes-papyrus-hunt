#ifndef PAPYRUS_H
#define PAPYRUS_H

#include <string>

#define NIL nullptr

const std::string ST_BELUM_DITEMUKAN = "BELUM_DITEMUKAN";
const std::string ST_BELUM_DIBACA = "BELUM_DIBACA";
const std::string ST_AKTIF = "AKTIF";
const std::string ST_DITUNDA = "DITUNDA";
const std::string ST_SELESAI = "SELESAI";

const std::string CL_TERKUNCI = "TERKUNCI";
const std::string CL_TERBUKA = "TERBUKA";
const std::string CL_SELESAI = "SELESAI";

struct Clue;
struct Papyrus;
typedef Clue* adrClue;
typedef Papyrus* adrPapyrus;

struct Clue {
    int noLangkah;
    std::string teksPetunjuk;
    std::string lokasiTujuan;
    std::string status;
    adrClue next;
};

struct Papyrus {
    int idPapyrus;
    std::string judul;
    std::string region;
    std::string status;
    std::string namaHarta;
    int xpHarta;
    int percobaanSalah;
    adrClue firstClue;
    adrPapyrus next;
};

struct ListPapyrus {
    adrPapyrus firstPapyrus;
};

struct Pemain {
    std::string namaPemain;
    int totalXP;
    int jumlahHarta;
    adrPapyrus huntAktif;
};

struct ElmStack;
typedef ElmStack* adrStack;

struct ElmStack {
    adrPapyrus papyrus;
    adrStack next;
};

struct Stack {
    adrStack top;
};

struct ElmQueue;
typedef ElmQueue* adrQueue;

struct ElmQueue {
    adrPapyrus papyrus;
    adrQueue next;
};

struct Queue {
    adrQueue head;
    adrQueue tail;
};

// Primitif Multi Linked List (Papyrus -> Clue)
adrPapyrus alokasiPapyrus(int id, const std::string &judul, const std::string &region,
                          const std::string &namaHarta, int xp);
adrClue alokasiClue(const std::string &teks, const std::string &lokasi);

void createList(ListPapyrus &L);
void insertPapyrus(ListPapyrus &L, adrPapyrus p);
void insertClue(adrPapyrus p, adrClue c);
bool deleteClue(adrPapyrus p, int noLangkah);
void deletePapyrus(ListPapyrus &L, adrPapyrus p);
void destroyList(ListPapyrus &L);

// Primitif Queue
void createQueue(Queue &Q);
bool isEmptyQueue(const Queue &Q);
void enqueue(Queue &Q, adrPapyrus p);
adrPapyrus dequeue(Queue &Q);

// Primitif Stack
void createStack(Stack &S);
bool isEmptyStack(const Stack &S);
void push(Stack &S, adrPapyrus p);
adrPapyrus pop(Stack &S);

#endif
