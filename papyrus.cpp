#include "papyrus.h"

using std::string;

adrPapyrus alokasiPapyrus(int id, const string &judul, const string &region,
                          const string &namaHarta, int xp) {
    adrPapyrus p = new Papyrus;
    p->idPapyrus = id;
    p->judul = judul;
    p->region = region;
    p->status = ST_BELUM_DITEMUKAN;
    p->namaHarta = namaHarta;
    p->xpHarta = xp;
    p->percobaanSalah = 0;
    p->firstClue = NIL;
    p->next = NIL;
    return p;
}

adrClue alokasiClue(const string &teks, const string &lokasi) {
    adrClue c = new Clue;
    c->noLangkah = 0;
    c->teksPetunjuk = teks;
    c->lokasiTujuan = lokasi;
    c->status = CL_TERKUNCI;
    c->next = NIL;
    return c;
}

void createList(ListPapyrus &L) {
    L.firstPapyrus = NIL;
}

void insertPapyrus(ListPapyrus &L, adrPapyrus p) {
    if (p == NIL) {
        return;
    }
    if (L.firstPapyrus == NIL) {
        L.firstPapyrus = p;
        return;
    }
    adrPapyrus q = L.firstPapyrus;
    while (q->next != NIL) {
        q = q->next;
    }
    q->next = p;
}

void insertClue(adrPapyrus p, adrClue c) {
    if (p == NIL || c == NIL) {
        return;
    }
    if (p->firstClue == NIL) {
        p->firstClue = c;
        c->noLangkah = 1;
        return;
    }
    adrClue q = p->firstClue;
    int n = 1;
    while (q->next != NIL) {
        q = q->next;
        n++;
    }
    q->next = c;
    c->noLangkah = n + 1;
}

bool deleteClue(adrPapyrus p, int noLangkah) {
    if (p == NIL) {
        return false;
    }
    adrClue prev = NIL;
    adrClue c = p->firstClue;
    while (c != NIL && c->noLangkah != noLangkah) {
        prev = c;
        c = c->next;
    }
    if (c == NIL) {
        return false;
    }
    if (prev == NIL) {
        p->firstClue = c->next;
    } else {
        prev->next = c->next;
    }
    delete c;

    // Susun ulang nomor langkah agar tetap berurutan 1..k
    int n = 1;
    for (adrClue q = p->firstClue; q != NIL; q = q->next) {
        q->noLangkah = n++;
    }
    return true;
}

static void hapusSemuaClue(adrPapyrus p) {
    adrClue c = p->firstClue;
    while (c != NIL) {
        adrClue tmp = c;
        c = c->next;
        delete tmp;
    }
    p->firstClue = NIL;
}

void deletePapyrus(ListPapyrus &L, adrPapyrus p) {
    if (p == NIL || L.firstPapyrus == NIL) {
        return;
    }
    adrPapyrus prev = NIL;
    adrPapyrus q = L.firstPapyrus;
    while (q != NIL && q != p) {
        prev = q;
        q = q->next;
    }
    if (q == NIL) {
        return;
    }
    if (prev == NIL) {
        L.firstPapyrus = q->next;
    } else {
        prev->next = q->next;
    }
    hapusSemuaClue(q);
    delete q;
}

void destroyList(ListPapyrus &L) {
    while (L.firstPapyrus != NIL) {
        deletePapyrus(L, L.firstPapyrus);
    }
}

void createQueue(Queue &Q) {
    Q.head = NIL;
    Q.tail = NIL;
}

bool isEmptyQueue(const Queue &Q) {
    return Q.head == NIL;
}

void enqueue(Queue &Q, adrPapyrus p) {
    if (p == NIL) {
        return;
    }
    adrQueue e = new ElmQueue;
    e->papyrus = p;
    e->next = NIL;
    if (Q.head == NIL) {
        Q.head = e;
        Q.tail = e;
    } else {
        Q.tail->next = e;
        Q.tail = e;
    }
}

adrPapyrus dequeue(Queue &Q) {
    if (Q.head == NIL) {
        return NIL;
    }
    adrQueue e = Q.head;
    adrPapyrus p = e->papyrus;
    Q.head = e->next;
    if (Q.head == NIL) {
        Q.tail = NIL;
    }
    delete e;
    return p;
}

void createStack(Stack &S) {
    S.top = NIL;
}

bool isEmptyStack(const Stack &S) {
    return S.top == NIL;
}

void push(Stack &S, adrPapyrus p) {
    if (p == NIL) {
        return;
    }
    adrStack e = new ElmStack;
    e->papyrus = p;
    e->next = S.top;
    S.top = e;
}

adrPapyrus pop(Stack &S) {
    if (S.top == NIL) {
        return NIL;
    }
    adrStack e = S.top;
    adrPapyrus p = e->papyrus;
    S.top = e->next;
    delete e;
    return p;
}
