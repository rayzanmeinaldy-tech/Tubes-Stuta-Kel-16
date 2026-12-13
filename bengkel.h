#ifndef BENGKEL_H_INCLUDED
#define BENGKEL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Struct Parent: Paket Servis
struct PaketServis {
    string kodePaket;
    string namaPaket;
    string kategoriMotor;
    int biayaJasa;
};

// Struct Child: Suku Cadang
struct SukuCadang {
    string kodePart;
    string namaPart;
    string merk;
    int hargaPart;
};

// Definisi Pointer
typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

// Elemen Sub-List Relasi (Menempel di Parent - Tipe A)
struct elmRelasi {
    int jumlahUnit;
    adrChild toChild;
    adrRelasi nextRelasi;
};

// Elemen List Parent (Paket Servis)
struct elmParent {
    PaketServis info;
    adrRelasi firstRelasi;
    adrParent next;
};

// Elemen List Child (Suku Cadang)
struct elmChild {
    SukuCadang info;
    adrChild next;
};

// Struktur List Utama
struct ListParent {
    adrParent first;
};

struct ListChild {
    adrChild first;
};

// Create List & Alokasi
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
adrParent alokasiParent(PaketServis x);
adrChild alokasiChild(SukuCadang x);
adrRelasi alokasiRelasi(adrChild C, int jumlahUnit);

// Spesifikasi a - s (Multi Linked List Tipe A)
void insertParent(ListParent &LP, adrParent P);                                         // a
void insertChild(ListChild &LC, adrChild C);                                            // b
void insertRelasi(ListParent &LP, ListChild LC, string kodePaket, string kodePart, int qty); // c
void deleteParent(ListParent &LP, string kodePaket);                                    // d
void deleteChild(ListParent &LP, ListChild &LC, string kodePart);                       // e
void deleteRelasi(ListParent &LP, string kodePaket, string kodePart);                   // f
adrParent findParent(ListParent LP, string kodePaket);                                  // g
adrChild findChild(ListChild LC, string kodePart);                                      // h
adrRelasi findRelasi(adrParent P, string kodePart);                                     // i
void showAllParent(ListParent LP);                                                      // j
void showAllChild(ListChild LC);                                                        // k
void showChildOfParent(ListParent LP, string kodePaket);                                // l
void showAllParentWithChild(ListParent LP);                                             // m
void showAllChildWithParent(ListParent LP, ListChild LC);                               // n
void showParentOfChild(ListParent LP, ListChild LC, string kodePart);                   // o
void countRelasiEveryParent(ListParent LP);                                             // p
int countRelasiOfChild(ListParent LP, ListChild LC, string kodePart);                   // q
int countChildWithoutRelasi(ListParent LP, ListChild LC);                               // r
void editRelasi(ListParent &LP, ListChild LC, string kodePaket, string kodePartLama, string kodePartBaru); // s

// Data Dummy untuk Pengujian Cepat
void loadDataDummy(ListParent &LP, ListChild &LC);

#endif
