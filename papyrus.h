// papyrus.h
// Tipe bentukan dan prototipe operasi primitif (Multi Linked List, Queue, Stack)
// Tugas Besar Struktur Data 2026/2027 - Kelompok 8
#ifndef PAPYRUS_H
#define PAPYRUS_H

#include <string>
using std::string;

#define NIL nullptr

// status papyrus
const string ST_BELUM_DITEMUKAN = "BELUM_DITEMUKAN";
const string ST_BELUM_DIBACA    = "BELUM_DIBACA";
const string ST_AKTIF           = "AKTIF";
const string ST_DITUNDA         = "DITUNDA";
const string ST_SELESAI         = "SELESAI";

// status clue
const string CL_TERKUNCI = "TERKUNCI";
const string CL_TERBUKA  = "TERBUKA";
const string CL_SELESAI  = "SELESAI";

// ---------- Multi Linked List: Papyrus (induk) -> Clue (anak) ----------
struct Clue;
struct Papyrus;
typedef Clue*    adrClue;
typedef Papyrus* adrPapyrus;

struct Clue {
    int     noLangkah;
    string  teksPetunjuk;
    string  lokasiTujuan;
    string  status;            // TERKUNCI | TERBUKA | SELESAI
    adrClue next;
};

struct Papyrus {
    int        idPapyrus;
    string     judul;
    string     region;
    string     status;         // BELUM_DITEMUKAN | BELUM_DIBACA | AKTIF | DITUNDA | SELESAI
    string     namaHarta;
    int        xpHarta;
    int        percobaanSalah; // pada clue terbuka saat ini
    adrClue    firstClue;
    adrPapyrus next;
};

struct ListPapyrus {
    adrPapyrus firstPapyrus;
};

// ---------- Pemain ----------
struct Pemain {
    string     namaPemain;
    int        totalXP;
    int        jumlahHarta;
    adrPapyrus huntAktif;
};

// ---------- Stack: hunt yang ditunda ----------
struct ElmStack;
typedef ElmStack* adrStack;
struct ElmStack {
    adrPapyrus papyrus;
    adrStack   next;
};
struct Stack {
    adrStack top;
};

// ---------- Queue: antrian papyrus yang belum dibaca ----------
struct ElmQueue;
typedef ElmQueue* adrQueue;
struct ElmQueue {
    adrPapyrus papyrus;
    adrQueue   next;
};
struct Queue {
    adrQueue head;
    adrQueue tail;
};

// ---------- primitif Multi Linked List ----------
adrPapyrus alokasiPapyrus(int id, const string &judul, const string &region,
                          const string &namaHarta, int xp);
adrClue    alokasiClue(const string &teks, const string &lokasi);
void createList(ListPapyrus &L);
void insertPapyrus(ListPapyrus &L, adrPapyrus p);   // sisip di akhir
void insertClue(adrPapyrus p, adrClue c);           // sisip di akhir daftar anak
bool deleteClue(adrPapyrus p, int noLangkah);       // hapus lalu nomor langkah disusun ulang
void deletePapyrus(ListPapyrus &L, adrPapyrus p);   // hapus induk beserta semua clue
void destroyList(ListPapyrus &L);                   // bebaskan seluruh memori

// ---------- primitif Queue ----------
void createQueue(Queue &Q);
bool isEmptyQueue(const Queue &Q);
void enqueue(Queue &Q, adrPapyrus p);
adrPapyrus dequeue(Queue &Q);                       // NIL jika kosong

// ---------- primitif Stack ----------
void createStack(Stack &S);
bool isEmptyStack(const Stack &S);
void push(Stack &S, adrPapyrus p);
adrPapyrus pop(Stack &S);                           // NIL jika kosong

#endif