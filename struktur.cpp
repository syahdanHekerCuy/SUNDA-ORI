#include "struktur.h"

#include <iostream>

namespace {

bool tanggalValid(int tanggal) {
    if (tanggal < 10000101 || tanggal > 99991231) return false;

    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;
    if (bulan < 1 || bulan > 12) return false;

    const int hariPerBulan[] = {31, 28, 31, 30, 31, 30,
                                31, 31, 30, 31, 30, 31};
    int maksimumHari = hariPerBulan[bulan - 1];
    bool kabisat = (tahun % 400 == 0) ||
                   (tahun % 4 == 0 && tahun % 100 != 0);
    if (bulan == 2 && kabisat) maksimumHari = 29;
    return hari >= 1 && hari <= maksimumHari;
}

// Operasi dasar singly linked list.
template <typename T>
void insertFirst(T*& first, T* node) {
    node->next = first;
    first = node;
}
template <typename T>
void insertLast(T*& first, T* node) {
    node->next = 0;
    if (first == 0) first = node;
    else {
        T* current = first;
        while (current->next != 0) current = current->next;
        current->next = node;
    }
}
template <typename T>
bool deleteNode(T*& first, T* target) {
    if (first == 0 || target == 0) return false;
    if (first == target) {
        first = first->next;
        delete target;
        return true;
    }
    T* previous = first;
    while (previous->next != 0 && previous->next != target)
        previous = previous->next;
    if (previous->next == 0) return false;
    previous->next = target->next;
    delete target;
    return true;
}

template <typename T>
bool insertAfter(T* posisi, T* node) {
    if (posisi == 0 || node == 0) return false;
    node->next = posisi->next;
    posisi->next = node;
    return true;
}
bool kodeLapanganSudahAda(Sistem& s, const std::string& kode) {
    Lapangan* current = s.firstLapangan;
    bool found = false;
    while (current != 0) {
        if (current->kode == kode) {
            found = true;
        }
        current = current->next;
    }
    return found;
}

void sisipBST(NodeBST*& root, Booking* booking) {
    if (root == 0) {
        root = new NodeBST;
        root->key = static_cast<long long>(booking->tanggal) * 100 + booking->jamMulai;
        root->booking = booking;
        root->left = 0;
        root->right = 0;
    } else if (static_cast<long long>(booking->tanggal) * 100 + booking->jamMulai < root->key) {
        sisipBST(root->left, booking);
    } else {
        // Key kembar selalu dimasukkan ke subtree kanan.
        sisipBST(root->right, booking);
    }
}

void printBooking(Booking* b) {
    if (b != 0) {
        std::cout << "ID booking: " << b->id
                  << " | Tim: " << b->tim->nama
                  << " | Lapangan: " << b->lapangan->kode
                  << " (" << b->lapangan->jenis << ")"
                  << " | Tanggal: " << b->tanggal
                  << " | Jam: ";
        if (b->jamMulai < 10) {
            std::cout << '0';
        }
        std::cout << b->jamMulai << ":00"
                  << " | Durasi: " << b->durasi << " jam"
                  << " | Bayar: " << (b->lunas ? "LUNAS" : "BELUM LUNAS")
                  << " | Status: " << (b->batal ? "BATAL" : "AKTIF") << '\n';
    }
}

void printInOrder(NodeBST* root) {
    if (root != 0) {
        printInOrder(root->left);
        printBooking(root->booking);
        printInOrder(root->right);
    }
}

void printPreOrder(NodeBST* root) {
    if (root != 0) {
        printBooking(root->booking);
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(NodeBST* root) {
    if (root != 0) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        printBooking(root->booking);
    }
}

int tinggi(NodeBST* root) {
    if (root == 0) {
        return 0;
    }
    int kiri = tinggi(root->left);
    int kanan = tinggi(root->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

int jumlahNode(NodeBST* root) {
    if (root == 0) {
        return 0;
    }
    return 1 + jumlahNode(root->left) + jumlahNode(root->right);
}

bool hapusBSTDenganID(NodeBST*& root, int idBooking) {
    bool removed = false;
    if (root != 0) {
        if (root->booking->id == idBooking) {
            NodeBST* target = root;
            if (root->left == 0) {
                root = root->right;
                delete target;
            } else if (root->right == 0) {
                root = root->left;
                delete target;
            } else {
                NodeBST** successorLink = &root->right;
                while ((*successorLink)->left != 0) {
                    successorLink = &((*successorLink)->left);
                }
                NodeBST* successor = *successorLink;
                root->key = successor->key;
                root->booking = successor->booking;
                *successorLink = successor->right;
                delete successor;
            }
            removed = true;
        } else {
            removed = hapusBSTDenganID(root->left, idBooking);
            if (!removed) {
                removed = hapusBSTDenganID(root->right, idBooking);
            }
        }
    }
    return removed;
}

void cariKeyRekursif(NodeBST* root, long long key, bool& found) {
    if (root != 0) {
        if (root->key == key) {
            printBooking(root->booking);
            found = true;
        }
        if (key <= root->key) {
            cariKeyRekursif(root->left, key, found);
        }
        if (key >= root->key) {
            cariKeyRekursif(root->right, key, found);
        }
    }
}

void hapusBST(NodeBST*& root) {
    if (root != 0) {
        hapusBST(root->left);
        hapusBST(root->right);
        delete root;
        root = 0;
    }
}

bool adaBentrok(Sistem& s, Lapangan* lapangan, int tanggal,
                int jamMulai, int durasi) {
    Booking* current = s.firstBooking;
    bool bentrok = false;
    while (current != 0) {
        if (!current->batal && current->lapangan == lapangan &&
            current->tanggal == tanggal &&
            jamMulai < current->jamMulai + current->durasi &&
            current->jamMulai < jamMulai + durasi) {
            bentrok = true;
        }
        current = current->next;
    }
    return bentrok;
}

bool hapusBookingInternal(Sistem& s, int idBooking) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0 && !found) {
        if (current->id == idBooking) {
            found = true;
        } else {
            current = current->next;
        }
    }
    if (found) {
        hapusBSTDenganID(s.rootJadwal, idBooking);
        deleteNode(s.firstBooking, current);
    }
    return found;
}

void hapusRelasiTim(Sistem& s, int idTim) {
    Booking* current = s.firstBooking;
    while (current != 0) {
        int nextId = current->id;
        bool cocok = current->tim->id == idTim;
        current = current->next;
        if (cocok) {
            hapusBookingInternal(s, nextId);
        }
    }
}

void hapusRelasiLapangan(Sistem& s, Lapangan* lapangan) {
    Booking* current = s.firstBooking;
    while (current != 0) {
        int nextId = current->id;
        bool cocok = current->lapangan == lapangan;
        current = current->next;
        if (cocok) {
            hapusBookingInternal(s, nextId);
        }
    }
}

void tampilkanSesiAktifTanggal(NodeBST* root, int tanggal, bool& ada) {
    if (root != 0) {
        int tanggalKey = static_cast<int>(root->key / 100);
        if (tanggalKey >= tanggal) {
            tampilkanSesiAktifTanggal(root->left, tanggal, ada);
        }
        if (tanggalKey == tanggal && !root->booking->batal) {
            printBooking(root->booking);
            ada = true;
        }
        if (tanggalKey <= tanggal) {
            tampilkanSesiAktifTanggal(root->right, tanggal, ada);
        }
    }
}

} // namespace

void initSistem(Sistem& s) {
    s.firstTim = 0;
    s.firstLapangan = 0;
    s.firstBooking = 0;
    s.rootJadwal = 0;
    s.nextTimId = 1;
    s.nextBookingId = 1;
}

bool sisipTimSetelah(Sistem& s, int idPosisi, const std::string& nama,
                     const std::string& kapten, const std::string& noHP) {
    Tim* posisi = cariTim(s, idPosisi);
    if (posisi == 0) return false;
    Tim* node = new Tim;
    node->id = s.nextTimId++;
    node->nama = nama;
    node->kapten = kapten;
    node->noHP = noHP;
    node->next = 0;
    return insertAfter(posisi, node);
}
bool sisipLapanganSetelah(Sistem& s, const std::string& kodePosisi,
                          const std::string& kode, const std::string& jenis,
                          int tarifPerJam, bool perawatan) {
    Lapangan* posisi = cariLapangan(s, kodePosisi);
    if (posisi == 0 || tarifPerJam <= 0 || kodeLapanganSudahAda(s, kode))
        return false;
    Lapangan* node = new Lapangan;
    node->kode = kode;
    node->jenis = jenis;
    node->tarifPerJam = tarifPerJam;
    node->perawatan = perawatan;
    node->next = 0;
    return insertAfter(posisi, node);
}
bool hapusBookingRelasi(Sistem& s, int idBooking) {
    return hapusBookingInternal(s, idBooking);
}
bool tambahTim(Sistem& s, const std::string& nama, const std::string& kapten,
               const std::string& noHP) {
    Tim* node = new Tim;
    node->id = s.nextTimId;
    node->nama = nama;
    node->kapten = kapten;
    node->noHP = noHP;
    insertFirst(s.firstTim, node);
    s.nextTimId = s.nextTimId + 1;
    return true;
}

Tim* cariTim(Sistem& s, int id) {
    Tim* current = s.firstTim;
    Tim* found = 0;
    while (current != 0) {
        if (current->id == id) {
            found = current;
        }
        current = current->next;
    }
    return found;
}

void tampilkanTim(Sistem& s) {
    Tim* current = s.firstTim;
    if (current == 0) {
        std::cout << "Belum ada data tim.\n";
    }
    while (current != 0) {
        std::cout << "ID " << current->id << " | " << current->nama
                  << " | Kapten: " << current->kapten
                  << " | HP: " << current->noHP << '\n';
        current = current->next;
    }
}

bool hapusTim(Sistem& s, int id) {
    Tim* current = s.firstTim;
    bool found = false;
    while (current != 0 && !found) {
        if (current->id == id) {
            found = true;
        } else {
            current = current->next;
        }
    }
    if (found) {
        hapusRelasiTim(s, id);
        deleteNode(s.firstTim, current);
    }
    return found;
}

bool tambahLapangan(Sistem& s, const std::string& kode, const std::string& jenis,
                    int tarifPerJam, bool perawatan) {
    bool success = false;
    if (!kodeLapanganSudahAda(s, kode)) {
        Lapangan* node = new Lapangan;
        node->kode = kode;
        node->jenis = jenis;
        node->tarifPerJam = tarifPerJam;
        node->perawatan = perawatan;
        insertLast(s.firstLapangan, node);
        success = true;
    }
    return success;
}

Lapangan* cariLapangan(Sistem& s, const std::string& kode) {
    Lapangan* current = s.firstLapangan;
    Lapangan* found = 0;
    while (current != 0) {
        if (current->kode == kode) {
            found = current;
        }
        current = current->next;
    }
    return found;
}

void tampilkanLapangan(Sistem& s) {
    Lapangan* current = s.firstLapangan;
    if (current == 0) {
        std::cout << "Belum ada data lapangan.\n";
    }
    while (current != 0) {
        std::cout << current->kode << " | " << current->jenis
                  << " | Tarif/jam: Rp" << current->tarifPerJam
                  << " | Status: " << (current->perawatan ? "PERAWATAN" : "TERSEDIA")
                  << '\n';
        current = current->next;
    }
}

bool ubahStatusPerawatan(Sistem& s, const std::string& kode, bool perawatan) {
    Lapangan* lapangan = cariLapangan(s, kode);
    bool found = lapangan != 0;
    if (found) {
        lapangan->perawatan = perawatan;
    }
    return found;
}

bool hapusLapangan(Sistem& s, const std::string& kode) {
    Lapangan* current = s.firstLapangan;
    bool found = false;
    while (current != 0 && !found) {
        if (current->kode == kode) {
            found = true;
        } else {
            current = current->next;
        }
    }
    if (found) {
        hapusRelasiLapangan(s, current);
        deleteNode(s.firstLapangan, current);
    }
    return found;
}

bool buatBooking(Sistem& s, int idTim, const std::string& kodeLapangan,
                 int tanggal, int jamMulai, int durasi, bool lunas) {
    Tim* tim = cariTim(s, idTim);
    Lapangan* lapangan = cariLapangan(s, kodeLapangan);
    bool success = false;
    if (tim != 0 && lapangan != 0 && !lapangan->perawatan &&
        tanggalValid(tanggal) && jamMulai >= 0 && jamMulai <= 23 && durasi > 0 &&
        jamMulai + durasi <= 24 && !adaBentrok(s, lapangan, tanggal, jamMulai, durasi)) {
        Booking* node = new Booking;
        node->id = s.nextBookingId;
        node->tanggal = tanggal;
        node->jamMulai = jamMulai;
        node->durasi = durasi;
        node->lunas = lunas;
        node->batal = false;
        node->tim = tim;
        node->lapangan = lapangan;
        insertFirst(s.firstBooking, node);
        sisipBST(s.rootJadwal, node);
        s.nextBookingId = s.nextBookingId + 1;
        success = true;
        std::cout << "Booking berhasil dibuat dengan ID " << node->id << ".\n";
    }
    return success;
}

void tampilkanBookingTim(Sistem& s, int idTim) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (current->tim->id == idTim) {
            printBooking(current);
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        std::cout << "Tim belum memiliki relasi booking.\n";
    }
}

