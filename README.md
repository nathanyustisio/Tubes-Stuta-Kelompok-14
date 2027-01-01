# Pengelolaan Pendaftaran Turnamen E-Sports

Tugas Besar Struktur Data, S1 Teknologi Informasi, Telkom University.

Program C++ berbasis terminal untuk mencatat turnamen, tim, dan pendaftaran tim ke turnamen. Datanya disimpan dalam Multi Linked List (MLL) Tipe B. Satu tim bisa ikut banyak turnamen, dan satu turnamen bisa diikuti banyak tim.

## Anggota Kelompok 14

| Nama | NIM | Bagian |
|---|---|---|
| Nathan Yustisio Haertanto | 103062500127 | List turnamen, list relasi |
| Tian Nugraha | 103062500182 | List tim, list relasi |

## Struktur Data

Program memakai tiga Single Linked List. Data baru selalu ditambahkan di akhir list.

| List | Peran | Isi data |
|---|---|---|
| Turnamen | Parent | ID, nama turnamen, game, maksimal tim |
| Tim | Child | ID, nama tim, kapten, asal kota, jumlah pemain |
| Pendaftaran | Relasi | Nomor daftar, tanggal daftar, status bayar |

Setiap elemen pendaftaran punya pointer ke satu turnamen dan satu tim:

```mermaid
flowchart LR
    R1[Pendaftaran 1] -->|next| R2[Pendaftaran 2] -->|next| R3[Pendaftaran 3]
    R1 --> T1[Kampus Cup]
    R1 --> M1[Cihuy]
    R2 --> T1
    R2 --> M2[PRX]
    R3 --> T2[Liga Mahasiswa]
    R3 --> M2
```

## Fitur

| Menu | Kegunaan |
|---|---|
| 1–4 | Tambah, hapus, cari, dan tampilkan turnamen |
| 5–8 | Tambah, hapus, cari, dan tampilkan tim |
| 9–11 | Daftarkan tim ke turnamen, batalkan, dan cek pendaftaran |
| 12–13 | Tampilkan tim dari satu turnamen, atau turnamen dari satu tim |
| 14–15 | Tampilkan semua turnamen beserta timnya, dan sebaliknya |
| 16–17 | Hitung jumlah tim di satu turnamen, atau jumlah turnamen dari satu tim |
| 18–19 | Hitung tim yang belum ikut turnamen, dan turnamen yang belum punya tim |
| 20–21 | Ganti tim atau turnamen pada pendaftaran yang sudah ada |
| 0 | Keluar |

Aturan yang dijaga program:

- ID turnamen dan ID tim tidak boleh sama dengan yang sudah ada.
- Tim tidak bisa didaftarkan dua kali ke turnamen yang sama.
- Pendaftaran ditolak kalau kuota turnamen sudah penuh.
- Kalau turnamen atau tim dihapus, pendaftarannya ikut terhapus.

## Cara Menjalankan

Butuh compiler C++ seperti g++ (MinGW).

```bash
git clone https://github.com/nathanyustisio/Tubes-Stuta-Kelompok-14.git
cd Tubes-Stuta-Kelompok-14
g++ main.cpp turnamen.cpp tim.cpp relasi.cpp -o turnamen
```

Jalankan di Windows:

```bash
.\turnamen.exe
```

Jalankan di Linux atau macOS:

```bash
./turnamen
```

Kalau memakai Code::Blocks, buat project baru lalu masukkan semua file `.cpp` dan `.h` ke dalamnya.

## Contoh Output

Program sudah berisi data awal: 3 turnamen, 4 tim, dan 6 pendaftaran. Ini hasil menu 14 saat program baru dijalankan:

```text
TN01 - Kampus Cup (2/8 tim)
   - Cihuy [No. 1 | 01-12-2025 | Lunas]
   - PRX [No. 2 | 02-12-2025 | Lunas]
TN02 - Liga Mahasiswa (2/4 tim)
   - PRX [No. 3 | 03-12-2025 | Belum]
   - Tel-U Jakarta [No. 4 | 04-12-2025 | Lunas]
TN03 - PMCC (2/16 tim)
   - Pinggir Jurang [No. 5 | 05-12-2025 | Lunas]
   - Tel-U Jakarta [No. 6 | 06-12-2025 | Belum]
```

## Isi File

| File | Isi |
|---|---|
| `main.cpp` | Menu, input, dan data awal |
| `turnamen.h`, `turnamen.cpp` | List turnamen |
| `tim.h`, `tim.cpp` | List tim |
| `relasi.h`, `relasi.cpp` | List pendaftaran |

## Keterbatasan

- Data hanya tersimpan selama program berjalan. Setelah keluar, data kembali ke data awal.
- Format tanggal dan status bayar belum diperiksa, jadi harus diketik sesuai petunjuk.
- ID, tanggal, dan status bayar tidak boleh memakai spasi.
