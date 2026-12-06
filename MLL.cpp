#include <iostream>
#include <string>
#include <cctype>
#include <limits>
#include "MLL.h"

using namespace std;

// ============================================================
//                   INISIALISASI & ALOKASI
// ============================================================
void createListFilm(ListFilm &LF) {
    LF.first = nullptr;
    LF.last = nullptr;
}

void createListAktor(ListAktor &LA) {
    LA.first = nullptr;
    LA.last = nullptr;
}

void createBST(BSTFilm &root) {
    root = nullptr;
}

adrFilm alokasiFilm(Film data) {
    adrFilm p = new elemenFilm;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstRelasi = nullptr;
    return p;
}

adrAktor alokasiAktor(Aktor data) {
    adrAktor p = new elemenAktor;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

adrRelasi alokasiRelasi(Relasi data, adrAktor aktorPtr) {
    adrRelasi p = new elemenRelasi;
    p->info = data;
    p->aktor = aktorPtr;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

adrBST alokasiBST(adrFilm filmPtr) {
    adrBST node = new nodeBST;
    node->film = filmPtr;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// ============================================================
//                PEMBUATAN ELEMEN
// ============================================================
adrFilm createElemenFilm(string kode, string judul, string genre, int tahun, double rating) {
    Film data;
    data.kode = toUpperCase(kode);
    data.judul = judul;
    data.genre = genre;
    data.tahunRilis = tahun;
    data.rating = rating;
    return alokasiFilm(data);
}

adrAktor createElemenAktor(string id, string nama, string negara) {
    Aktor data;
    data.id = toUpperCase(id);
    data.nama = nama;
    data.negaraAsal = negara;
    return alokasiAktor(data);
}

adrRelasi createElemenRelasi(adrAktor a, string peran, bool utama) {
    Relasi data;
    data.namaPeran = peran;
    data.isPemeranUtama = utama;
    return alokasiRelasi(data, a);
}

// ============================================================
//                 CEK KONDISI LIST
// ============================================================
bool isEmptyFilm(ListFilm LF) {
    return LF.first == nullptr;
}

bool isEmptyAktor(ListAktor LA) {
    return LA.first == nullptr;
}

bool isEmptyRelasi(adrFilm f) {
    return f == nullptr || f->firstRelasi == nullptr;
}

// ============================================================
//                  HELPER & AUTO-CAPSLOCK
// ============================================================
string toUpperCase(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(toupper(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

string inputStringCaps(string prompt) {
    string hasil;
    cout << prompt;
    getline(cin >> ws, hasil);
    return toUpperCase(hasil);
}

int inputInt(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "Input harus berupa bilangan bulat. Coba lagi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

float inputFloat(string prompt) {
    float nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "Input harus berupa angka. Coba lagi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ============================================================
//                 PENCARIAN (SEARCH)
// ============================================================
adrFilm searchFilm(ListFilm LF, string kode) {
    string target = toUpperCase(kode);
    adrFilm p = LF.first;
    while (p != nullptr) {
        if (toUpperCase(p->info.kode) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrAktor searchAktor(ListAktor LA, string id) {
    string target = toUpperCase(id);
    adrAktor q = LA.first;
    while (q != nullptr) {
        if (toUpperCase(q->info.id) == target) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

adrFilm findFilmByKode(ListFilm LF, string kodeFilm) {
    return searchFilm(LF, kodeFilm);
}

adrFilm findFilmByJudul(ListFilm LF, string judul) {
    string target = toUpperCase(judul);
    adrFilm p = LF.first;
    while (p != nullptr) {
        if (toUpperCase(p->info.judul) == target) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrAktor findAktorByID(ListAktor LA, string idAktor) {
    return searchAktor(LA, idAktor);
}

adrAktor findAktorByNama(ListAktor LA, string namaAktor) {
    string target = toUpperCase(namaAktor);
    adrAktor q = LA.first;
    while (q != nullptr) {
        if (toUpperCase(q->info.nama) == target) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

adrRelasi findRelasi(adrFilm P, string idAktor) {
    if (P == nullptr) {
        return nullptr;
    }
    string target = toUpperCase(idAktor);
    adrRelasi r = P->firstRelasi;
    while (r != nullptr) {
        if (r->aktor != nullptr && toUpperCase(r->aktor->info.id) == target) {
            return r;
        }
        r = r->next;
    }
    return nullptr;
}

// ============================================================
//                 OPERASI CRUD MLL
// ============================================================
bool insertLastFilm(ListFilm &LF, Film data) {
    data.kode = toUpperCase(data.kode);
    if (searchFilm(LF, data.kode) != nullptr) {
        return false;
    }
    adrFilm p = alokasiFilm(data);
    if (isEmptyFilm(LF)) {
        LF.first = p;
        LF.last = p;
    } else {
        p->prev = LF.last;
        LF.last->next = p;
        LF.last = p;
    }
    return true;
}

bool insertLastAktor(ListAktor &LA, Aktor data) {
    data.id = toUpperCase(data.id);
    if (searchAktor(LA, data.id) != nullptr) {
        return false;
    }
    adrAktor a = alokasiAktor(data);
    if (isEmptyAktor(LA)) {
        LA.first = a;
        LA.last = a;
    } else {
        a->prev = LA.last;
        LA.last->next = a;
        LA.last = a;
    }
    return true;
}

bool insertRelasi(ListFilm &LF, ListAktor LA, string kodeFilm, string idAktor, Relasi dataRelasi) {
    adrFilm f = searchFilm(LF, kodeFilm);
    adrAktor a = searchAktor(LA, idAktor);
    if (f == nullptr || a == nullptr) {
        return false;
    }
    adrRelasi r = alokasiRelasi(dataRelasi, a);
    addRelasi(f, r);
    return true;
}

void addFilm(ListFilm &LF, BSTFilm &root, adrFilm f) {
    if (f == nullptr) {
        return;
    }
    f->info.kode = toUpperCase(f->info.kode);
    if (isEmptyFilm(LF)) {
        LF.first = f;
        LF.last = f;
    } else {
        f->prev = LF.last;
        LF.last->next = f;
        LF.last = f;
    }
    insertBST(root, f);
}

void addAktor(ListAktor &LA, adrAktor a) {
    if (a == nullptr) {
        return;
    }
    a->info.id = toUpperCase(a->info.id);
    if (isEmptyAktor(LA)) {
        LA.first = a;
        LA.last = a;
    } else {
        a->prev = LA.last;
        LA.last->next = a;
        LA.last = a;
    }
}

void addRelasi(adrFilm f, adrRelasi r) {
    if (f == nullptr || r == nullptr) {
        return;
    }
    if (isEmptyRelasi(f)) {
        f->firstRelasi = r;
    } else {
        adrRelasi q = f->firstRelasi;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = r;
        r->prev = q;
    }
}

bool updateRatingFilm(ListFilm &LF, adrBST &rootBST, string kodeFilm, float ratingBaru) {
    adrFilm f = searchFilm(LF, kodeFilm);
    if (f == nullptr) {
        return false;
    }
    f->info.rating = static_cast<double>(ratingBaru);
    rebuildBST(rootBST, LF);
    return true;
}

bool deleteRelasi(adrFilm P, string idAktor) {
    if (P == nullptr || P->firstRelasi == nullptr) {
        return false;
    }
    adrRelasi r = findRelasi(P, idAktor);
    if (r == nullptr) {
        return false;
    }
    if (r->prev != nullptr) {
        r->prev->next = r->next;
    } else {
        P->firstRelasi = r->next;
    }
    if (r->next != nullptr) {
        r->next->prev = r->prev;
    }
    delete r;
    return true;
}

bool deleteFilm(ListFilm &LF, adrBST &rootBST, string kodeFilm) {
    adrFilm target = searchFilm(LF, kodeFilm);
    if (target == nullptr) {
        return false;
    }

    adrRelasi rel = target->firstRelasi;
    while (rel != nullptr) {
        adrRelasi nextRel = rel->next;
        delete rel;
        rel = nextRel;
    }
    target->firstRelasi = nullptr;

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        LF.first = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        LF.last = target->prev;
    }

    delete target;
    rebuildBST(rootBST, LF);
    return true;
}

bool deleteAktor(ListFilm &LF, ListAktor &LA, string idAktor) {
    adrAktor target = searchAktor(LA, idAktor);
    if (target == nullptr) {
        return false;
    }

    adrFilm f = LF.first;
    while (f != nullptr) {
        adrRelasi rel = f->firstRelasi;
        while (rel != nullptr) {
            adrRelasi nextRel = rel->next;
            if (rel->aktor == target) {
                if (rel->prev != nullptr) {
                    rel->prev->next = rel->next;
                } else {
                    f->firstRelasi = rel->next;
                }
                if (rel->next != nullptr) {
                    rel->next->prev = rel->prev;
                }
                delete rel;
            }
            rel = nextRel;
        }
        f = f->next;
    }

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        LA.first = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        LA.last = target->prev;
    }

    delete target;
    return true;
}

// ============================================================
//                 OPERASI BST (RATING)
// ============================================================
void insertBST(BSTFilm &root, adrFilm f) {
    if (f == nullptr) {
        return;
    }
    if (root == nullptr) {
        root = alokasiBST(f);
    } else if (f->info.rating < root->film->info.rating) {
        insertBST(root->left, f);
    } else {
        insertBST(root->right, f);
    }
}

void deleteBST(adrBST &root) {
    if (root == nullptr) {
        return;
    }
    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
    root = nullptr;
}

void rebuildBST(adrBST &root, ListFilm LF) {
    deleteBST(root);
    adrFilm f = LF.first;
    while (f != nullptr) {
        insertBST(root, f);
        f = f->next;
    }
}

void printBSTAscending(adrBST root, int &nomor) {
    if (root == nullptr) {
        return;
    }
    printBSTAscending(root->left, nomor);
    if (root->film != nullptr) {
        cout << nomor << ". " << root->film->info.judul
             << " (" << root->film->info.kode << ") | Rating: "
             << root->film->info.rating << endl;
        nomor++;
    }
    printBSTAscending(root->right, nomor);
}

void printBSTDescending(adrBST root, int &nomor) {
    if (root == nullptr) {
        return;
    }
    printBSTDescending(root->right, nomor);
    if (root->film != nullptr) {
        cout << nomor << ". " << root->film->info.judul
             << " (" << root->film->info.kode << ") | Rating: "
             << root->film->info.rating << endl;
        nomor++;
    }
    printBSTDescending(root->left, nomor);
}

void filterFilmMinRating(adrBST root, float minRating, int &jumlahKetemu) {
    if (root == nullptr) {
        return;
    }
    filterFilmMinRating(root->left, minRating, jumlahKetemu);
    if (root->film != nullptr && root->film->info.rating >= static_cast<double>(minRating)) {
        jumlahKetemu++;
        cout << jumlahKetemu << ". " << root->film->info.judul
             << " (" << root->film->info.kode << ") | Rating: "
             << root->film->info.rating << endl;
    }
    filterFilmMinRating(root->right, minRating, jumlahKetemu);
}

adrFilm getFilmRatingTerendah(adrBST root) {
    if (root == nullptr) {
        return nullptr;
    }
    adrBST curr = root;
    while (curr->left != nullptr) {
        curr = curr->left;
    }
    return curr->film;
}

adrFilm getFilmRatingTertinggi(adrBST root) {
    if (root == nullptr) {
        return nullptr;
    }
    adrBST curr = root;
    while (curr->right != nullptr) {
        curr = curr->right;
    }
    return curr->film;
}

// ============================================================
//                TAMPILAN & STATISTIK
// ============================================================
void displayListFilm(ListFilm LF) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film)" << endl;
        return;
    }

    int no = 1;
    adrFilm f = LF.first;
    while (f != nullptr) {
        cout << no << ". " << f->info.judul << " (" << f->info.kode << ") | Tahun: "
             << f->info.tahunRilis << " | Genre: " << f->info.genre
             << " | Rating: " << f->info.rating << endl;

        adrRelasi r = f->firstRelasi;
        if (r == nullptr) {
            cout << "   (Belum ada data pemeran)" << endl;
        } else {
            while (r != nullptr) {
                cout << "   - " << r->aktor->info.nama << " sebagai " << r->info.namaPeran;
                if (r->info.isPemeranUtama) {
                    cout << " [Pemeran Utama]" << endl;
                } else {
                    cout << " [Pendukung]" << endl;
                }
                r = r->next;
            }
        }
        no++;
        f = f->next;
    }
}

void showAllFilmWithAktor(ListFilm LF) {
    displayListFilm(LF);
}

void showAllAktorWithFilm(ListFilm LF, ListAktor LA) {
    if (isEmptyAktor(LA)) {
        cout << "(Belum ada data aktor)" << endl;
        return;
    }

    int no = 1;
    adrAktor a = LA.first;
    while (a != nullptr) {
        cout << no << ". " << a->info.nama << " (" << a->info.id << ") | Asal: "
             << a->info.negaraAsal << endl;

        bool adaFilm = false;
        adrFilm f = LF.first;
        while (f != nullptr) {
            adrRelasi r = findRelasi(f, a->info.id);
            if (r != nullptr) {
                adaFilm = true;
                cout << "   - " << f->info.judul << " sebagai " << r->info.namaPeran;
                if (r->info.isPemeranUtama) {
                    cout << " [Pemeran Utama]" << endl;
                } else {
                    cout << " [Pendukung]" << endl;
                }
            }
            f = f->next;
        }
        if (!adaFilm) {
            cout << "   (Belum terhubung ke film manapun)" << endl;
        }
        no++;
        a = a->next;
    }
}

void showDetailFilm(adrFilm P) {
    if (P == nullptr) {
        cout << "Data film tidak ditemukan." << endl;
        return;
    }
    cout << "Kode   : " << P->info.kode << endl;
    cout << "Judul  : " << P->info.judul << endl;
    cout << "Tahun  : " << P->info.tahunRilis << endl;
    cout << "Genre  : " << P->info.genre << endl;
    cout << "Rating : " << P->info.rating << endl;
    cout << "Pemeran:" << endl;
    if (P->firstRelasi == nullptr) {
        cout << "  (Belum ada pemeran)" << endl;
    } else {
        adrRelasi r = P->firstRelasi;
        while (r != nullptr) {
            cout << "  - " << r->aktor->info.nama << " (" << r->aktor->info.id << ") : "
                 << r->info.namaPeran << (r->info.isPemeranUtama ? " [Utama]" : " [Pendukung]") << endl;
            r = r->next;
        }
    }
}

void showDetailAktor(ListFilm LF, adrAktor A) {
    if (A == nullptr) {
        cout << "Data aktor tidak ditemukan." << endl;
        return;
    }
    cout << "ID         : " << A->info.id << endl;
    cout << "Nama       : " << A->info.nama << endl;
    cout << "Negara Asal: " << A->info.negaraAsal << endl;
    cout << "Film yang dibintangi:" << endl;
    bool ada = false;
    adrFilm f = LF.first;
    while (f != nullptr) {
        adrRelasi r = findRelasi(f, A->info.id);
        if (r != nullptr) {
            ada = true;
            cout << "  - " << f->info.judul << " (" << f->info.kode << ") sebagai "
                 << r->info.namaPeran << endl;
        }
        f = f->next;
    }
    if (!ada) {
        cout << "  (Belum ada film)" << endl;
    }
}

void showStatistik(ListFilm LF, ListAktor LA, adrBST rootBST) {
    int jumlahFilm = 0;
    int jumlahRelasi = 0;
    adrFilm f = LF.first;
    while (f != nullptr) {
        jumlahFilm++;
        adrRelasi r = f->firstRelasi;
        while (r != nullptr) {
            jumlahRelasi++;
            r = r->next;
        }
        f = f->next;
    }

    int jumlahAktor = 0;
    adrAktor a = LA.first;
    while (a != nullptr) {
        jumlahAktor++;
        a = a->next;
    }

    cout << "=== STATISTIK DATA ===" << endl;
    cout << "Total Film   : " << jumlahFilm << endl;
    cout << "Total Aktor  : " << jumlahAktor << endl;
    cout << "Total Relasi : " << jumlahRelasi << endl;

    adrFilm terendah = getFilmRatingTerendah(rootBST);
    adrFilm tertinggi = getFilmRatingTertinggi(rootBST);
    if (terendah != nullptr && tertinggi != nullptr) {
        cout << "Rating Terendah  : " << terendah->info.judul << " (" << terendah->info.rating << ")" << endl;
        cout << "Rating Tertinggi : " << tertinggi->info.judul << " (" << tertinggi->info.rating << ")" << endl;
    }
}

// ============================================================
//               DUMMY, DEMO & CLEANUP
// ============================================================
void loadDummyData(ListFilm &LF, ListAktor &LA, adrBST &rootBST) {
    clearAllData(LF, LA, rootBST);

    addFilm(LF, rootBST, createElemenFilm("FLM01", "Laskar Pelangi", "Drama", 2008, 8.9));
    addFilm(LF, rootBST, createElemenFilm("FLM02", "Pengabdi Setan", "Horor", 2017, 7.8));
    addFilm(LF, rootBST, createElemenFilm("FLM03", "Dilan 1990", "Romansa", 2018, 7.4));

    addAktor(LA, createElemenAktor("AKT01", "Iqbaal Ramadhan", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT02", "Tara Basro", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT03", "Vanesha Prescilla", "Indonesia"));

    Relasi r1 = {"Ikal", true};
    Relasi r2 = {"Rini", true};
    Relasi r3 = {"Dilan", true};
    Relasi r4 = {"Milea", true};

    insertRelasi(LF, LA, "FLM01", "AKT01", r1);
    insertRelasi(LF, LA, "FLM02", "AKT02", r2);
    insertRelasi(LF, LA, "FLM03", "AKT01", r3);
    insertRelasi(LF, LA, "FLM03", "AKT03", r4);
}

void runAutoDemo(ListFilm &LF, ListAktor &LA, adrBST &rootBST) {
    loadDummyData(LF, LA, rootBST);
    cout << "=== AUTO DEMO: DAFTAR FILM & AKTOR ===" << endl;
    showAllFilmWithAktor(LF);
    cout << endl;
    showStatistik(LF, LA, rootBST);
}

void clearAllData(ListFilm &LF, ListAktor &LA, adrBST &rootBST) {
    deleteBST(rootBST);

    adrFilm f = LF.first;
    while (f != nullptr) {
        adrRelasi r = f->firstRelasi;
        while (r != nullptr) {
            adrRelasi nextR = r->next;
            delete r;
            r = nextR;
        }
        adrFilm nextF = f->next;
        delete f;
        f = nextF;
    }
    LF.first = nullptr;
    LF.last = nullptr;

    adrAktor a = LA.first;
    while (a != nullptr) {
        adrAktor nextA = a->next;
        delete a;
        a = nextA;
    }
    LA.first = nullptr;
    LA.last = nullptr;
}