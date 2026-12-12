# Papyrus Treasure Hunt

Tugas Besar Struktur Data, Semester Ganjil 2026/2027 (Kelompok 8).

Program console C++ yang menyimulasikan mekanik *Papyrus Puzzle & Treasure Hunt* dari *Assassin's Creed Origins*. Pemain mengambil papyrus yang tersedia, memasukkannya ke antrian baca, membaca petunjuk secara bertahap, lalu menebak lokasi untuk membuka clue berikutnya hingga menemukan harta dan memperoleh XP.

## Anggota

- Adrian Putra Ramadhan (103042680012)
- James Briliand Galela (103042400051)

## Arsitektur Struktur Data

Seluruh node `Papyrus` dan `Clue` dikelola oleh **Multi Linked List (`ListPapyrus`)**. Struktur **Queue**, **Stack**, dan pointer `Pemain.huntAktif` menyimpan referensi `adrPapyrus` ke node yang sama tanpa menduplikasi data.

```mermaid
flowchart LR
    subgraph MLL["Multi Linked List (ListPapyrus)"]
        direction TB
        L["ListPapyrus.firstPapyrus"] --> P1["Papyrus 101: Rahasia Oasis"]
        P1 -->|next| P2["Papyrus 102: Jejak Batu Raksasa"]
        P2 -->|next| P3["Papyrus 103: Surat Pedagang"]
        P3 -->|next| P4["Papyrus 104: Catatan Nelayan"]

        P1 -->|firstClue| C11["Clue 1: Oasis Siwa"]
        C11 -->|next| C12["Clue 2: Kuil Amon"]
        C12 -->|next| C13["Clue 3: Altar Barat"]

        P3 -->|firstClue| C31["Clue 1: Mercusuar"]
        C31 -->|next| C32["Clue 2: Perpustakaan Agung"]
    end

    subgraph REF["Referensi Aktif (adrPapyrus)"]
        direction TB
        Q["Queue (head -> tail): BELUM_DIBACA"] -.->|papyrus| P2
        A["Pemain.huntAktif: AKTIF"] -.-> P3
        S["Stack (top): DITUNDA"] -.->|papyrus| P4
    end
```

- **Multi Linked List (`ListPapyrus` & `Clue`)**: `Papyrus` sebagai elemen induk dan `Clue` sebagai elemen anak yang menyimpan langkah petunjuk berurutan (`noLangkah`).
- **Queue**: antrian FIFO untuk papyrus yang sudah diambil (`BELUM_DIBACA`) dan menunggu giliran dibaca.
- **Stack**: tumpukan LIFO untuk hunt yang ditunda (`DITUNDA`) saat pemain membaca papyrus baru sebelum hunt aktif selesai.

## Alur Permainan & Siklus Status

Setiap papyrus berpindah antar struktur data sesuai aksi pemain, sedangkan setiap clue di dalamnya bertransisi dari `TERKUNCI` -> `TERBUKA` -> `SELESAI`.

```mermaid
stateDiagram-v2
    [*] --> BELUM_DITEMUKAN
    BELUM_DITEMUKAN --> BELUM_DIBACA : "Ambil Papyrus (enqueue ke Queue)"
    BELUM_DIBACA --> AKTIF : "Baca Papyrus (dequeue)"
    AKTIF --> DITUNDA : "Baca papyrus baru (push ke Stack)"
    DITUNDA --> AKTIF : "Hunt aktif selesai (pop dari Stack)"
    AKTIF --> SELESAI : "Semua clue terjawab (+XP & harta)"
    SELESAI --> [*]
```

## Fitur

1. **Lihat Semua Papyrus**: menampilkan daftar seluruh papyrus, region, status, harta, XP, dan progres clue.
2. **Cari Papyrus**: mencari papyrus berdasarkan ID atau judul (case-insensitive).
3. **Ambil Papyrus**: memindahkan papyrus berstatus `BELUM_DITEMUKAN` ke antrian baca (Queue).
4. **Baca Papyrus Berikutnya**: mengambil papyrus terdepan dari Queue untuk dijadikan hunt aktif (dan menunda hunt aktif sebelumnya ke Stack jika ada).
5. **Lihat Hunt Aktif**: menampilkan detail papyrus yang sedang dikerjakan beserta clue yang terbuka.
6. **Periksa Lokasi**: mencocokkan tebakan lokasi pemain dengan clue aktif; memberikan petunjuk huruf awal setelah 3 kali percobaan salah.
7. **Lihat Antrian & Tumpukan**: menampilkan isi Queue antrian baca dan Stack hunt yang ditunda.
8. **Kelola Data**: submenu untuk menambah papyrus, menambah clue, mengubah teks clue, menghapus clue (disertai penomoran ulang langkah), dan menghapus papyrus.
9. **Daftar Harta Ditemukan**: menampilkan rekap harta yang sudah ditemukan beserta total XP pemain.

## Data Awal

Program memuat 4 papyrus awal saat dijalankan:

| ID | Judul | Region | Jumlah Clue | Harta | XP |
| --- | --- | --- | --- | --- | --- |
| 101 | Rahasia Oasis | Siwa | 3 | Cincin Amon | 150 |
| 102 | Jejak Batu Raksasa | Giza | 3 | Belati Emas | 200 |
| 103 | Surat Pedagang | Alexandria | 2 | Peti Perak | 120 |
| 104 | Catatan Nelayan | Faiyum | 2 | Jimat Buaya | 100 |

## Struktur File

- `papyrus.h`, `papyrus.cpp`: definisi tipe bentukan dan operasi primitif Multi Linked List, Queue, serta Stack.
- `fitur.h`, `fitur.cpp`: data awal, utilitas input/string, dan implementasi seluruh fitur menu.
- `main.cpp`: titik masuk program dan loop menu utama.
- `Makefile`: konfigurasi kompilasi (`g++ -Wall -Wextra -std=c++17`).

## Menjalankan

```bash
make
./papyrus
```

Perintah tambahan:

```bash
make run     # kompilasi dan langsung jalankan
make clean   # hapus file objek dan binary
```

Contoh alur penggunaan singkat:

```text
Pilihan: 3
ID Papyrus: 104
Papyrus [104] Catatan Nelayan diambil. Masuk antrian baca (posisi 1).

Pilihan: 4
Papyrus [104] Catatan Nelayan dibaca. Hunt aktif dimulai.
Clue 1 dari 2:
  "Danau besar yang dihuni makhluk bergigi tajam."

Pilihan: 6
Nama lokasi: Danau Moeris
Benar! Clue 1 selesai.
Clue 2 dari 2:
  "Dewa buaya menerima persembahan di kuilnya."
```
