// ============================================================
//  fitur.cpp - realisasi subprogram fitur
// ============================================================
#include <iostream>
#include <iomanip>
#include "fitur.h"

using std::cout;
using std::cin;
using std::endl;
using std::left;
using std::setw;

bool inputHabis = false;

// ===============================================================
//  UTILITAS
// ===============================================================
static char hurufKecil(char ch) {
    if (ch >= 'A' && ch <= 'Z') return (char)(ch - 'A' + 'a');
    return ch;
}

static string trim(const string &s) {
    int awal = 0, akhir = (int)s.size() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) awal++;
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) akhir--;
    string hasil = "";
    for (int i = awal; i <= akhir; i++) hasil += s[i];
    return hasil;
}

bool samaString(const string &a, const string &b) {
    string x = trim(a), y = trim(b);
    if (x.size() != y.size()) return false;
    for (unsigned i = 0; i < x.size(); i++) {
        if (hurufKecil(x[i]) != hurufKecil(y[i])) return false;
    }
    return true;
}

string inputTeks(const string &prompt) {
    cout << prompt;
    string s;
    if (!std::getline(cin, s)) {
        inputHabis = true;
        cout << endl;
        return "";
    }
    return trim(s);
}

bool inputAngka(const string &prompt, int &hasil) {
    string s = inputTeks(prompt);
    if (s.empty() || s.size() > 9) return false;
    int nilai = 0;
    for (unsigned i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        nilai = nilai * 10 + (s[i] - '0');
    }
    hasil = nilai;
    return true;
}

// ===============================================================
//  FUNCTION
// ===============================================================
adrPapyrus cariPapyrusID(const ListPapyrus &L, int id) {
    adrPapyrus p = L.firstPapyrus;
    while (p != NIL && p->idPapyrus != id) p = p->next;
    return p;
}

adrPapyrus cariPapyrusJudul(const ListPapyrus &L, const string &judul) {
    adrPapyrus p = L.firstPapyrus;
    while (p != NIL && !samaString(p->judul, judul)) p = p->next;
    return p;
}

adrClue clueTerbuka(adrPapyrus p) {
    adrClue c = p->firstClue;
    while (c != NIL && c->status != CL_TERBUKA) c = c->next;
    return c;
}

int hitungClue(adrPapyrus p) {
    int n = 0;
    for (adrClue c = p->firstClue; c != NIL; c = c->next) n++;
    return n;
}

// ===============================================================
//  DATA AWAL
// ===============================================================
static void tambahPapyrusAwal(ListPapyrus &L, int id, const string &judul, const string &region,
                              const string &harta, int xp) {
    insertPapyrus(L, alokasiPapyrus(id, judul, region, harta, xp));
}

static void tambahClueAwal(ListPapyrus &L, int id, const string &teks, const string &lokasi) {
    adrPapyrus p = cariPapyrusID(L, id);
    if (p != NIL) insertClue(p, alokasiClue(teks, lokasi));
}

void isiDataAwal(ListPapyrus &L) {
    tambahPapyrusAwal(L, 101, "Rahasia Oasis",      "Siwa",       "Cincin Amon", 150);
    tambahPapyrusAwal(L, 102, "Jejak Batu Raksasa", "Giza",       "Belati Emas", 200);
    tambahPapyrusAwal(L, 103, "Surat Pedagang",     "Alexandria", "Peti Perak",  120);
    tambahPapyrusAwal(L, 104, "Catatan Nelayan",    "Faiyum",     "Jimat Buaya", 100);

    tambahClueAwal(L, 101, "Di antara hamparan pasir, aku menyimpan air tawar dan naungan palem bagi para pelancong.", "Oasis Siwa");
    tambahClueAwal(L, 101, "Dewa berkepala domba mengawasi pintu masukku dari balik tembok batu.", "Kuil Amon");
    tambahClueAwal(L, 101, "Harta tertidur di bawah altar yang menghadap matahari terbenam.", "Altar Barat");

    tambahClueAwal(L, 102, "Tiga gunung buatan manusia menantang langit di tepi gurun.", "Piramida Giza");
    tambahClueAwal(L, 102, "Penjaga berbadan singa menatap ke arah matahari terbit.", "Sphinx");
    tambahClueAwal(L, 102, "Di bawah bayangan sang penjaga, lorong sempit menuju makam yang terlupakan.", "Makam Tersembunyi");

    tambahClueAwal(L, 103, "Api di puncak menara memandu kapal-kapal di malam hari.", "Mercusuar");
    tambahClueAwal(L, 103, "Di tempat gulungan kitab dikumpulkan dari seluruh dunia, harta tersembunyi.", "Perpustakaan Agung");

    tambahClueAwal(L, 104, "Danau besar yang dihuni makhluk bergigi tajam.", "Danau Moeris");
    tambahClueAwal(L, 104, "Dewa buaya menerima persembahan di kuilnya.", "Kuil Sobek");
}