void tampilkanBookingLapangan(Sistem& s, const std::string& kodeLapangan) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (current->lapangan->kode == kodeLapangan) {
            printBooking(current);
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        std::cout << "Lapangan belum memiliki relasi booking.\n";
    }
}

bool cekRelasi(Sistem& s, int idTim, const std::string& kodeLapangan) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (current->tim->id == idTim && current->lapangan->kode == kodeLapangan) {
            found = true;
        }
        current = current->next;
    }
    return found;
}

int hitungBookingTim(Sistem& s, int idTim) {
    Booking* current = s.firstBooking;
    int count = 0;
    while (current != 0) {
        if (current->tim->id == idTim) {
            count = count + 1;
        }
        current = current->next;
    }
    return count;
}

int hitungBookingLapangan(Sistem& s, const std::string& kodeLapangan) {
    Booking* current = s.firstBooking;
    int count = 0;
    while (current != 0) {
        if (current->lapangan->kode == kodeLapangan) {
            count = count + 1;
        }
        current = current->next;
    }
    return count;
}

bool batalkanBooking(Sistem& s, int idBooking) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (current->id == idBooking && !current->batal) {
            current->batal = true;
            found = true;
        }
        current = current->next;
    }
    return found;
}

bool ubahStatusBayar(Sistem& s, int idBooking, bool lunas) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (current->id == idBooking && !current->batal) {
            current->lunas = lunas;
            found = true;
        }
        current = current->next;
    }
    return found;
}

