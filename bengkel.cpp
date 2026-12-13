#include "bengkel.h"

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrParent alokasiParent(PaketServis x) {
    adrParent P = new elmParent;
    P->info = x;
    P->firstRelasi = NULL;
    P->next = NULL;
    return P;
}

adrChild alokasiChild(SukuCadang x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

adrRelasi alokasiRelasi(adrChild C, int jumlahUnit) {
    adrRelasi R = new elmRelasi;
    R->jumlahUnit = jumlahUnit;
    R->toChild = C;
    R->nextRelasi = NULL;
    return R;
}

// a. Insert element parent (Insert Last, tolak jika kodePaket duplikat)
void insertParent(ListParent &LP, adrParent P) {
    if (findParent(LP, P->info.kodePaket) != NULL) {
        cout << "[Gagal] Kode paket " << P->info.kodePaket << " sudah terdaftar!\n";
        delete P;
        return;
    }
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        adrParent Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "[Sukses] Paket servis berhasil ditambahkan.\n";
}

// b. Insert element child (Insert Last, tolak jika kodePart duplikat)
void insertChild(ListChild &LC, adrChild C) {
    if (findChild(LC, C->info.kodePart) != NULL) {
        cout << "[Gagal] Kode suku cadang " << C->info.kodePart << " sudah terdaftar!\n";
        delete C;
        return;
    }
    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrChild Q = LC.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "[Sukses] Suku cadang berhasil ditambahkan.\n";
}

// c. Insert element relation (Insert Last pada sub-list parent)
void insertRelasi(ListParent &LP, ListChild LC, string kodePaket, string kodePart, int qty) {
    adrParent P = findParent(LP, kodePaket);
    adrChild C = findChild(LC, kodePart);

    if (P == NULL || C == NULL) {
        cout << "[Gagal] Paket servis atau suku cadang tidak ditemukan!\n";
        return;
    }
    if (findRelasi(P, kodePart) != NULL) {
        cout << "[Gagal] Suku cadang tersebut sudah ada di dalam paket ini!\n";
        return;
    }

    adrRelasi R = alokasiRelasi(C, qty);
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->nextRelasi != NULL) {
            Q = Q->nextRelasi;
        }
        Q->nextRelasi = R;
    }
    cout << "[Sukses] Relasi berhasil ditambahkan.\n";
}

// d. Delete element parent (Hapus semua relasi di dalamnya dulu, lalu hapus parent)
void deleteParent(ListParent &LP, string kodePaket) {
    adrParent P = findParent(LP, kodePaket);
    if (P == NULL) {
        cout << "[Gagal] Paket servis tidak ditemukan.\n";
        return;
    }

    // Hapus seluruh sub-list relasi milik P
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        adrRelasi tempR = R;
        R = R->nextRelasi;
        delete tempR;
    }
    P->firstRelasi = NULL;

    // Hapus node P dari ListParent
    if (P == LP.first) {
        LP.first = P->next;
    } else {
        adrParent prev = LP.first;
        while (prev->next != P) {
            prev = prev->next;
        }
        prev->next = P->next;
    }
    delete P;
    cout << "[Sukses] Paket servis dan seluruh relasinya berhasil dihapus.\n";
}

// e. Delete element child (Hapus semua relasi di semua parent yang menunjuk ke child ini dulu)
void deleteChild(ListParent &LP, ListChild &LC, string kodePart) {
    adrChild C = findChild(LC, kodePart);
    if (C == NULL) {
        cout << "[Gagal] Suku cadang tidak ditemukan.\n";
        return;
    }

    // Telusuri semua parent untuk hapus relasi ke C
    adrParent P = LP.first;
    while (P != NULL) {
        if (findRelasi(P, kodePart) != NULL) {
            deleteRelasi(LP, P->info.kodePaket, kodePart);
        }
        P = P->next;
    }

    // Hapus node C dari ListChild
    if (C == LC.first) {
        LC.first = C->next;
    } else {
        adrChild prev = LC.first;
        while (prev->next != C) {
            prev = prev->next;
        }
        prev->next = C->next;
    }
    delete C;
    cout << "[Sukses] Suku cadang beserta relasinya berhasil dihapus.\n";
}