// ===============================================================
//  TAMPILAN PENDUKUNG
// ===============================================================
static void cetakStatusClue(adrPapyrus p) {
    cout << "Clue    : ";
    for (adrClue c = p->firstClue; c != NIL; c = c->next) {
        cout << c->noLangkah << ". " << c->status;
        if (c->next != NIL) cout << "  ";
    }
    cout << endl;
}

static int nomorClueTerbuka(adrPapyrus p) {
    adrClue c = clueTerbuka(p);
    return (c == NIL) ? 0 : c->noLangkah;
}

// papyrus yang belum dibaca tidak membuka isi clue-nya (hanya jumlahnya)
static bool isiClueTerlihat(adrPapyrus p) {
    return p->status == ST_AKTIF || p->status == ST_DITUNDA || p->status == ST_SELESAI;
}

void tampilClue(adrPapyrus p, adrClue c) {
    cout << "Clue " << c->noLangkah << " dari " << hitungClue(p) << ":" << endl;
    cout << "  \"" << c->teksPetunjuk << "\"" << endl;
}

void tampilDetailPapyrus(adrPapyrus p) {
    cout << "--------- HASIL PENCARIAN ---------" << endl;
    cout << "ID      : " << p->idPapyrus << endl;
    cout << "Judul   : " << p->judul << endl;
    cout << "Region  : " << p->region << endl;
    cout << "Status  : " << p->status << endl;
    cout << "Harta   : " << p->namaHarta << " (" << p->xpHarta << " XP)" << endl;
    if (isiClueTerlihat(p)) cetakStatusClue(p);
    else                    cout << "Clue    : " << hitungClue(p) << " (isi petunjuk terbuka setelah papyrus dibaca)" << endl;
    cout << "-----------------------------------" << endl;
}

// ===============================================================
//  FITUR 1 - Lihat Semua Papyrus (traversal induk dan anak)
// ===============================================================
void tampilSemuaPapyrus(const ListPapyrus &L, const Pemain &pemain) {
    cout << "Pemain: " << pemain.namaPemain << " | XP: " << pemain.totalXP
         << " | Harta: " << pemain.jumlahHarta << endl << endl;
    cout << "============= DAFTAR PAPYRUS =============" << endl;
    if (L.firstPapyrus == NIL) {
        cout << "(belum ada papyrus)" << endl;
    }
    int total = 0, selesai = 0;
    for (adrPapyrus p = L.firstPapyrus; p != NIL; p = p->next) {
        total++;
        if (p->status == ST_SELESAI) selesai++;
        string label = "[" + std::to_string(p->idPapyrus) + "] " + p->judul;
        cout << left << setw(26) << label << "| " << setw(11) << p->region << "| " << p->status << endl;
        cout << "      Harta: " << p->namaHarta << " (" << p->xpHarta << " XP)";
        if (isiClueTerlihat(p)) {
            cout << endl << "      ";
            cetakStatusClue(p);
        } else {
            cout << "  | Clue: " << hitungClue(p) << endl;
        }
    }
    cout << "==========================================" << endl;
    cout << "Total papyrus: " << total << " | Selesai: " << selesai << endl;
}

// ===============================================================
//  FITUR 2 - Cari Papyrus (search)
// ===============================================================
void cariPapyrus(const ListPapyrus &L) {
    cout << "Cari berdasarkan: 1. ID  2. Judul" << endl;
    int pilihan;
    if (!inputAngka("Pilihan: ", pilihan) || (pilihan != 1 && pilihan != 2)) {
        cout << "Pilihan tidak valid." << endl;
        return;
    }
    adrPapyrus p = NIL;
    if (pilihan == 1) {
        int id;
        if (!inputAngka("Masukkan ID: ", id)) { cout << "ID harus berupa angka." << endl; return; }
        p = cariPapyrusID(L, id);
    } else {
        string judul = inputTeks("Masukkan judul: ");
        if (judul.empty()) { cout << "Judul tidak boleh kosong." << endl; return; }
        p = cariPapyrusJudul(L, judul);
    }
    cout << endl;
    if (p == NIL) cout << "Papyrus tidak ditemukan." << endl;
    else          tampilDetailPapyrus(p);
}

