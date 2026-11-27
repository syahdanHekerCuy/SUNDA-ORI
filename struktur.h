#ifndef STRUKTUR_H
#define STRUKTUR_H

#include <string>

struct Tim {
    int id;
    std::string nama;
    std::string kapten;
    std::string noHP;
    Tim* next;
};

struct Lapangan {
    std::string kode;
    std::string jenis;
    int tarifPerJam;
    bool perawatan;
    Lapangan* next;
};

struct Booking {
    int id;
    int tanggal;       
    int jamMulai;     
    int durasi;        
    bool lunas;
    bool batal;
    Tim* tim;
    Lapangan* lapangan;
    Booking* next;
};

struct NodeBST {
    long long key;     
    Booking* booking;
    NodeBST* left;
    NodeBST* right;
};

struct Sistem {
    Tim* firstTim;
    Lapangan* firstLapangan;
    Booking* firstBooking;
    NodeBST* rootJadwal;
    int nextTimId;
    int nextBookingId;
};

void initSistem(Sistem& s);

// Operasi list dasar (insertFirst, insertLast, insertAfter, delete).
bool sisipTimSetelah(Sistem& s, int idPosisi, const std::string& nama,
                     const std::string& kapten, const std::string& noHP);
bool sisipLapanganSetelah(Sistem& s, const std::string& kodePosisi,
                          const std::string& kode, const std::string& jenis,
                          int tarifPerJam, bool perawatan);
bool hapusBookingRelasi(Sistem& s, int idBooking);

bool tambahTim(Sistem& s, const std::string& nama, const std::string& kapten,
               const std::string& noHP);
Tim* cariTim(Sistem& s, int id);
void tampilkanTim(Sistem& s);
bool hapusTim(Sistem& s, int id);

bool tambahLapangan(Sistem& s, const std::string& kode, const std::string& jenis,
                    int tarifPerJam, bool perawatan);
Lapangan* cariLapangan(Sistem& s, const std::string& kode);
void tampilkanLapangan(Sistem& s);
bool ubahStatusPerawatan(Sistem& s, const std::string& kode, bool perawatan);
bool hapusLapangan(Sistem& s, const std::string& kode);

bool buatBooking(Sistem& s, int idTim, const std::string& kodeLapangan,
                 int tanggal, int jamMulai, int durasi, bool lunas);
void tampilkanBookingTim(Sistem& s, int idTim);
void tampilkanBookingLapangan(Sistem& s, const std::string& kodeLapangan);
bool cekRelasi(Sistem& s, int idTim, const std::string& kodeLapangan);
int hitungBookingTim(Sistem& s, int idTim);
int hitungBookingLapangan(Sistem& s, const std::string& kodeLapangan);
bool batalkanBooking(Sistem& s, int idBooking);
bool ubahStatusBayar(Sistem& s, int idBooking, bool lunas);
void tampilkanSemuaRelasi(Sistem& s);
void tampilkanRelasiSemuaTim(Sistem& s);
void tampilkanRelasiSemuaLapangan(Sistem& s);
void tampilkanSemuaBookingAktif(Sistem& s);

void tampilkanBSTInOrder(Sistem& s);
void tampilkanBSTPreOrder(Sistem& s);
void tampilkanBSTPostOrder(Sistem& s);
void cariBookingDenganKey(Sistem& s, long long key);
void tampilkanJadwalTanggal(Sistem& s, int tanggal);
void tampilkanInfoBST(Sistem& s);
bool hapusNodeBSTBerdasarkanBooking(Sistem& s, int idBooking);

void buatBookingDenganInput(Sistem& s);
void tampilkanJadwalSemuaLapangan(Sistem& s, int tanggal);
void batalkanBookingDanTampilkanSlot(Sistem& s, int idBooking);
void tampilkanStatistik(Sistem& s);

void hapusSemuaData(Sistem& s);

#endif