// f. Delete element relation
void deleteRelasi(ListParent &LP, string kodePaket, string kodePart) {
    adrParent P = findParent(LP, kodePaket);
    if (P == NULL) {
        cout << "[Gagal] Paket servis tidak ditemukan.\n";
        return;
    }

    adrRelasi R = P->firstRelasi;
    adrRelasi prev = NULL;
    while (R != NULL && R->toChild->info.kodePart != kodePart) {
        prev = R;
        R = R->nextRelasi;
    }

    if (R == NULL) {
        cout << "[Gagal] Relasi tidak ditemukan.\n";
        return;
    }

    if (prev == NULL) {
        P->firstRelasi = R->nextRelasi;
    } else {
        prev->nextRelasi = R->nextRelasi;
    }
    delete R;
    cout << "[Sukses] Relasi berhasil dihapus.\n";
}

// g. Find element parent
adrParent findParent(ListParent LP, string kodePaket) {
    adrParent P = LP.first;
    while (P != NULL) {
        if (P->info.kodePaket == kodePaket) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// h. Find element child
adrChild findChild(ListChild LC, string kodePart) {
    adrChild C = LC.first;
    while (C != NULL) {
        if (C->info.kodePart == kodePart) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

// i. Find element relation
adrRelasi findRelasi(adrParent P, string kodePart) {
    if (P == NULL) return NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (R->toChild->info.kodePart == kodePart) {
            return R;
        }
        R = R->nextRelasi;
    }
    return NULL;
}

// j. Show all data di List Parent
void showAllParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "List Paket Servis kosong.\n";
        return;
    }
    cout << "=== DAFTAR PAKET SERVIS ===\n";
    adrParent P = LP.first;
    while (P != NULL) {
        cout << "[" << P->info.kodePaket << "] " << P->info.namaPaket
             << " | Motor: " << P->info.kategoriMotor
             << " | Jasa: Rp" << P->info.biayaJasa << endl;
        P = P->next;
    }
}

// k. Show all data di List Child
void showAllChild(ListChild LC) {
    if (LC.first == NULL) {
        cout << "List Suku Cadang kosong.\n";
        return;
    }
    cout << "=== DAFTAR SUKU CADANG ===\n";
    adrChild C = LC.first;
    while (C != NULL) {
        cout << "[" << C->info.kodePart << "] " << C->info.namaPart
             << " | Merk: " << C->info.merk
             << " | Harga: Rp" << C->info.hargaPart << endl;
        C = C->next;
    }
}

// l. Show data child dari parent tertentu
void showChildOfParent(ListParent LP, string kodePaket) {
    adrParent P = findParent(LP, kodePaket);
    if (P == NULL) {
        cout << "Paket servis tidak ditemukan.\n";
        return;
    }
    cout << "Kebutuhan Suku Cadang untuk Paket [" << P->info.kodePaket << "] " << P->info.namaPaket << ":\n";
    adrRelasi R = P->firstRelasi;
    if (R == NULL) {
        cout << "  - Belum ada suku cadang pada paket ini.\n";
        return;
    }
    while (R != NULL) {
        cout << "  -> [" << R->toChild->info.kodePart << "] " << R->toChild->info.namaPart
             << " (Qty: " << R->jumlahUnit << " unit, Harga: Rp" << R->toChild->info.hargaPart << ")\n";
        R = R->nextRelasi;
    }
}

// m. Show setiap data parent beserta data child yang berelasi dengannya
void showAllParentWithChild(ListParent LP) {
    if (LP.first == NULL) {
        cout << "List Paket Servis kosong.\n";
        return;
    }
    cout << "=== PAKET SERVIS BESERTA SUKU CADANG ===\n";
    adrParent P = LP.first;
    while (P != NULL) {
        cout << "[" << P->info.kodePaket << "] " << P->info.namaPaket
             << " (" << P->info.kategoriMotor << " - Rp" << P->info.biayaJasa << ")\n";
        adrRelasi R = P->firstRelasi;
        if (R == NULL) {
            cout << "   (Belum ada suku cadang)\n";
        } else {
            while (R != NULL) {
                cout << "   * " << R->toChild->info.namaPart << " [" << R->toChild->info.kodePart
                     << "] - Qty: " << R->jumlahUnit << endl;
                R = R->nextRelasi;
            }
        }
        P = P->next;
    }
}

// n. Show data child beserta data parent yang masing-masing child miliki
void showAllChildWithParent(ListParent LP, ListChild LC) {
    if (LC.first == NULL) {
        cout << "List Suku Cadang kosong.\n";
        return;
    }
    cout << "=== SUKU CADANG BESERTA PAKET YANG MENGGUNAKAN ===\n";
    adrChild C = LC.first;
    while (C != NULL) {
        cout << "[" << C->info.kodePart << "] " << C->info.namaPart << " (" << C->info.merk << ")\n";
        bool dipakai = false;
        adrParent P = LP.first;
        while (P != NULL) {
            adrRelasi R = findRelasi(P, C->info.kodePart);
            if (R != NULL) {
                cout << "   * Dipakai di: [" << P->info.kodePaket << "] " << P->info.namaPaket
                     << " (Qty: " << R->jumlahUnit << ")\n";
                dipakai = true;
            }
            P = P->next;
        }
        if (!dipakai) {
            cout << "   (Belum digunakan pada paket servis mana pun)\n";
        }
        C = C->next;
    }
}

// o. Show data parent yang berelasi dengan child tertentu
void showParentOfChild(ListParent LP, ListChild LC, string kodePart) {
    adrChild C = findChild(LC, kodePart);
    if (C == NULL) {
        cout << "Suku cadang tidak ditemukan.\n";
        return;
    }
    cout << "Paket Servis yang menggunakan [" << C->info.kodePart << "] " << C->info.namaPart << ":\n";
    bool ada = false;
    adrParent P = LP.first;
    while (P != NULL) {
        adrRelasi R = findRelasi(P, kodePart);
        if (R != NULL) {
            cout << "  -> [" << P->info.kodePaket << "] " << P->info.namaPaket
                 << " (Qty: " << R->jumlahUnit << ")\n";
            ada = true;
        }
        P = P->next;
    }
    if (!ada) {
        cout << "  - Tidak ada paket servis yang menggunakan suku cadang ini.\n";
    }
}

// p. Count relation dari setiap element parent
void countRelasiEveryParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "List Paket Servis kosong.\n";
        return;
    }
    cout << "=== JUMLAH JENIS SUKU CADANG PER PAKET ===\n";
    adrParent P = LP.first;
    while (P != NULL) {
        int count = 0;
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            count++;
            R = R->nextRelasi;
        }
        cout << "[" << P->info.kodePaket << "] " << P->info.namaPaket << " : " << count << " jenis suku cadang\n";
        P = P->next;
    }
}

