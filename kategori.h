#ifndef KATEGORI_H
#define KATEGORI_H

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

// Data game (child)
struct Game {
    string idGame;
    string judul;
    string genre;
    int harga;       // dalam ribuan rupiah
    float rating;
};
typedef Game infotypeGame;
typedef struct ElmGame *addressGame;

struct ElmGame {
    infotypeGame info;
    addressGame next;
};

struct ListGame {
    addressGame first;
    addressGame last;
};

// Data kategori (parent)
struct Kategori {
    string kodeKategori;
    string namaKategori;
};
typedef Kategori infotypeKategori;
typedef struct ElmKategori *addressKategori;

struct ElmKategori {
    infotypeKategori info;
    ListGame childList;
    addressKategori next;
};

struct ListKategori {
    addressKategori first;
    addressKategori last;
};

// Pembuatan list dan pengelolaan memori
void createListKategori(ListKategori &L);
void createListGame(ListGame &L);
bool isEmptyKategori(ListKategori L);
bool isEmptyGame(ListGame L);
addressKategori alokasiKategori(infotypeKategori X);
addressGame alokasiGame(infotypeGame X);
void dealokasiKategori(addressKategori &P);
void dealokasiGame(addressGame &P);

// Operasi parent
addressKategori createParent(string kode, string nama);
void insertParent(ListKategori &L, addressKategori P);
addressKategori findParent(ListKategori L, string kode);
bool deleteParent(ListKategori &L, string kode);
void printParent(ListKategori L);
void printHarga(long harga);

// Operasi child
addressGame createChild(string id, string judul, string genre, int harga, float rating);
bool insertChild(addressKategori parent, addressGame P);
addressGame findChild(addressKategori parent, string id);
bool deleteChild(addressKategori parent, string id);
void printChild(addressKategori parent);

// Pencarian dan rekap keseluruhan
addressGame findGameGlobal(ListKategori L, string id, addressKategori &parentOut);
void printAll(ListKategori L);
int hitungJumlahGame(addressKategori parent);
int hitungTotalGame(ListKategori L);

#endif