void tampilkanSemuaRelasi(Sistem& s) {
    Booking* current = s.firstBooking;
    if (current == 0) {
        std::cout << "Belum ada relasi booking.\n";
    }
    while (current != 0) {
        printBooking(current);
        current = current->next;
    }
}

void tampilkanRelasiSemuaTim(Sistem& s) {
    Tim* tim = s.firstTim;
    if (tim == 0) {
        std::cout << "Belum ada data tim.\n";
    }
    while (tim != 0) {
        std::cout << "\nTim " << tim->id << " - " << tim->nama << ":\n";
        Booking* booking = s.firstBooking;
        bool found = false;
        while (booking != 0) {
            if (booking->tim == tim) {
                printBooking(booking);
                found = true;
            }
            booking = booking->next;
        }
        if (!found) {
            std::cout << "  Belum ada booking.\n";
        }
        tim = tim->next;
    }
}

void tampilkanRelasiSemuaLapangan(Sistem& s) {
    Lapangan* lapangan = s.firstLapangan;
    if (lapangan == 0) {
        std::cout << "Belum ada data lapangan.\n";
    }
    while (lapangan != 0) {
        std::cout << "\nLapangan " << lapangan->kode << " (" << lapangan->jenis << "):\n";
        Booking* booking = s.firstBooking;
        bool found = false;
        while (booking != 0) {
            if (booking->lapangan == lapangan) {
                printBooking(booking);
                found = true;
            }
            booking = booking->next;
        }
        if (!found) {
            std::cout << "  Belum ada booking.\n";
        }
        lapangan = lapangan->next;
    }
}