// q. Count relation yang dimiliki oleh child tertentu
int countRelasiOfChild(ListParent LP, ListChild LC, string kodePart) {
    if (findChild(LC, kodePart) == NULL) return -1;
    int count = 0;
    adrParent P = LP.first;
    while (P != NULL) {
        if (findRelasi(P, kodePart) != NULL) {
            count++;
        }
        P = P->next;
    }
    return count;
}

// r. Count element child yang tidak memiliki relasi
int countChildWithoutRelasi(ListParent LP, ListChild LC) {
    int count = 0;
    adrChild C = LC.first;
    while (C != NULL) {
        if (countRelasiOfChild(LP, LC, C->info.kodePart) == 0) {
            count++;
        }
        C = C->next;
    }
    return count;
}

// s. Edit relasi / mengganti child dari parent tertentu
void editRelasi(ListParent &LP, ListChild LC, string kodePaket, string kodePartLama, string kodePartBaru) {
    adrParent P = findParent(LP, kodePaket);
    adrChild CBaru = findChild(LC, kodePartBaru);

    if (P == NULL || CBaru == NULL) {
        cout << "[Gagal] Paket servis atau suku cadang pengganti tidak ditemukan.\n";
        return;
    }
    adrRelasi R = findRelasi(P, kodePartLama);
    if (R == NULL) {
        cout << "[Gagal] Suku cadang lama tidak ada dalam paket servis ini.\n";
        return;
    }
    if (findRelasi(P, kodePartBaru) != NULL) {
        cout << "[Gagal] Suku cadang pengganti sudah terdaftar di paket ini.\n";
        return;
    }

    R->toChild = CBaru;
    cout << "[Sukses] Suku cadang pada paket berhasil diganti.\n";
}

// Data Dummy Pengujian
void loadDataDummy(ListParent &LP, ListChild &LC) {
    insertParent(LP, alokasiParent({"PK01", "Servis Ringan", "Matic", 75000}));
    insertParent(LP, alokasiParent({"PK02", "Tune Up", "Sport", 100000}));
    insertParent(LP, alokasiParent({"PK03", "Ganti Ban", "Bebek", 30000}));

    insertChild(LC, alokasiChild({"SC01", "Busi NGK", "NGK", 25000}));
    insertChild(LC, alokasiChild({"SC02", "Oli MPX2", "AHM", 55000}));
    insertChild(LC, alokasiChild({"SC03", "Kampas Rem", "AHM", 45000}));

    insertRelasi(LP, LC, "PK01", "SC01", 1);
    insertRelasi(LP, LC, "PK01", "SC02", 2);
    insertRelasi(LP, LC, "PK02", "SC02", 1);
}
