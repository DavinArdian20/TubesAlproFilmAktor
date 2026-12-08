#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// ============================================================
//                      POINTER TYPEDEF
// ============================================================
typedef struct elemenFilm *adrFilm;
typedef struct elemenAktor *adrAktor;
typedef struct elemenRelasi *adrRelasi;
typedef struct nodeBST *BSTFilm;
typedef struct nodeBST *adrBST;

// ============================================================
//                     STRUKTUR DATA INFO
// ============================================================
struct Film {
    string kode;
    string judul;
    int tahunRilis;
    string genre;
    int rating;
};

struct Aktor {
    string id;
    string nama;
    string negaraAsal;
};

struct Relasi {
    string namaPeran;
    bool isPemeranUtama;
};

// ============================================================
//                     NODE MULTI-LINKED LIST
// ============================================================
struct elemenRelasi {
    Relasi info;
    adrAktor aktor;
    adrRelasi next;
    adrRelasi prev;
};

struct elemenFilm {
    Film info;
    adrFilm next;
    adrFilm prev;
    adrRelasi firstRelasi;
};

struct elemenAktor {
    Aktor info;
    adrAktor next;
    adrAktor prev;
};

// ============================================================
//                    STRUKTUR LIST
// ============================================================
struct ListFilm {
    adrFilm first;
    adrFilm last;
};

struct ListAktor {
    adrAktor first;
    adrAktor last;
};

// ============================================================
//                    NODE BINARY SEARCH TREE
// ============================================================
struct nodeBST {
    adrFilm film;
    BSTFilm left;
    BSTFilm right;
};

// ============================================================
//                   INISIALISASI & ALOKASI
// ============================================================
void createListFilm(ListFilm &LF);
void createListAktor(ListAktor &LA);
void createBST(BSTFilm &root);

adrFilm alokasiFilm(Film data);
adrAktor alokasiAktor(Aktor data);
adrRelasi alokasiRelasi(Relasi data, adrAktor aktorPtr);
adrBST alokasiBST(adrFilm filmPtr);

// ============================================================
//                PEMBUATAN ELEMEN
// ============================================================
adrFilm createElemenFilm(string kode, string judul, string genre, int tahun, double rating);
adrAktor createElemenAktor(string id, string nama, string negara);
adrRelasi createElemenRelasi(adrAktor a, string peran, bool utama);

// ============================================================
//                 CEK KONDISI LIST
// ============================================================
bool isEmptyFilm(ListFilm LF);
bool isEmptyAktor(ListAktor LA);
bool isEmptyRelasi(adrFilm f);

// ============================================================
//                  HELPER & AUTO-CAPSLOCK
// ============================================================
string toUpperCase(string teks);
string inputStringCaps(string prompt);
int inputInt(string prompt);
float inputFloat(string prompt);

// ============================================================
//                 PENCARIAN (SEARCH)
// ============================================================
adrFilm searchFilm(ListFilm LF, string kode);
adrAktor searchAktor(ListAktor LA, string id);
adrFilm findFilmByKode(ListFilm LF, string kodeFilm);
adrFilm findFilmByJudul(ListFilm LF, string judul);
adrAktor findAktorByID(ListAktor LA, string idAktor);
adrAktor findAktorByNama(ListAktor LA, string namaAktor);
adrRelasi findRelasi(adrFilm P, string idAktor);

// ============================================================
//                 OPERASI CRUD MLL
// ============================================================
bool insertLastFilm(ListFilm &LF, Film data);
bool insertLastAktor(ListAktor &LA, Aktor data);
bool insertRelasi(ListFilm &LF, ListAktor LA, string kodeFilm, string idAktor, Relasi dataRelasi);

void addFilm(ListFilm &LF, BSTFilm &root, adrFilm f);
void addAktor(ListAktor &LA, adrAktor a);
void addRelasi(adrFilm f, adrRelasi r);

bool updateRatingFilm(ListFilm &LF, adrBST &rootBST, string kodeFilm, float ratingBaru);

bool deleteRelasi(adrFilm P, string idAktor);
bool deleteFilm(ListFilm &LF, adrBST &rootBST, string kodeFilm);
bool deleteAktor(ListFilm &LF, ListAktor &LA, string idAktor);

// ============================================================
//                 OPERASI BST (RATING)
// ============================================================
void insertBST(BSTFilm &root, adrFilm f);
void deleteBST(adrBST &root);
void rebuildBST(adrBST &root, ListFilm LF);

void printBSTAscending(adrBST root, int &nomor);
void printBSTDescending(adrBST root, int &nomor);

void filterFilmMinRating(adrBST root, float minRating, int &jumlahKetemu);

adrFilm getFilmRatingTerendah(adrBST root);
adrFilm getFilmRatingTertinggi(adrBST root);

// ============================================================
//                TAMPILAN & STATISTIK
// ============================================================
void displayListFilm(ListFilm LF);

void showAllFilmWithAktor(ListFilm LF);
void showAllAktorWithFilm(ListFilm LF, ListAktor LA);

void showDetailFilm(adrFilm P);
void showDetailAktor(ListFilm LF, adrAktor A);

void showStatistik(ListFilm LF, ListAktor LA, adrBST rootBST);

// ============================================================
//               DUMMY, DEMO & CLEANUP
// ============================================================
void loadDummyData(ListFilm &LF, ListAktor &LA, adrBST &rootBST);
void runAutoDemo(ListFilm &LF, ListAktor &LA, adrBST &rootBST);
void clearAllData(ListFilm &LF, ListAktor &LA, adrBST &rootBST);

// ============================================================
//               FUNGSIONALITAS SARAN (OPSIONAL)
// ============================================================
void rekomendasiFilmAktorFavorit(ListFilm LF, ListAktor LA, string idAtauNamaAktor);
void rataRataRatingPerGenreTahun(ListFilm LF);
void cariFilmBerdasarkanKataJudul(ListFilm LF, string kataKunci);
void cariFilmBerdasarkanGendre(ListFilm LF, string Kunci);
void rekomendasiFilmFavorit(ListFilm LF, string KodeAtauJudul);

#endif // MLL_H_INCLUDED