void tampilkanSemuaBookingAktif(Sistem& s) {
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0) {
        if (!current->batal) {
            printBooking(current);
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        std::cout << "Tidak ada booking aktif.\n";
    }
}

void tampilkanBSTInOrder(Sistem& s) {
    if (s.rootJadwal == 0) {
        std::cout << "BST jadwal masih kosong.\n";
    }
    printInOrder(s.rootJadwal);
}

void tampilkanBSTPreOrder(Sistem& s) {
    if (s.rootJadwal == 0) {
        std::cout << "BST jadwal masih kosong.\n";
    }
    printPreOrder(s.rootJadwal);
}

void tampilkanBSTPostOrder(Sistem& s) {
    if (s.rootJadwal == 0) {
        std::cout << "BST jadwal masih kosong.\n";
    }
    printPostOrder(s.rootJadwal);
}

void cariBookingDenganKey(Sistem& s, long long key) {
    bool found = false;
    cariKeyRekursif(s.rootJadwal, key, found);
    if (!found) {
        std::cout << "Key jadwal tidak ditemukan.\n";
    }
}

void tampilkanJadwalTanggal(Sistem& s, int tanggal) {
    bool found = false;
    tampilkanSesiAktifTanggal(s.rootJadwal, tanggal, found);
    if (!found) {
        std::cout << "Tidak ada booking aktif pada tanggal tersebut.\n";
    }
}

