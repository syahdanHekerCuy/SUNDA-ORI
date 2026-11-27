#include "struktur.h"

#include <iostream>

namespace {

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
        root->key = booking->tanggal * 100 + booking->jamMulai;
        root->booking = booking;
        root->left = 0;
        root->right = 0;
    } else if (booking->tanggal * 100 + booking->jamMulai < root->key) {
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

void cariKeyRekursif(NodeBST* root, int key, bool& found) {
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
    Booking* previous = 0;
    Booking* current = s.firstBooking;
    bool found = false;
    while (current != 0 && !found) {
        if (current->id == idBooking) {
            found = true;
        } else {
            previous = current;
            current = current->next;
        }
    }
    if (found) {
        hapusBSTDenganID(s.rootJadwal, idBooking);
        if (previous == 0) {
            s.firstBooking = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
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
        int tanggalKey = root->key / 100;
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

bool tambahTim(Sistem& s, const std::string& nama, const std::string& kapten,
               const std::string& noHP) {
    Tim* node = new Tim;
    node->id = s.nextTimId;
    node->nama = nama;
    node->kapten = kapten;
    node->noHP = noHP;
    node->next = 0;
    node->next = s.firstTim;
    s.firstTim = node;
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
    Tim* previous = 0;
    Tim* current = s.firstTim;
    bool found = false;
    while (current != 0 && !found) {
        if (current->id == id) {
            found = true;
        } else {
            previous = current;
            current = current->next;
        }
    }
    if (found) {
        hapusRelasiTim(s, id);
        if (previous == 0) {
            s.firstTim = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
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
        node->next = 0;
        if (s.firstLapangan == 0) {
            s.firstLapangan = node;
        } else {
            Lapangan* current = s.firstLapangan;
            while (current->next != 0) {
                current = current->next;
            }
            current->next = node;
        }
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