// ===============================================================
//  FITUR 3 - Ambil Papyrus (enqueue)
// ===============================================================
void ambilPapyrus(const ListPapyrus &L, Queue &Q, int id) {
    adrPapyrus p = cariPapyrusID(L, id);
    if (p == NIL) {
        cout << "Papyrus tidak ditemukan." << endl;
    } else if (p->status != ST_BELUM_DITEMUKAN) {
        cout << "Papyrus sudah diambil atau sudah selesai (status: " << p->status << ")." << endl;
    } else if (p->firstClue == NIL) {
        cout << "Papyrus ini belum memiliki clue, tidak dapat diambil." << endl;
    } else {
        p->status = ST_BELUM_DIBACA;
        enqueue(Q, p);
        int posisi = 0;
        for (adrQueue e = Q.head; e != NIL; e = e->next) posisi++;
        cout << "Papyrus [" << p->idPapyrus << "] " << p->judul
             << " diambil. Masuk antrian baca (posisi " << posisi << ")." << endl;
    }
}

// ===============================================================
//  FITUR 4 - Baca Papyrus Berikutnya (dequeue, push)
// ===============================================================
void bacaPapyrusBerikutnya(Queue &Q, Stack &S, Pemain &pemain) {
    if (isEmptyQueue(Q)) {
        cout << "Tidak ada papyrus yang menunggu dibaca." << endl;
        return;
    }
    adrPapyrus p = dequeue(Q);
    if (pemain.huntAktif != NIL) {
        adrPapyrus lama = pemain.huntAktif;
        lama->status = ST_DITUNDA;
        push(S, lama);
        cout << "Hunt [" << lama->idPapyrus << "] " << lama->judul
             << " ditunda (progres: clue " << nomorClueTerbuka(lama) << " dari " << hitungClue(lama) << ")." << endl;
    }
    pemain.huntAktif = p;
    p->status = ST_AKTIF;
    p->percobaanSalah = 0;
    if (p->firstClue != NIL) p->firstClue->status = CL_TERBUKA;
    cout << "Papyrus [" << p->idPapyrus << "] " << p->judul << " dibaca. Hunt aktif dimulai." << endl;
    if (p->firstClue != NIL) tampilClue(p, p->firstClue);
}

// ===============================================================
//  FITUR 5 - Lihat Hunt Aktif
// ===============================================================
void tampilHuntAktif(const Pemain &pemain) {
    adrPapyrus p = pemain.huntAktif;
    if (p == NIL) {
        cout << "Tidak ada hunt aktif. Baca papyrus dari antrian terlebih dahulu." << endl;
        return;
    }
    cout << "=========== HUNT AKTIF ===========" << endl;
    cout << "Papyrus : [" << p->idPapyrus << "] " << p->judul << " (" << p->region << ")" << endl;
    cout << "Harta   : " << p->namaHarta << " (" << p->xpHarta << " XP)" << endl;
    cetakStatusClue(p);
    cout << "Percobaan salah pada clue ini: " << p->percobaanSalah << endl;
    adrClue c = clueTerbuka(p);
    if (c != NIL) tampilClue(p, c);
    cout << "==================================" << endl;
}

// ===============================================================
//  FITUR 6 - Periksa Lokasi (update status clue, selesaikan hunt)
// ===============================================================
void selesaikanHunt(Stack &S, Pemain &pemain) {
    adrPapyrus p = pemain.huntAktif;
    p->status = ST_SELESAI;
    pemain.totalXP += p->xpHarta;
    pemain.jumlahHarta++;
    cout << "HARTA DITEMUKAN: " << p->namaHarta << " (+" << p->xpHarta << " XP). Total XP: " << pemain.totalXP << endl;
    cout << "Papyrus [" << p->idPapyrus << "] selesai." << endl;
    pemain.huntAktif = NIL;
    if (!isEmptyStack(S)) {
        adrPapyrus lanjut = pop(S);
        lanjut->status = ST_AKTIF;
        pemain.huntAktif = lanjut;
        cout << "Hunt [" << lanjut->idPapyrus << "] " << lanjut->judul << " dilanjutkan dari clue "
             << nomorClueTerbuka(lanjut) << " dari " << hitungClue(lanjut) << "." << endl;
    }
}

