#include <iostream>
#include <string>
#include <cctype>
#include <limits>
#include "MLL.h"

using namespace std;

// ============================================================
//                   INISIALISASI & ALOKASI
// ============================================================

// Menginisialisasi list film menjadi kosong
void createListFilm(ListFilm &LF) {
    LF.first = nullptr;
    LF.last = nullptr;
}

// Menginisialisasi list aktor menjadi kosong
void createListAktor(ListAktor &LA) {
    LA.first = nullptr;
    LA.last = nullptr;
}

// Menginisialisasi root binary search tree film menjadi kosong
void createBST(BSTFilm &root) {
    root = nullptr;
}

// Mengalokasikan node elemenFilm baru dari data Film
adrFilm alokasiFilm(Film data) {
    adrFilm p = new elemenFilm;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstRelasi = nullptr;
    return p;
}

// Mengalokasikan node elemenAktor baru dari data Aktor
adrAktor alokasiAktor(Aktor data) {
    adrAktor p = new elemenAktor;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// Mengalokasikan node elemenRelasi baru yang menunjuk ke aktor terkait
adrRelasi alokasiRelasi(Relasi data, adrAktor aktorPtr) {
    adrRelasi p = new elemenRelasi;
    p->info = data;
    p->aktor = aktorPtr;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// Mengalokasikan node BST baru yang menunjuk ke node film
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

// Membuat dan mengalokasikan elemenFilm langsung dari atributnya
adrFilm createElemenFilm(string kode, string judul, string genre, int tahun, double rating) {
    Film data;
    data.kode = toUpperCase(kode);
    data.judul = judul;
    data.genre = genre;
    data.tahunRilis = tahun;
    data.rating = rating;
    return alokasiFilm(data);
}

// Membuat dan mengalokasikan elemenAktor langsung dari atributnya
adrAktor createElemenAktor(string id, string nama, string negara) {
    Aktor data;
    data.id = toUpperCase(id);
    data.nama = nama;
    data.negaraAsal = negara;
    return alokasiAktor(data);
}

// Membuat dan mengalokasikan elemenRelasi untuk menghubungkan aktor dan peran
adrRelasi createElemenRelasi(adrAktor a, string peran, bool utama) {
    Relasi data;
    data.namaPeran = peran;
    data.isPemeranUtama = utama;
    return alokasiRelasi(data, a);
}

// ============================================================
//                 CEK KONDISI LIST
// ============================================================

// Mengecek apakah list film kosong
bool isEmptyFilm(ListFilm LF) {
    return LF.first == nullptr;
}

// Mengecek apakah list aktor kosong
bool isEmptyAktor(ListAktor LA) {
    return LA.first == nullptr;
}

// Mengecek apakah film belum memiliki relasi pemeran
bool isEmptyRelasi(adrFilm f) {
    return f == nullptr || f->firstRelasi == nullptr;
}

// ============================================================
//                  HELPER & AUTO-CAPSLOCK
// ============================================================

// Mengubah seluruh karakter huruf pada string menjadi huruf kapital
string toUpperCase(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(toupper(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

// Membaca input string dari pengguna dan mengonversinya ke huruf kapital
string inputStringCaps(string prompt) {
    string hasil;
    cout << prompt;
    getline(cin >> ws, hasil);
    return toUpperCase(hasil);
}

// Membaca input bilangan bulat dengan validasi agar tidak gagal saat salah ketik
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

// Membaca input bilangan desimal/pecahan dengan validasi input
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

// Mencari node film berdasarkan kode film (case-insensitive)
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

// Mencari node aktor berdasarkan ID aktor (case-insensitive)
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

// Alias pencarian film berdasarkan kode film
adrFilm findFilmByKode(ListFilm LF, string kodeFilm) {
    return searchFilm(LF, kodeFilm);
}

// Mencari node film berdasarkan judul film (case-insensitive)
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

// Alias pencarian aktor berdasarkan ID aktor
adrAktor findAktorByID(ListAktor LA, string idAktor) {
    return searchAktor(LA, idAktor);
}

// Mencari node aktor berdasarkan nama aktor (case-insensitive)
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

// Mencari node relasi pada sebuah film berdasarkan ID aktor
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

// Menambahkan data film baru di akhir list jika kode dan judulnya belum terdaftar
bool insertLastFilm(ListFilm &LF, Film data) {
    data.kode = toUpperCase(data.kode);
    if (searchFilm(LF, data.kode) != nullptr || findFilmByJudul(LF, data.judul) != nullptr) {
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

// Menambahkan data aktor baru di akhir list jika ID dan namanya belum terdaftar
bool insertLastAktor(ListAktor &LA, Aktor data) {
    data.id = toUpperCase(data.id);
    if (searchAktor(LA, data.id) != nullptr || findAktorByNama(LA, data.nama) != nullptr) {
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

// Menghubungkan film dan aktor yang sudah ada menjadi sebuah relasi peran (anti-duplikat)
bool insertRelasi(ListFilm &LF, ListAktor LA, string kodeFilm, string idAktor, Relasi dataRelasi) {
    adrFilm f = searchFilm(LF, kodeFilm);
    adrAktor a = searchAktor(LA, idAktor);
    if (f == nullptr || a == nullptr) {
        return false;
    }
    if (findRelasi(f, idAktor) != nullptr) {
        return false;
    }
    adrRelasi r = alokasiRelasi(dataRelasi, a);
    addRelasi(f, r);
    return true;
}

// Menambahkan node film ke list film sekaligus memasukkannya ke BST rating (anti-duplikat)
void addFilm(ListFilm &LF, BSTFilm &root, adrFilm f) {
    if (f == nullptr) {
        return;
    }
    f->info.kode = toUpperCase(f->info.kode);
    if (searchFilm(LF, f->info.kode) != nullptr || findFilmByJudul(LF, f->info.judul) != nullptr) {
        delete f;
        return;
    }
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

// Menambahkan node aktor yang sudah dialokasikan ke akhir list aktor (anti-duplikat)
void addAktor(ListAktor &LA, adrAktor a) {
    if (a == nullptr) {
        return;
    }
    a->info.id = toUpperCase(a->info.id);
    if (searchAktor(LA, a->info.id) != nullptr || findAktorByNama(LA, a->info.nama) != nullptr) {
        delete a;
        return;
    }
    if (isEmptyAktor(LA)) {
        LA.first = a;
        LA.last = a;
    } else {
        a->prev = LA.last;
        LA.last->next = a;
        LA.last = a;
    }
}

// Menambahkan node relasi ke akhir list relasi milik sebuah film (anti-duplikat)
void addRelasi(adrFilm f, adrRelasi r) {
    if (f == nullptr || r == nullptr) {
        return;
    }
    if (r->aktor != nullptr && findRelasi(f, r->aktor->info.id) != nullptr) {
        delete r;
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

// Memperbarui nilai rating film lalu menyusun ulang struktur BST
bool updateRatingFilm(ListFilm &LF, adrBST &rootBST, string kodeFilm, float ratingBaru) {
    adrFilm f = searchFilm(LF, kodeFilm);
    if (f == nullptr) {
        return false;
    }
    f->info.rating = static_cast<double>(ratingBaru);
    rebuildBST(rootBST, LF);
    return true;
}

// Menghapus satu relasi aktor tertentu dari sebuah film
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

// Menghapus node film beserta seluruh relasinya dan membangun ulang BST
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

// Menghapus node aktor dari list aktor serta melepas relasinya di semua film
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

// Menyisipkan referensi film ke BST berdasarkan nilai rating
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

// Menghapus seluruh node pada BST dan mengosongkan root
void deleteBST(adrBST &root) {
    if (root == nullptr) {
        return;
    }
    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
    root = nullptr;
}

// Membangun ulang BST dari awal berdasarkan data yang ada di list film
void rebuildBST(adrBST &root, ListFilm LF) {
    deleteBST(root);
    adrFilm f = LF.first;
    while (f != nullptr) {
        insertBST(root, f);
        f = f->next;
    }
}

// Menampilkan daftar film secara ascending (rating terendah ke tertinggi)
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

// Menampilkan daftar film secara descending (rating tertinggi ke terendah)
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

// Menyaring dan menampilkan film dengan rating >= batas minimum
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

// Mengambil pointer film dengan rating terendah pada BST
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

// Mengambil pointer film dengan rating tertinggi pada BST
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

// Menampilkan seluruh data film beserta daftar aktor yang berperan di dalamnya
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

// Menampilkan seluruh film beserta aktornya (pembungkus displayListFilm)
void showAllFilmWithAktor(ListFilm LF) {
    displayListFilm(LF);
}

// Menampilkan seluruh aktor beserta daftar film dan peran yang dimainkan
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

// Menampilkan detail lengkap satu film beserta daftar pemerannya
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

// Menampilkan detail lengkap satu aktor beserta film yang dibintanginya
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

// Menampilkan ringkasan statistik jumlah film, aktor, relasi, dan rating ekstrem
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

// Memuat data contoh awal untuk film, aktor, dan relasinya
void loadDummyData(ListFilm &LF, ListAktor &LA, adrBST &rootBST) {
    clearAllData(LF, LA, rootBST);

    // ======================= FILM =======================
    addFilm(LF, rootBST, createElemenFilm("FLM01", "Laskar Pelangi", "Drama", 2008, 8.9));
    addFilm(LF, rootBST, createElemenFilm("FLM02", "Pengabdi Setan", "Horor", 2017, 7.8));
    addFilm(LF, rootBST, createElemenFilm("FLM03", "Dilan 1990", "Romansa", 2018, 7.4));
    addFilm(LF, rootBST, createElemenFilm("FLM04", "Gundala", "Aksi", 2019, 7.2));
    addFilm(LF, rootBST, createElemenFilm("FLM05", "Ada Apa dengan Cinta", "Romansa", 2002, 8.1));
    addFilm(LF, rootBST, createElemenFilm("FLM06", "The Raid", "Aksi", 2011, 8.6));
    addFilm(LF, rootBST, createElemenFilm("FLM07", "Habibie dan Ainun", "Drama", 2012, 8.3));
    addFilm(LF, rootBST, createElemenFilm("FLM08", "Milea Suara dari Dilan", "Romansa", 2020, 6.5));
    addFilm(LF, rootBST, createElemenFilm("FLM09", "Pengabdi Setan 2 Communion", "Horor", 2022, 7.1));
    addFilm(LF, rootBST, createElemenFilm("FLM10", "KKN di Desa Penari", "Horor", 2022, 6.3));
    addFilm(LF, rootBST, createElemenFilm("FLM11", "Imperfect", "Komedi", 2019, 7.9));
    addFilm(LF, rootBST, createElemenFilm("FLM12", "Dua Garis Biru", "Drama", 2019, 8.0));

    // ======================= AKTOR =======================
    addAktor(LA, createElemenAktor("AKT01", "Iqbaal Ramadhan", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT02", "Tara Basro", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT03", "Vanesha Prescilla", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT04", "Abimana Aryasatya", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT05", "Dian Sastrowardoyo", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT06", "Nicholas Saputra", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT07", "Iko Uwais", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT08", "Reza Rahadian", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT09", "Bunga Citra Lestari", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT10", "Tissa Biani", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT11", "Jessica Mila", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT12", "Angga Yunanda", "Indonesia"));
    addAktor(LA, createElemenAktor("AKT13", "Zara Adhisty", "Indonesia"));

    // ======================= RELASI (PERAN) =======================
    Relasi r1  = {"Ikal", true};
    Relasi r2  = {"Rini", true};
    Relasi r3  = {"Dilan", true};
    Relasi r4  = {"Milea", true};
    Relasi r5  = {"Sancaka", true};
    Relasi r6  = {"Wulan", false};
    Relasi r7  = {"Cinta", true};
    Relasi r8  = {"Rangga", true};
    Relasi r9  = {"Rama", true};
    Relasi r10 = {"Habibie", true};
    Relasi r11 = {"Ainun", true};
    Relasi r12 = {"Dilan", true};
    Relasi r13 = {"Milea", false};
    Relasi r14 = {"Rini", true};
    Relasi r15 = {"Nur", true};
    Relasi r16 = {"Rara", true};
    Relasi r17 = {"Dika", true};
    Relasi r18 = {"Bima", true};
    Relasi r19 = {"Dara", true};

    insertRelasi(LF, LA, "FLM01", "AKT01", r1);
    insertRelasi(LF, LA, "FLM02", "AKT02", r2);
    insertRelasi(LF, LA, "FLM03", "AKT01", r3);
    insertRelasi(LF, LA, "FLM03", "AKT03", r4);
    insertRelasi(LF, LA, "FLM04", "AKT04", r5);
    insertRelasi(LF, LA, "FLM04", "AKT02", r6);
    insertRelasi(LF, LA, "FLM05", "AKT05", r7);
    insertRelasi(LF, LA, "FLM05", "AKT06", r8);
    insertRelasi(LF, LA, "FLM06", "AKT07", r9);
    insertRelasi(LF, LA, "FLM07", "AKT08", r10);
    insertRelasi(LF, LA, "FLM07", "AKT09", r11);
    insertRelasi(LF, LA, "FLM08", "AKT01", r12);
    insertRelasi(LF, LA, "FLM08", "AKT03", r13);
    insertRelasi(LF, LA, "FLM09", "AKT02", r14);
    insertRelasi(LF, LA, "FLM10", "AKT10", r15);
    insertRelasi(LF, LA, "FLM11", "AKT11", r16);
    insertRelasi(LF, LA, "FLM11", "AKT08", r17);
    insertRelasi(LF, LA, "FLM12", "AKT12", r18);
    insertRelasi(LF, LA, "FLM12", "AKT13", r19);
}

// Menjalankan demonstrasi otomatis pemuatan data, tampilan daftar, dan statistik
void runAutoDemo(ListFilm &LF, ListAktor &LA, adrBST &rootBST) {
    loadDummyData(LF, LA, rootBST);
    cout << "=== AUTO DEMO: DAFTAR FILM & AKTOR ===" << endl;
    showAllFilmWithAktor(LF);
    cout << endl;
    showStatistik(LF, LA, rootBST);
}

// Membersihkan seluruh memori BST, relasi, list film, dan list aktor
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

// ============================================================
//               FUNGSIONALITAS SARAN (OPSIONAL)
// ============================================================

// Menampilkan rekomendasi film yang dibintangi aktor favorit (cari via ID atau nama)
void rekomendasiFilmAktorFavorit(ListFilm LF, ListAktor LA, string idAtauNamaAktor) {
    adrAktor aktorTarget = findAktorByID(LA, idAtauNamaAktor);
    if (aktorTarget == nullptr) {
        aktorTarget = findAktorByNama(LA, idAtauNamaAktor);
    }

    if (aktorTarget == nullptr) {
        cout << "Aktor dengan ID/Nama '" << idAtauNamaAktor << "' tidak ditemukan." << endl;
        return;
    }

    cout << "=== REKOMENDASI FILM UNTUK AKTOR: " << aktorTarget->info.nama
         << " (" << aktorTarget->info.id << ") ===" << endl;

    int no = 1;
    adrFilm f = LF.first;
    while (f != nullptr) {
        adrRelasi r = findRelasi(f, aktorTarget->info.id);
        if (r != nullptr) {
            cout << no << ". " << f->info.judul << " (" << f->info.kode << ")"
                 << " | Tahun: " << f->info.tahunRilis
                 << " | Genre: " << f->info.genre
                 << " | Rating: " << f->info.rating
                 << " | Peran: " << r->info.namaPeran
                 << (r->info.isPemeranUtama ? " [Utama]" : " [Pendukung]") << endl;
            no++;
        }
        f = f->next;
    }

    if (no == 1) {
        cout << "(Belum ada film yang dibintangi aktor ini)" << endl;
    }
}

// Function Rekomendasi film favorit
void rekomendasiFilmFavorit(ListFilm LF, string KodeAtauJudul) {
    adrFilm FilmTarget = findFilmByKode(LF, KodeAtauJudul);
    if (FilmTarget == nullptr) {
        FilmTarget = findFilmByJudul(LF, KodeAtauJudul);
    }
    if (FilmTarget == nullptr) {
        cout << "Film dengan Kode/Judul '" << KodeAtauJudul << "' tidak ditemukan." << endl;
        return;
    }

    cout << "=== REKOMENDASI FILM TERFAVORIT: " << FilmTarget->info.judul
         << " (" << FilmTarget->info.kode << ") ===" << endl;

    int no = 1;
    adrFilm f = LF.first;
    while (f != nullptr) {
        if (f != FilmTarget) {
            // Cek apakah ada aktor film target yang juga main di film f
            adrRelasi aktorSama = nullptr;
            adrRelasi r = FilmTarget->firstRelasi;
            while (r != nullptr && aktorSama == nullptr) {
                aktorSama = findRelasi(f, r->aktor->info.id);
                r = r->next;
            }
            // Cek apakah genre-nya sama
            bool genreSama = (toUpperCase(f->info.genre) == toUpperCase(FilmTarget->info.genre));

            if (aktorSama != nullptr || genreSama) {
                cout << no << ". " << f->info.judul << " (" << f->info.kode << ")"
                     << " | Tahun: " << f->info.tahunRilis
                     << " | Genre: " << f->info.genre
                     << " | Rating: " << f->info.rating << endl;

                cout << "   Alasan: ";
                if (aktorSama != nullptr) {
                    cout << "dibintangi " << aktorSama->aktor->info.nama;
                    if (genreSama) cout << ", ";
                }
                if (genreSama) {
                    cout << "genre sama (" << f->info.genre << ")";
                }
                cout << endl;
                no++;
            }
        }
        f = f->next;
    }
    if (no == 1) {
        cout << "(Belum ada rekomendasi film yang cocok)" << endl;
    }
}

// Menghitung dan menampilkan rata-rata rating untuk setiap kombinasi genre dan tahun rilis
void rataRataRatingPerGenreTahun(ListFilm LF) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film)" << endl;
        return;
    }

    cout << "=== RATA-RATA RATING PER GENRE PER TAHUN ===" << endl;

    const int MAX_ITEM = 200;
    string listGenre[MAX_ITEM];
    int listTahun[MAX_ITEM];
    int jumlahGrup = 0;

    adrFilm f = LF.first;
    while (f != nullptr) {
        string gUpper = toUpperCase(f->info.genre);
        int thn = f->info.tahunRilis;

        bool sudahAda = false;
        for (int i = 0; i < jumlahGrup; i++) {
            if (listGenre[i] == gUpper && listTahun[i] == thn) {
                sudahAda = true;
                break;
            }
        }

        if (!sudahAda && jumlahGrup < MAX_ITEM) {
            listGenre[jumlahGrup] = gUpper;
            listTahun[jumlahGrup] = thn;
            jumlahGrup++;
        }
        f = f->next;
    }

    for (int i = 0; i < jumlahGrup; i++) {
        double totalRating = 0.0;
        int jumlahFilm = 0;

        adrFilm curr = LF.first;
        while (curr != nullptr) {
            if (toUpperCase(curr->info.genre) == listGenre[i] && curr->info.tahunRilis == listTahun[i]) {
                totalRating += curr->info.rating;
                jumlahFilm++;
            }
            curr = curr->next;
        }

        double rataRata = (jumlahFilm > 0) ? (totalRating / jumlahFilm) : 0.0;
        cout << (i + 1) << ". Genre: " << listGenre[i]
             << " | Tahun: " << listTahun[i]
             << " | Jumlah Film: " << jumlahFilm
             << " | Rata-rata Rating: " << rataRata << endl;
    }
}

// Mencari dan menampilkan film yang judulnya mengandung kata kunci tertentu
void cariFilmBerdasarkanKataJudul(ListFilm LF, string kataKunci) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film)" << endl;
        return;
    }

    string keyUpper = toUpperCase(kataKunci);
    cout << "=== HASIL PENCARIAN JUDUL MENGANDUNG: \"" << kataKunci << "\" ===" << endl;

    int no = 1;
    adrFilm f = LF.first;
    while (f != nullptr) {
        string judulUpper = toUpperCase(f->info.judul);
        if (judulUpper.find(keyUpper) != string::npos) {
            cout << no << ". " << f->info.judul << " (" << f->info.kode << ")"
                 << " | Tahun: " << f->info.tahunRilis
                 << " | Genre: " << f->info.genre
                 << " | Rating: " << f->info.rating << endl;
            no++;
        }
        f = f->next;
    }

    if (no == 1) {
        cout << "(Tidak ada film yang cocok dengan kata kunci tersebut)" << endl;
    }
}

// Mencari dan menampilkan film yang genrenya mengandung kata kunci tertentu
void cariFilmBerdasarkanGendre(ListFilm LF, string Kunci) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film)" << endl;
        return;
    }

    string keyUpper = toUpperCase(Kunci);
    cout << "=== HASIL PENCARIAN GENRE MENGANDUNG: \"" << Kunci << "\" ===" << endl;

    int no = 1;
    adrFilm f = LF.first;
    while (f != nullptr) {
        string genreUpper = toUpperCase(f->info.genre);
        if (genreUpper.find(keyUpper) != string::npos) {
            cout << no << ". " << f->info.judul << " (" << f->info.kode << ")"
                 << " | Genre: " << f->info.genre
                 << " | Tahun: " << f->info.tahunRilis
                 << " | Rating: " << f->info.rating << endl;
            no++;
        }
        f = f->next;
    }

    if (no == 1) {
        cout << "(Tidak ada film dengan genre tersebut)" << endl;
    }
}