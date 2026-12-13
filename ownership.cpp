#include "ownership.h"

void createListOwned(ListOwned &L) {
    L.first = Nil;
    L.last = Nil;
}

bool isEmptyOwned(ListOwned L) {
    return L.first == Nil;
}

addressOwned alokasiOwned(infotypeOwned X) {
    addressOwned P = new ElmOwned;
    P->info = X;
    P->next = Nil;
    return P;
}

void dealokasiOwned(addressOwned &P) {
    delete P;
    P = Nil;
}

addressOwned createOwned(string id, string judul, string kategori, int harga) {
    OwnedGame X;
    X.idGame = id;
    X.judul = judul;
    X.kategoriAsal = kategori;
    X.hargaBeli = harga;
    return alokasiOwned(X);
}

addressOwned findOwned(ListOwned L, string id) {
    addressOwned P = L.first;
    while (P != Nil) {
        if (P->info.idGame == id) return P;
        P = P->next;
    }
    return Nil;
}

bool insertOwned(ListOwned &L, addressOwned P) {
    if (P == Nil || findOwned(L, P->info.idGame) != Nil) return false;
    P->next = Nil;
    if (isEmptyOwned(L)) L.first = P;
    else L.last->next = P;
    L.last = P;
    return true;
}

bool deleteOwned(ListOwned &L, string id) {
    addressOwned P = L.first;
    addressOwned prev = Nil;
    while (P != Nil && P->info.idGame != id) {
        prev = P;
        P = P->next;
    }
    if (P == Nil) return false;
    if (prev == Nil) L.first = P->next;
    else prev->next = P->next;
    if (P == L.last) L.last = prev;
    dealokasiOwned(P);
    return true;
}

long hitungTotalBelanja(ListOwned L) {
    long total = 0;
    addressOwned P = L.first;
    while (P != Nil) {
        total += P->info.hargaBeli;
        P = P->next;
    }
    return total;
}

void printOwned(ListOwned L) {
    cout << "\nKOLEKSI SAYA" << endl;
    cout << "----------------------------------------" << endl;
    if (isEmptyOwned(L)) {
        cout << "Koleksimu masih kosong." << endl;
        return;
    }

    int jumlah = 0;
    addressOwned P = L.first;
    while (P != Nil) {
        cout << P->info.idGame << " - " << P->info.judul << endl;
        cout << "  Kategori : " << P->info.kategoriAsal << endl;
        cout << "  Harga    : ";
        printHarga(P->info.hargaBeli);
        cout << endl;
        jumlah++;
        P = P->next;
    }

    cout << "----------------------------------------" << endl;
    cout << "Jumlah game  : " << jumlah << endl;
    cout << "Total belanja: ";
    if (hitungTotalBelanja(L) == 0) cout << "Rp0";
    else printHarga(hitungTotalBelanja(L));
    cout << endl;
}
