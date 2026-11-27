# Booking Lapangan Olahraga

Program berbasis C++ untuk mengelola data tim, lapangan olahraga, dan pemesanan jadwal lapangan. Project ini menggunakan **singly linked list** untuk menyimpan data dan relasi booking, serta **Binary Search Tree (BST)** untuk mengelola jadwal berdasarkan tanggal dan jam mulai.

## Fitur

- Menambah, mencari, menampilkan, menyisipkan, dan menghapus data tim.
- Menambah, menampilkan, menyisipkan, mengubah status perawatan, dan menghapus data lapangan.
- Membuat booking dengan validasi tim, lapangan, status perawatan, tanggal kalender, jam, durasi, dan bentrok jadwal.
- Menampilkan booking berdasarkan tim atau lapangan serta menghitung jumlah booking.
- Mengubah status pembayaran dan membatalkan booking.
- Menghapus booking beserta node BST dan relasinya.
- Menampilkan traversal BST (in-order, pre-order, post-order), mencari jadwal berdasarkan key, dan melihat statistik BST.
- Menampilkan jadwal seluruh lapangan untuk tanggal tertentu.

## Struktur data

- **Singly linked list**: menyimpan data `Tim`, `Lapangan`, dan `Booking`.
- **Relasi booking**: setiap booking menunjuk ke satu tim dan satu lapangan.
- **Binary Search Tree**: menyimpan pointer booking dengan key `YYYYMMDD * 100 + jamMulai` agar jadwal dapat ditelusuri berdasarkan urutan tanggal dan jam.

## File project

- `main.cpp` — menu utama dan menu pengelolaan program.
- `struktur.h` — deklarasi struktur data dan fungsi.
- `struktur.cpp` — implementasi linked list, relasi booking, dan BST.

## Cara compile dan menjalankan

Pastikan compiler C++ tersedia (misalnya `g++`), lalu jalankan dari folder project:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp struktur.cpp -o booking
./booking
```

Pada macOS, perintah compile dan menjalankan program sama jika compiler C++ tersedia melalui Command Line Tools.

## Format input penting

- Tanggal menggunakan format `YYYYMMDD`, misalnya `20261127`. Tanggal kalender yang tidak valid akan ditolak.
- Jam mulai menggunakan angka `0` sampai `23`.
- Durasi menggunakan satuan jam dan booking harus selesai paling lambat pukul `24:00` pada hari yang sama.
- Tarif lapangan dimasukkan sebagai angka rupiah tanpa pemisah ribuan.

## Catatan

Data disimpan di memori selama program berjalan dan akan dibersihkan saat program ditutup. Belum ada penyimpanan permanen ke database atau file.
