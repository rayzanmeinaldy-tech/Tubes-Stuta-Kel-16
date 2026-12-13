#include "bengkel.h"

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    do {
        cout << "\n=======================================================\n";
        cout << "  SISTEM PAKET SERVIS BENGKEL & SUKU CADANG (MLL TIPE A)\n";
        cout << "=======================================================\n";
        cout << "1.  Insert Paket Servis (a)\n";
        cout << "2.  Insert Suku Cadang (b)\n";
        cout << "3.  Insert Relasi Paket - Suku Cadang (c)\n";
        cout << "4.  Delete Paket Servis (d)\n";
        cout << "5.  Delete Suku Cadang (e)\n";
        cout << "6.  Delete Relasi Paket - Suku Cadang (f)\n";
        cout << "7.  Find Paket Servis (g)\n";
        cout << "8.  Find Suku Cadang (h)\n";
        cout << "9.  Find Relasi (i)\n";
        cout << "10. Show All Paket Servis (j)\n";
        cout << "11. Show All Suku Cadang (k)\n";
        cout << "12. Show Suku Cadang dari Paket Tertentu (l)\n";
        cout << "13. Show Semua Paket Beserta Suku Cadangnya (m)\n";
        cout << "14. Show Semua Suku Cadang Beserta Paketnya (n)\n";
        cout << "15. Show Paket dari Suku Cadang Tertentu (o)\n";
        cout << "16. Count Relasi Setiap Paket (p)\n";
        cout << "17. Count Relasi Suku Cadang Tertentu (q)\n";
        cout << "18. Count Suku Cadang Tanpa Relasi (r)\n";
        cout << "19. Edit Relasi / Ganti Suku Cadang pada Paket (s)\n";
        cout << "99. Load Data Dummy Contoh\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            PaketServis x;
            cout << "Kode Paket     : "; cin >> x.kodePaket;
            cin.ignore();
            cout << "Nama Paket     : "; getline(cin, x.namaPaket);
            cout << "Kategori Motor : "; getline(cin, x.kategoriMotor);
            cout << "Biaya Jasa     : "; cin >> x.biayaJasa;
            insertParent(LP, alokasiParent(x));
        } else if (pilihan == 2) {
            SukuCadang x;
            cout << "Kode Part  : "; cin >> x.kodePart;
            cin.ignore();
            cout << "Nama Part  : "; getline(cin, x.namaPart);
            cout << "Merk       : "; getline(cin, x.merk);
            cout << "Harga Part : "; cin >> x.hargaPart;
            insertChild(LC, alokasiChild(x));
        } else if (pilihan == 3) {
            string kp, kc; int qty;
            cout << "Kode Paket     : "; cin >> kp;
            cout << "Kode Part      : "; cin >> kc;
            cout << "Jumlah Unit    : "; cin >> qty;
            insertRelasi(LP, LC, kp, kc, qty);
        } else if (pilihan == 4) {
            string kp;
            cout << "Kode Paket yang dihapus: "; cin >> kp;
            deleteParent(LP, kp);
        } else if (pilihan == 5) {
            string kc;
            cout << "Kode Part yang dihapus: "; cin >> kc;
            deleteChild(LP, LC, kc);
        } else if (pilihan == 6) {
            string kp, kc;
            cout << "Kode Paket: "; cin >> kp;
            cout << "Kode Part : "; cin >> kc;
            deleteRelasi(LP, kp, kc);
        } else if (pilihan == 7) {
            string kp;
            cout << "Cari Kode Paket: "; cin >> kp;
            adrParent P = findParent(LP, kp);
            if (P != NULL) cout << "Ditemukan: " << P->info.namaPaket << " (Rp" << P->info.biayaJasa << ")\n";
            else cout << "Paket tidak ditemukan.\n";
        } else if (pilihan == 8) {
            string kc;
            cout << "Cari Kode Part: "; cin >> kc;
            adrChild C = findChild(LC, kc);
            if (C != NULL) cout << "Ditemukan: " << C->info.namaPart << " (Rp" << C->info.hargaPart << ")\n";
            else cout << "Suku cadang tidak ditemukan.\n";
        } else if (pilihan == 9) {
            string kp, kc;
            cout << "Kode Paket: "; cin >> kp;
            cout << "Kode Part : "; cin >> kc;
            adrRelasi R = findRelasi(findParent(LP, kp), kc);
            if (R != NULL) cout << "Relasi ditemukan! Qty: " << R->jumlahUnit << " unit.\n";
            else cout << "Relasi tidak ditemukan.\n";
        } else if (pilihan == 10) {
            showAllParent(LP);
        } else if (pilihan == 11) {
            showAllChild(LC);
        } else if (pilihan == 12) {
            string kp;
            cout << "Kode Paket: "; cin >> kp;
            showChildOfParent(LP, kp);
        } else if (pilihan == 13) {
            showAllParentWithChild(LP);
        } else if (pilihan == 14) {
            showAllChildWithParent(LP, LC);
        } else if (pilihan == 15) {
            string kc;
            cout << "Kode Part: "; cin >> kc;
            showParentOfChild(LP, LC, kc);
        } else if (pilihan == 16) {
            countRelasiEveryParent(LP);
        } else if (pilihan == 17) {
            string kc;
            cout << "Kode Part: "; cin >> kc;
            int h = countRelasiOfChild(LP, LC, kc);
            if (h == -1) cout << "Suku cadang tidak ditemukan.\n";
            else cout << "Dipakai oleh " << h << " paket servis.\n";
        } else if (pilihan == 18) {
            cout << "Jumlah suku cadang tanpa relasi: " << countChildWithoutRelasi(LP, LC) << endl;
        } else if (pilihan == 19) {
            string kp, lama, baru;
            cout << "Kode Paket      : "; cin >> kp;
            cout << "Kode Part Lama  : "; cin >> lama;
            cout << "Kode Part Baru  : "; cin >> baru;
            editRelasi(LP, LC, kp, lama, baru);
        } else if (pilihan == 99) {
            loadDataDummy(LP, LC);
        }
    } while (pilihan != 0);

    return 0;
}
