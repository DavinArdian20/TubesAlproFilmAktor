#include <iostream>
#include <string>
#include "MLL.h"

using namespace std;

void menuTambahFilm(ListFilm &LF, BSTFilm &root) {
    string kode, judul, genre;
    int tahun;
    double rating;

    cout << "[INPUT DATA FILM]" << endl;
    cout << "Masukkan kode film: ";
    cin >> kode;

    if (searchFilm(LF, kode) != nullptr) {
        cout << "Gagal: kode film " << kode << " sudah ada." << endl;
        return;
    }

    cout << "Masukkan judul film: ";
    getline(cin >> ws, judul);

    if (findFilmByJudul(LF, judul) != nullptr) {
        cout << "Gagal: film dengan judul \"" << judul << "\" sudah terdaftar." << endl;
        return;
    }

    cout << "Masukkan tahun rilis: ";
    cin >> tahun;
    cout << "Masukkan genre: ";
    getline(cin >> ws, genre);
    cout << "Masukkan rating (0-100): ";
    cin >> rating;

    adrFilm f = createElemenFilm(kode, judul, genre, tahun, rating);
    addFilm(LF, root, f);
    cout << "Film " << judul << " (" << kode << ") berhasil ditambahkan." << endl;
}

void menuTambahAktor(ListAktor &LA) {
    string id, nama, negara;

    cout << "[INPUT DATA AKTOR]" << endl;
    cout << "Masukkan ID aktor: ";
    cin >> id;

    if (searchAktor(LA, id) != nullptr) {
        cout << "Gagal: ID aktor " << id << " sudah ada." << endl;
        return;
    }

    cout << "Masukkan nama aktor: ";
    getline(cin >> ws, nama);

    if (findAktorByNama(LA, nama) != nullptr) {
        cout << "Gagal: aktor dengan nama \"" << nama << "\" sudah terdaftar." << endl;
        return;
    }

    cout << "Masukkan negara asal: ";
    getline(cin >> ws, negara);

    adrAktor a = createElemenAktor(id, nama, negara);
    addAktor(LA, a);
    cout << "Aktor " << nama << " (" << id << ") berhasil ditambahkan." << endl;
}

void menuTambahRelasi(ListFilm &LF, ListAktor &LA) {
    string kode, id, peran;
    int utama;

    cout << "[INPUT RELASI PERAN]" << endl;
    cout << "Masukkan kode film: ";
    cin >> kode;
    adrFilm f = searchFilm(LF, kode);
    if (f == nullptr) {
        cout << "Gagal: film tidak ditemukan." << endl;
        return;
    }

    cout << "Masukkan ID aktor: ";
    cin >> id;
    adrAktor a = searchAktor(LA, id);
    if (a == nullptr) {
        cout << "Gagal: aktor tidak ditemukan." << endl;
        return;
    }

    if (findRelasi(f, id) != nullptr) {
        cout << "Gagal: aktor " << a->info.nama << " sudah terdaftar di film " << f->info.judul << "." << endl;
        return;
    }

    cout << "Masukkan nama peran: ";
    getline(cin >> ws, peran);
    cout << "Apakah pemeran utama (1=Ya, 0=Tidak): ";
    cin >> utama;

    adrRelasi r = createElemenRelasi(a, peran, utama == 1);
    addRelasi(f, r);
    cout << a->info.nama << " ditambahkan ke film " << f->info.judul << " sebagai " << peran << "." << endl;
}

void menuHapusFilm(ListFilm &LF, BSTFilm &root) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film untuk dihapus)" << endl;
        return;
    }
    string kode;
    cout << "[HAPUS DATA FILM]" << endl;
    cout << "Masukkan kode film yang ingin dihapus: ";
    cin >> kode;

    adrFilm f = searchFilm(LF, kode);
    if (f == nullptr) {
        cout << "Gagal: film dengan kode " << kode << " tidak ditemukan." << endl;
        return;
    }

    string judulTemp = f->info.judul;
    string kodeTemp = f->info.kode;
    if (deleteFilm(LF, root, kode)) {
        cout << "Film " << judulTemp << " (" << kodeTemp << ") beserta seluruh relasinya berhasil dihapus." << endl;
    } else {
        cout << "Gagal menghapus film." << endl;
    }
}