void periksaLokasi(Stack &S, Pemain &pemain, const string &tebakan) {
    adrPapyrus p = pemain.huntAktif;
    if (p == NIL) {
        cout << "Tidak ada hunt aktif." << endl;
        return;
    }
    if (tebakan.empty()) {
        cout << "Nama lokasi tidak boleh kosong." << endl;
        return;
    }
    adrClue c = clueTerbuka(p);
    if (c == NIL) {
        cout << "Tidak ada clue terbuka pada hunt ini." << endl;
        return;
    }
    if (samaString(tebakan, c->lokasiTujuan)) {
        c->status = CL_SELESAI;
        p->percobaanSalah = 0;
        if (c->next == NIL) {
            cout << "Benar! Clue " << c->noLangkah << " selesai." << endl;
            selesaikanHunt(S, pemain);
        } else {
            c->next->status = CL_TERBUKA;
            cout << "Benar! Clue " << c->noLangkah << " selesai." << endl;
            tampilClue(p, c->next);
        }
    } else {
        p->percobaanSalah++;
        cout << "Salah. Bukan lokasi yang dimaksud clue ini. (percobaan salah: " << p->percobaanSalah << ")" << endl;
        if (p->percobaanSalah >= 3) {
            cout << "Petunjuk tambahan: nama lokasi diawali huruf '" << c->lokasiTujuan[0] << "'." << endl;
        }
    }
}

// ===============================================================
//  FITUR 7 - Lihat Antrian dan Tumpukan (traversal tanpa mengubah isi)
// ===============================================================
void tampilAntrianTumpukan(const Queue &Q, const Stack &S) {
    cout << "Antrian baca  (depan -> belakang) : ";
    if (isEmptyQueue(Q)) cout << "(kosong)";
    for (adrQueue e = Q.head; e != NIL; e = e->next) {
        cout << "[" << e->papyrus->idPapyrus << "] " << e->papyrus->judul;
        if (e->next != NIL) cout << " -> ";
    }
    cout << endl;
    cout << "Hunt tertunda (top -> bawah)      : ";
    if (isEmptyStack(S)) cout << "(kosong)";
    for (adrStack e = S.top; e != NIL; e = e->next) {
        cout << "[" << e->papyrus->idPapyrus << "] " << e->papyrus->judul;
        if (e == S.top) cout << " (top)";
        if (e->next != NIL) cout << " -> ";
    }
    cout << endl;
}

// ===============================================================
//  FITUR 8 - Kelola Data (insert, update, delete)
// ===============================================================
void hapusPapyrus(ListPapyrus &L, int id) {
    adrPapyrus p = cariPapyrusID(L, id);
    if (p == NIL) {
        cout << "Papyrus tidak ditemukan." << endl;
    } else if (p->status != ST_BELUM_DITEMUKAN && p->status != ST_SELESAI) {
        cout << "Gagal. Papyrus berstatus " << p->status
             << ". Hanya papyrus BELUM_DITEMUKAN atau SELESAI yang dapat dihapus." << endl;
    } else {
        string judul = p->judul;
        deletePapyrus(L, p);
        cout << "Papyrus [" << id << "] " << judul << " dan seluruh clue-nya dihapus." << endl;
    }
}

static void menuTambahPapyrus(ListPapyrus &L) {
    int id, xp;
    if (!inputAngka("ID papyrus (angka)   : ", id) || id <= 0) { cout << "ID harus angka positif." << endl; return; }
    if (cariPapyrusID(L, id) != NIL) { cout << "ID sudah dipakai." << endl; return; }
    string judul = inputTeks("Judul               : ");
    string region = inputTeks("Region              : ");
    string harta = inputTeks("Nama harta          : ");
    if (judul.empty() || region.empty() || harta.empty()) { cout << "Judul, region, dan harta tidak boleh kosong." << endl; return; }
    if (!inputAngka("XP harta             : ", xp)) { cout << "XP harus berupa angka." << endl; return; }
    insertPapyrus(L, alokasiPapyrus(id, judul, region, harta, xp));
    cout << "Papyrus [" << id << "] " << judul << " ditambahkan. Tambahkan clue melalui menu Tambah Clue." << endl;
}