void tampilkanInfoBST(Sistem& s) {
    if (s.rootJadwal == 0) {
        std::cout << "BST jadwal masih kosong.\n";
    } else {
        NodeBST* minNode = s.rootJadwal;
        NodeBST* maxNode = s.rootJadwal;
        while (minNode->left != 0) {
            minNode = minNode->left;
        }
        while (maxNode->right != 0) {
            maxNode = maxNode->right;
        }
        std::cout << "Key minimum: " << minNode->key << '\n'
                  << "Key maksimum: " << maxNode->key << '\n'
                  << "Tinggi BST: " << tinggi(s.rootJadwal) << '\n'
                  << "Jumlah node: " << jumlahNode(s.rootJadwal) << '\n';
    }
}

bool hapusNodeBSTBerdasarkanBooking(Sistem& s, int idBooking) {
    return hapusBookingInternal(s, idBooking);
}

void buatBookingDenganInput(Sistem& s) {
    int idTim;
    int tanggal;
    int jamMulai;
    int durasi;
    int statusBayar;
    std::string kodeLapangan;
    std::cout << "ID tim: ";
    std::cin >> idTim;
    std::cout << "Kode lapangan: ";
    std::cin >> kodeLapangan;
    std::cout << "Tanggal (YYYYMMDD): ";
    std::cin >> tanggal;
    std::cout << "Jam mulai (0-23): ";
    std::cin >> jamMulai;
    std::cout << "Durasi (jam): ";
    std::cin >> durasi;
    std::cout << "Sudah lunas? (1=ya, 0=belum): ";
    std::cin >> statusBayar;
    bool valid = tanggalValid(tanggal) &&
                 jamMulai >= 0 && jamMulai <= 23 && durasi > 0 &&
                 jamMulai + durasi <= 24;
    if (valid) {
        bool success = buatBooking(s, idTim, kodeLapangan, tanggal, jamMulai,
                                   durasi, statusBayar == 1);
        if (!success) {
            std::cout << "Booking gagal. Cek ID, lapangan, perawatan, jam, dan bentrok.\n";
        }
    } else {
        std::cout << "Tanggal kalender, jam, atau durasi tidak valid. Booking harus selesai pada hari yang sama.\n";
    }
}

