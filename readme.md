# Papyrus Treasure Hunt

Tugas Besar Struktur Data, Semester Ganjil 2026/2027 (Kelompok 8).

Program console C++ yang menyimulasikan mekanik *Papyrus Puzzle & Treasure Hunt* dari *Assassin's Creed Origins*. Pemain mengambil papyrus yang tersedia, memasukkannya ke antrian baca, membaca petunjuk secara bertahap, lalu menebak lokasi untuk membuka clue berikutnya hingga menemukan harta dan memperoleh XP.

## Anggota

- Adrian Putra Ramadhan (103042680012)
- James Briliand Galela (103042400051)

## Struktur Data

- **Multi Linked List (`ListPapyrus` & `Clue`)**: `Papyrus` sebagai induk dan `Clue` sebagai anak yang menyimpan langkah petunjuk berurutan.
- **Queue**: antrian FIFO untuk papyrus yang sudah diambil (`BELUM_DIBACA`) dan menunggu giliran dibaca.
- **Stack**: tumpukan LIFO untuk hunt yang ditunda (`DITUNDA`) saat pemain membaca papyrus baru sebelum hunt aktif selesai. Hunt yang tertunda akan otomatis dilanjutkan kembali setelah hunt aktif selesai.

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