static adrPapyrus pilihPapyrusUntukUbah(const ListPapyrus &L, bool harusBelumDitemukan) {
    int id;
    if (!inputAngka("ID papyrus: ", id)) { cout << "ID harus berupa angka." << endl; return NIL; }
    adrPapyrus p = cariPapyrusID(L, id);
    if (p == NIL) { cout << "Papyrus tidak ditemukan." << endl; return NIL; }
    if (harusBelumDitemukan && p->status != ST_BELUM_DITEMUKAN) {
        cout << "Hanya papyrus BELUM_DITEMUKAN yang struktur clue-nya dapat diubah (status sekarang: "
             << p->status << ")." << endl;
        return NIL;
    }
    return p;
}

static void menuTambahClue(ListPapyrus &L) {
    adrPapyrus p = pilihPapyrusUntukUbah(L, true);
    if (p == NIL) return;
    string teks = inputTeks("Teks petunjuk : ");
    string lokasi = inputTeks("Lokasi tujuan  : ");
    if (teks.empty() || lokasi.empty()) { cout << "Teks dan lokasi tidak boleh kosong." << endl; return; }
    adrClue c = alokasiClue(teks, lokasi);
    insertClue(p, c);
    cout << "Clue " << c->noLangkah << " ditambahkan pada papyrus [" << p->idPapyrus << "] " << p->judul << "." << endl;
}

static void menuUbahTeksClue(ListPapyrus &L) {
    adrPapyrus p = pilihPapyrusUntukUbah(L, false);
    if (p == NIL) return;
    int no;
    if (!inputAngka("Nomor langkah clue: ", no)) { cout << "Nomor harus berupa angka." << endl; return; }
    adrClue c = p->firstClue;
    while (c != NIL && c->noLangkah != no) c = c->next;
    if (c == NIL) { cout << "Clue tidak ditemukan." << endl; return; }
    string teks = inputTeks("Teks petunjuk baru: ");
    if (teks.empty()) { cout << "Teks tidak boleh kosong." << endl; return; }
    c->teksPetunjuk = teks;
    cout << "Teks clue " << no << " pada papyrus [" << p->idPapyrus << "] diperbarui." << endl;
}

static void menuHapusClue(ListPapyrus &L) {
    adrPapyrus p = pilihPapyrusUntukUbah(L, true);
    if (p == NIL) return;
    int no;
    if (!inputAngka("Nomor langkah clue: ", no)) { cout << "Nomor harus berupa angka." << endl; return; }
    if (deleteClue(p, no)) cout << "Clue " << no << " dihapus. Nomor langkah disusun ulang." << endl;
    else                   cout << "Clue tidak ditemukan." << endl;
}

void kelolaData(ListPapyrus &L) {
    cout << "--- Kelola Data ---" << endl;
    cout << "1. Tambah Papyrus" << endl;
    cout << "2. Tambah Clue" << endl;
    cout << "3. Ubah Teks Clue" << endl;
    cout << "4. Hapus Clue" << endl;
    cout << "5. Hapus Papyrus" << endl;
    cout << "0. Kembali" << endl;
    int pilihan;
    if (!inputAngka("Pilihan: ", pilihan)) { cout << "Pilihan tidak valid." << endl; return; }
    switch (pilihan) {
        case 1: menuTambahPapyrus(L); break;
        case 2: menuTambahClue(L); break;
        case 3: menuUbahTeksClue(L); break;
        case 4: menuHapusClue(L); break;
        case 5: {
            int id;
            if (!inputAngka("ID papyrus: ", id)) cout << "ID harus berupa angka." << endl;
            else hapusPapyrus(L, id);
            break;
        }
        case 0: break;
        default: cout << "Pilihan tidak valid." << endl;
    }
}

// ===============================================================
//  FITUR 9 - Daftar Harta Ditemukan (traversal + filter)
// ===============================================================
void tampilHartaDitemukan(const ListPapyrus &L, const Pemain &pemain) {
    cout << "========== HARTA DITEMUKAN ==========" << endl;
    int n = 0;
    for (adrPapyrus p = L.firstPapyrus; p != NIL; p = p->next) {
        if (p->status == ST_SELESAI) {
            n++;
            cout << n << ". " << p->namaHarta << " (" << p->xpHarta << " XP) - dari papyrus ["
                 << p->idPapyrus << "] " << p->judul << endl;
        }
    }
    if (n == 0) cout << "(belum ada harta yang ditemukan)" << endl;
    cout << "=====================================" << endl;
    cout << "Total harta: " << pemain.jumlahHarta << " | Total XP: " << pemain.totalXP << endl;
}
