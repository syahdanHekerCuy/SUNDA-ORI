#include "struktur.h"

#include <iostream>
#include <string>

namespace {

void menuTim(Sistem& s) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n=== MENU TIM ===\n"
                  << "1. Tambah tim\n"
                  << "2. Tambah tim setelah ID tertentu (insertAfter)\n"
                  << "3. Tampilkan semua tim\n"
                  << "4. Cari tim\n"
                  << "5. Hapus tim beserta booking\n"
                  << "0. Kembali\nPilihan: ";
        std::cin >> pilihan;
        if (pilihan == 1) {
            std::string nama;
            std::string kapten;
            std::string noHP;
            std::cin.ignore(10000, '\n');
            std::cout << "Nama tim: ";
            std::getline(std::cin, nama);
            std::cout << "Nama kapten: ";
            std::getline(std::cin, kapten);
            std::cout << "Nomor HP: ";
            std::getline(std::cin, noHP);
            tambahTim(s, nama, kapten, noHP);
            std::cout << "Tim berhasil ditambahkan.\n";
        } else if (pilihan == 2) {
            int idPosisi;
            std::string nama, kapten, noHP;
            std::cout << "Sisipkan setelah ID tim: ";
            std::cin >> idPosisi;
            std::cin.ignore(10000, '\n');
            std::cout << "Nama tim: "; std::getline(std::cin, nama);
            std::cout << "Nama kapten: "; std::getline(std::cin, kapten);
            std::cout << "Nomor HP: "; std::getline(std::cin, noHP);
            std::cout << (sisipTimSetelah(s, idPosisi, nama, kapten, noHP)
                          ? "Tim berhasil disisipkan.\n" : "ID posisi tidak ditemukan.\n");
        } else if (pilihan == 3) {
            tampilkanTim(s);
        } else if (pilihan == 4) {
            int id;
            std::cout << "ID tim: ";
            std::cin >> id;
            Tim* tim = cariTim(s, id);
            if (tim == 0) {
                std::cout << "Tim tidak ditemukan.\n";
            } else {
                std::cout << "ID " << tim->id << " | " << tim->nama
                          << " | Kapten: " << tim->kapten
                          << " | HP: " << tim->noHP << '\n';
            }
        } else if (pilihan == 5) {
            int id;
            std::cout << "ID tim yang dihapus: ";
            std::cin >> id;
            std::cout << (hapusTim(s, id) ? "Tim dan relasinya dihapus.\n"
                                          : "Tim tidak ditemukan.\n");
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuLapangan(Sistem& s) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n=== MENU LAPANGAN ===\n"
                  << "1. Tambah lapangan\n"
                  << "2. Tambah lapangan setelah kode tertentu (insertAfter)\n"
                  << "3. Tampilkan semua lapangan\n"
                  << "4. Ubah status perawatan\n"
                  << "5. Hapus lapangan beserta booking\n"
                  << "0. Kembali\nPilihan: ";
        std::cin >> pilihan;
        if (pilihan == 1) {
            std::string kode;
            std::string jenis;
            int tarif;
            int perawatan;
            std::cout << "Kode lapangan: ";
            std::cin >> kode;
            std::cout << "Jenis (futsal/badminton/basket): ";
            std::cin >> jenis;
            std::cout << "Tarif per jam (angka rupiah): ";
            std::cin >> tarif;
            std::cout << "Sedang perawatan? (1=ya, 0=tidak): ";
            std::cin >> perawatan;
            if (tarif > 0 && tambahLapangan(s, kode, jenis, tarif, perawatan == 1)) {
                std::cout << "Lapangan berhasil ditambahkan.\n";
            } else {
                std::cout << "Gagal. Tarif harus positif dan kode harus unik.\n";
            }
        } else if (pilihan == 2) {
            std::string posisi, kode, jenis;
            int tarif, perawatan;
            std::cout << "Sisipkan setelah kode lapangan: "; std::cin >> posisi;
            std::cout << "Kode baru: "; std::cin >> kode;
            std::cout << "Jenis (futsal/badminton/basket): "; std::cin >> jenis;
            std::cout << "Tarif per jam: "; std::cin >> tarif;
            std::cout << "Sedang perawatan? (1=ya, 0=tidak): "; std::cin >> perawatan;
            std::cout << (sisipLapanganSetelah(s, posisi, kode, jenis, tarif, perawatan == 1)
                          ? "Lapangan berhasil disisipkan.\n" : "Gagal menyisipkan lapangan.\n");
        } else if (pilihan == 3) {
            tampilkanLapangan(s);
        } else if (pilihan == 4) {
            std::string kode;
            int perawatan;
            std::cout << "Kode lapangan: ";
            std::cin >> kode;
            std::cout << "Sedang perawatan? (1=ya, 0=tidak): ";
            std::cin >> perawatan;
            if (ubahStatusPerawatan(s, kode, perawatan == 1)) {
                std::cout << "Status lapangan berhasil diperbarui.\n";
            } else {
                std::cout << "Lapangan tidak ditemukan.\n";
            }
        } else if (pilihan == 5) {
            std::string kode;
            std::cout << "Kode lapangan yang dihapus: ";
            std::cin >> kode;
            std::cout << (hapusLapangan(s, kode) ? "Lapangan dan relasinya dihapus.\n"
                                                 : "Lapangan tidak ditemukan.\n");
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuRelasi(Sistem& s) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n=== MENU RELASI / BOOKING ===\n"
                  << "1. Buat booking\n"
                  << "2. Tampilkan semua booking (termasuk batal)\n"
                  << "3. Tampilkan semua tim beserta booking\n"
                  << "4. Tampilkan semua lapangan beserta booking\n"
                  << "5. Tampilkan booking berdasarkan tim\n"
                  << "6. Tampilkan booking berdasarkan lapangan\n"
                  << "7. Cek relasi tim-lapangan\n"
                  << "8. Hitung booking tim\n"
                  << "9. Hitung booking lapangan\n"
                  << "10. Ubah status pembayaran\n"
                  << "11. Batalkan booking dan lihat slot kosong\n"
                  << "12. Hapus relasi booking permanen\n"
                  << "0. Kembali\nPilihan: ";
        std::cin >> pilihan;
        if (pilihan == 1) {
            buatBookingDenganInput(s);
        } else if (pilihan == 2) {
            tampilkanSemuaRelasi(s);
        } else if (pilihan == 3) {
            tampilkanRelasiSemuaTim(s);
        } else if (pilihan == 4) {
            tampilkanRelasiSemuaLapangan(s);
        } else if (pilihan == 5) {
            int id;
            std::cout << "ID tim: ";
            std::cin >> id;
            tampilkanBookingTim(s, id);
        } else if (pilihan == 6) {
            std::string kode;
            std::cout << "Kode lapangan: ";
            std::cin >> kode;
            tampilkanBookingLapangan(s, kode);
        } else if (pilihan == 7) {
            int id;
            std::string kode;
            std::cout << "ID tim: ";
            std::cin >> id;
            std::cout << "Kode lapangan: ";
            std::cin >> kode;
            std::cout << (cekRelasi(s, id, kode) ? "Relasi ditemukan.\n"
                                                 : "Relasi belum ditemukan.\n");
        } else if (pilihan == 8) {
            int id;
            std::cout << "ID tim: ";
            std::cin >> id;
            std::cout << "Jumlah booking: " << hitungBookingTim(s, id) << '\n';
        } else if (pilihan == 9) {
            std::string kode;
            std::cout << "Kode lapangan: ";
            std::cin >> kode;
            std::cout << "Jumlah booking: " << hitungBookingLapangan(s, kode) << '\n';
        } else if (pilihan == 10) {
            int id;
            int lunas;
            std::cout << "ID booking: ";
            std::cin >> id;
            std::cout << "Sudah lunas? (1=ya, 0=belum): ";
            std::cin >> lunas;
            std::cout << (ubahStatusBayar(s, id, lunas == 1)
                          ? "Status pembayaran diperbarui.\n"
                          : "Booking tidak ditemukan atau sudah batal.\n");
        } else if (pilihan == 11) {
            int id;
            std::cout << "ID booking: ";
            std::cin >> id;
            batalkanBookingDanTampilkanSlot(s, id);
        } else if (pilihan == 12) {
            int id;
            std::cout << "ID booking yang dihapus permanen: ";
            std::cin >> id;
            std::cout << (hapusNodeBSTBerdasarkanBooking(s, id)
                          ? "Relasi dan node BST sudah dihapus.\n"
                          : "ID booking tidak ditemukan.\n");
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuBST(Sistem& s) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n=== MENU BST JADWAL ===\n"
                  << "1. In-order\n"
                  << "2. Pre-order\n"
                  << "3. Post-order\n"
                  << "4. Cari berdasarkan key YYYYMMDDHH\n"
                  << "5. Tampilkan info BST\n"
                  << "0. Kembali\nPilihan: ";
        std::cin >> pilihan;
        if (pilihan == 1) {
            tampilkanBSTInOrder(s);
        } else if (pilihan == 2) {
            tampilkanBSTPreOrder(s);
        } else if (pilihan == 3) {
            tampilkanBSTPostOrder(s);
        } else if (pilihan == 4) {
            long long key;
            std::cout << "Key (YYYYMMDDHH, contoh 2026112719): ";
            std::cin >> key;
            cariBookingDenganKey(s, key);
        } else if (pilihan == 5) {
            tampilkanInfoBST(s);
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak tersedia.\n";
        }
    }
}

} // namespace

int main() {
    Sistem sistem;
    initSistem(sistem);
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n=== BOOKING LAPANGAN OLAHRAGA ===\n"
                  << "1. Kelola tim\n"
                  << "2. Kelola lapangan\n"
                  << "3. Kelola booking\n"
                  << "4. Jadwal semua lapangan per tanggal\n"
                  << "5. Statistik\n"
                  << "6. Operasi BST\n"
                  << "0. Keluar\nPilihan: ";
        std::cin >> pilihan;
        if (pilihan == 1) {
            menuTim(sistem);
        } else if (pilihan == 2) {
            menuLapangan(sistem);
        } else if (pilihan == 3) {
            menuRelasi(sistem);
        } else if (pilihan == 4) {
            int tanggal;
            std::cout << "Tanggal (YYYYMMDD): ";
            std::cin >> tanggal;
            tampilkanJadwalSemuaLapangan(sistem, tanggal);
        } else if (pilihan == 5) {
            tampilkanStatistik(sistem);
        } else if (pilihan == 6) {
            menuBST(sistem);
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak tersedia.\n";
        }
    }
    hapusSemuaData(sistem);
    std::cout << "Program selesai.\n";
    return 0;
}
