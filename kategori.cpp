#include "kategori.h"

// Inisialisasi dan alokasi node
void createListKategori(ListKategori &L) {
    L.first = Nil;
    L.last = Nil;
}

void createListGame(ListGame &L) {
    L.first = Nil;
    L.last = Nil;
}

bool isEmptyKategori(ListKategori L) {
    return L.first == Nil;
}

bool isEmptyGame(ListGame L) {
    return L.first == Nil;
}

addressKategori alokasiKategori(infotypeKategori X) {
    addressKategori P = new ElmKategori;
    P->info = X;
    P->next = Nil;
    createListGame(P->childList);
    return P;
}

addressGame alokasiGame(infotypeGame X) {
    addressGame P = new ElmGame;
    P->info = X;
    P->next = Nil;
    return P;
}

void dealokasiKategori(addressKategori &P) {
    delete P;
    P = Nil;
}

void dealokasiGame(addressGame &P) {
    delete P;
    P = Nil;
}

// Parent: kategori game
addressKategori createParent(string kode, string nama) {
    Kategori X;
    X.kodeKategori = kode;
    X.namaKategori = nama;
    return alokasiKategori(X);
}

void insertParent(ListKategori &L, addressKategori P) {
    if (P == Nil) return;
    P->next = Nil;
    if (isEmptyKategori(L)) {
        L.first = P;
    } else {
        L.last->next = P;
    }
    L.last = P;
}

addressKategori findParent(ListKategori L, string kode) {
    addressKategori P = L.first;
    while (P != Nil) {
        if (P->info.kodeKategori == kode) return P;
        P = P->next;
    }
    return Nil;
}

bool deleteParent(ListKategori &L, string kode) {
    addressKategori P = L.first;
    addressKategori prev = Nil;
    while (P != Nil && P->info.kodeKategori != kode) {
        prev = P;
        P = P->next;
    }
    if (P == Nil) return false;

    // Hapus semua child sebelum parent dihapus.
    while (!isEmptyGame(P->childList)) {
        deleteChild(P, P->childList.first->info.idGame);
    }

    if (prev == Nil) L.first = P->next;
    else prev->next = P->next;
    if (P == L.last) L.last = prev;

    dealokasiKategori(P);
    return true;
}

// Harga disimpan dalam ribuan rupiah. Tampilkan tanpa pemformatan tambahan.
void printHarga(long harga) {
    if (harga == 0) cout << "Gratis";
    else cout << "Rp" << harga << "000";
}

void printParent(ListKategori L) {
    cout << "\nDAFTAR KATEGORI" << endl;
    cout << "----------------------------------------" << endl;
    if (isEmptyKategori(L)) {
        cout << "Belum ada kategori." << endl;
        return;
    }

    addressKategori P = L.first;
    while (P != Nil) {
        cout << P->info.kodeKategori << " - " << P->info.namaKategori
             << " (" << hitungJumlahGame(P) << " game)" << endl;
        P = P->next;
    }
}

// Child: game di dalam kategori
addressGame createChild(string id, string judul, string genre, int harga, float rating) {
    Game X;
    X.idGame = id;
    X.judul = judul;
    X.genre = genre;
    X.harga = harga;
    X.rating = rating;
    return alokasiGame(X);
}

bool insertChild(addressKategori parent, addressGame P) {
    if (parent == Nil || P == Nil) return false;
    P->next = Nil;
    if (isEmptyGame(parent->childList)) {
        parent->childList.first = P;
    } else {
        parent->childList.last->next = P;
    }
    parent->childList.last = P;
    return true;
}

addressGame findChild(addressKategori parent, string id) {
    if (parent == Nil) return Nil;
    addressGame P = parent->childList.first;
    while (P != Nil) {
        if (P->info.idGame == id) return P;
        P = P->next;
    }
    return Nil;
}

bool deleteChild(addressKategori parent, string id) {
    if (parent == Nil) return false;
    addressGame P = parent->childList.first;
    addressGame prev = Nil;
    while (P != Nil && P->info.idGame != id) {
        prev = P;
        P = P->next;
    }
    if (P == Nil) return false;
    if (prev == Nil) parent->childList.first = P->next;
    else prev->next = P->next;
    if (P == parent->childList.last) parent->childList.last = prev;
    dealokasiGame(P);
    return true;
}

void printChild(addressKategori parent) {
    if (parent == Nil) {
        cout << "Kode kategori tidak ditemukan." << endl;
        return;
    }

    cout << "\n" << parent->info.kodeKategori << " - "
         << parent->info.namaKategori << " (" << hitungJumlahGame(parent)
         << " game)" << endl;
    cout << "----------------------------------------" << endl;

    addressGame P = parent->childList.first;
    if (P == Nil) cout << "Belum ada game dalam kategori ini." << endl;

    while (P != Nil) {
        cout << P->info.idGame << " - " << P->info.judul << endl;
        cout << "  Genre  : " << P->info.genre << endl;
        cout << "  Harga  : ";
        printHarga(P->info.harga);
        cout << endl;
        cout << "  Rating : " << P->info.rating << "/5" << endl;
        P = P->next;
    }
}

addressGame findGameGlobal(ListKategori L, string id, addressKategori &parentOut) {
    parentOut = L.first;
    while (parentOut != Nil) {
        addressGame P = findChild(parentOut, id);
        if (P != Nil) return P;
        parentOut = parentOut->next;
    }
    return Nil;
}

void printAll(ListKategori L) {
    cout << "\nKATALOG GAME" << endl;
    if (isEmptyKategori(L)) {
        cout << "Katalog masih kosong." << endl;
        return;
    }
    addressKategori P = L.first;
    while (P != Nil) {
        printChild(P);
        P = P->next;
    }
    cout << "----------------------------------------" << endl;
    cout << "Total " << hitungTotalGame(L) << " game di katalog." << endl;
}

int hitungJumlahGame(addressKategori parent) {
    if (parent == Nil) return 0;
    int jumlah = 0;
    addressGame P = parent->childList.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

int hitungTotalGame(ListKategori L) {
    int total = 0;
    addressKategori P = L.first;
    while (P != Nil) {
        total += hitungJumlahGame(P);
        P = P->next;
    }
    return total;
}