void menuHapusAktor(ListFilm &LF, ListAktor &LA) {
    if (isEmptyAktor(LA)) {
        cout << "(Belum ada data aktor untuk dihapus)" << endl;
        return;
    }
    string id;
    cout << "[HAPUS DATA AKTOR]" << endl;
    cout << "Masukkan ID aktor yang ingin dihapus: ";
    cin >> id;

    adrAktor a = searchAktor(LA, id);
    if (a == nullptr) {
        cout << "Gagal: aktor dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }

    string namaTemp = a->info.nama;
    string idTemp = a->info.id;
    if (deleteAktor(LF, LA, id)) {
        cout << "Aktor " << namaTemp << " (" << idTemp << ") beserta seluruh relasinya berhasil dihapus." << endl;
    } else {
        cout << "Gagal menghapus aktor." << endl;
    }
}

void menuHapusRelasi(ListFilm &LF) {
    if (isEmptyFilm(LF)) {
        cout << "(Belum ada data film)" << endl;
        return;
    }
    string kode, id;
    cout << "[HAPUS RELASI PERAN]" << endl;
    cout << "Masukkan kode film: ";
    cin >> kode;

    adrFilm f = searchFilm(LF, kode);
    if (f == nullptr) {
        cout << "Gagal: film dengan kode " << kode << " tidak ditemukan." << endl;
        return;
    }

    cout << "Masukkan ID aktor yang ingin dihapus dari film " << f->info.judul << ": ";
    cin >> id;

    adrRelasi r = findRelasi(f, id);
    if (r == nullptr) {
        cout << "Gagal: relasi aktor dengan ID " << id << " tidak ditemukan pada film ini." << endl;
        return;
    }

    string namaAktor = r->aktor->info.nama;
    if (deleteRelasi(f, id)) {
        cout << "Relasi aktor " << namaAktor << " pada film " << f->info.judul << " berhasil dihapus." << endl;
    } else {
        cout << "Gagal menghapus relasi." << endl;
    }
}

void tampilSemuaAktor(ListAktor LA) {
    if (isEmptyAktor(LA)) {
        cout << "(Belum ada data aktor)" << endl;
        return;
    }
    int no = 1;
    adrAktor q = LA.first;
    while (q != nullptr) {
        cout << no << ". " << q->info.nama << " (" << q->info.id << ") | Negara: "
             << q->info.negaraAsal << endl;
        no++;
        q = q->next;
    }
}

void tampilMenu() {
    cout << endl;
    cout << "======= DATABASE FILM DAN AKTOR (PROGRESS 1) =======" << endl;
    cout << "  1. Tambah film" << endl;
    cout << "  2. Tambah aktor" << endl;
    cout << "  3. Tambah relasi peran (film-aktor)" << endl;
    cout << "  4. Tampilkan semua film beserta aktor" << endl;
    cout << "  5. Tampilkan semua aktor" << endl;
    cout << "  6. Rekomendasi film aktor favorit" << endl;
    cout << "  7. Rata-rata rating per genre per tahun" << endl;
    cout << "  8. Cari film berdasarkan kata pada judul" << endl;
    cout << "  9. Rekomendasi film favorit" << endl;
    cout << "  10. Cari film berdasarkan gendre" << endl;
    cout << "  11. Hapus film" << endl;
    cout << "  12. Hapus aktor" << endl;
    cout << "  13. Hapus relasi peran (film-aktor)" << endl;
    cout << "  0. Keluar" << endl;
    cout << "====================================================" << endl;
}

int main() {
    ListFilm LFilm;
    ListAktor LAktor;
    BSTFilm root;

    createListFilm(LFilm);
    createListAktor(LAktor);
    createBST(root);

    loadDummyData(LFilm, LAktor, root);
    cout << "Data dummy awal dimuat: 12 film, 13 aktor, beserta relasi peran." << endl;

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        cout << "Pilih menu: ";
        cin >> pilih;
        cout << endl;

        if (pilih == 1) {
            menuTambahFilm(LFilm, root);
        } else if (pilih == 2) {
            menuTambahAktor(LAktor);
        } else if (pilih == 3) {
            menuTambahRelasi(LFilm, LAktor);
        } else if (pilih == 4) {
            displayListFilm(LFilm);
        } else if (pilih == 5) {
            tampilSemuaAktor(LAktor);
        } else if (pilih == 6) {
            string idAtauNama;
            cout << "Masukkan ID atau nama aktor favorit: ";
            getline(cin >> ws, idAtauNama);
            rekomendasiFilmAktorFavorit(LFilm, LAktor, idAtauNama);
        } else if (pilih == 7) {
            rataRataRatingPerGenreTahun(LFilm);
        } else if (pilih == 8) {
            string kataKunci;
            cout << "Masukkan kata kunci judul film: ";
            getline(cin >> ws, kataKunci);
            cariFilmBerdasarkanKataJudul(LFilm, kataKunci);
        } else if (pilih == 9) {
            string KodeAtauJudul;
            cout << "Masukkan Kode atau Judul Film favorit: ";
            getline(cin >> ws, KodeAtauJudul);
            rekomendasiFilmFavorit(LFilm, KodeAtauJudul);
        } else if (pilih == 10) {
            string Kunci;
            cout << "Masukkan kata kunci gendre film: ";
            getline(cin >> ws, Kunci);
            cariFilmBerdasarkanGendre(LFilm, Kunci);
        } else if (pilih == 11) {
            menuHapusFilm(LFilm, root);
        } else if (pilih == 12) {
            menuHapusAktor(LFilm, LAktor);
        } else if (pilih == 13) {
            menuHapusRelasi(LFilm);
        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}