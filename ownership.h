#ifndef OWNERSHIP_H
#define OWNERSHIP_H

#include "kategori.h"

// Satu node koleksi menyimpan salinan informasi game.
struct OwnedGame {
    string idGame;
    string judul;
    string kategoriAsal;
    int hargaBeli;
};
typedef OwnedGame infotypeOwned;
typedef struct ElmOwned *addressOwned;

struct ElmOwned {
    infotypeOwned info;
    addressOwned next;
};

struct ListOwned {
    addressOwned first;
    addressOwned last;
};

void createListOwned(ListOwned &L);
bool isEmptyOwned(ListOwned L);
addressOwned alokasiOwned(infotypeOwned X);
void dealokasiOwned(addressOwned &P);
addressOwned createOwned(string id, string judul, string kategori, int harga);
addressOwned findOwned(ListOwned L, string id);
bool insertOwned(ListOwned &L, addressOwned P);
bool deleteOwned(ListOwned &L, string id);
void printOwned(ListOwned L);
long hitungTotalBelanja(ListOwned L);

#endif