void tampilkanJadwalSemuaLapangan(Sistem& s, int tanggal) {
    std::cout << "Jadwal semua lapangan tanggal " << tanggal << ":\n";
    tampilkanJadwalTanggal(s, tanggal);
}

void batalkanBookingDanTampilkanSlot(Sistem& s, int idBooking) {
    Booking* current = s.firstBooking;
    Booking* target = 0;
    while (current != 0) {
        if (current->id == idBooking) {
            target = current;
        }
        current = current->next;
    }
    if (target != 0 && batalkanBooking(s, idBooking)) {
        std::cout << "Booking dibatalkan. Slot yang tersedia kembali: "
                  << target->lapangan->kode << " tanggal " << target->tanggal
                  << " pukul ";
        if (target->jamMulai < 10) {
            std::cout << '0';
        }
        std::cout << target->jamMulai << ":00 sampai "
                  << target->jamMulai + target->durasi << ":00.\n";
    } else {
        std::cout << "ID booking tidak ditemukan atau sudah dibatalkan.\n";
    }
}

void tampilkanStatistik(Sistem& s) {
    Lapangan* currentLapangan = s.firstLapangan;
    Lapangan* topLapangan = 0;
    int maxJam = -1;
    while (currentLapangan != 0) {
        Booking* currentBooking = s.firstBooking;
        int totalJam = 0;
        while (currentBooking != 0) {
            if (!currentBooking->batal && currentBooking->lapangan == currentLapangan) {
                totalJam = totalJam + currentBooking->durasi;
            }
            currentBooking = currentBooking->next;
        }
        if (totalJam > maxJam) {
            maxJam = totalJam;
            topLapangan = currentLapangan;
        }
        currentLapangan = currentLapangan->next;
    }

    Tim* currentTim = s.firstTim;
    Tim* topTim = 0;
    long long maxPembayaran = -1;
    while (currentTim != 0) {
        Booking* currentBooking = s.firstBooking;
        long long totalBayar = 0;
        while (currentBooking != 0) {
            if (!currentBooking->batal && currentBooking->lunas &&
                currentBooking->tim == currentTim) {
                totalBayar = totalBayar +
                    static_cast<long long>(currentBooking->durasi) *
                    currentBooking->lapangan->tarifPerJam;
            }
            currentBooking = currentBooking->next;
        }
        if (totalBayar > maxPembayaran) {
            maxPembayaran = totalBayar;
            topTim = currentTim;
        }
        currentTim = currentTim->next;
    }

    if (topLapangan == 0) {
        std::cout << "Belum ada data lapangan.\n";
    } else {
        std::cout << "Lapangan dengan jam terpakai terbanyak: "
                  << topLapangan->kode << " (" << maxJam << " jam)\n";
    }
    if (topTim == 0) {
        std::cout << "Belum ada data tim.\n";
    } else {
        std::cout << "Tim dengan pembayaran lunas terbesar: "
                  << topTim->nama << " (Rp" << maxPembayaran << ")\n";
    }
}

void hapusSemuaData(Sistem& s) {
    hapusBST(s.rootJadwal);
    Booking* booking = s.firstBooking;
    while (booking != 0) {
        Booking* next = booking->next;
        delete booking;
        booking = next;
    }
    Tim* tim = s.firstTim;
    while (tim != 0) {
        Tim* next = tim->next;
        delete tim;
        tim = next;
    }
    Lapangan* lapangan = s.firstLapangan;
    while (lapangan != 0) {
        Lapangan* next = lapangan->next;
        delete lapangan;
        lapangan = next;
    }
    initSistem(s);
}
