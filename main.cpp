#include "kategori.h"
#include "ownership.h"

const string ADMIN_PASSWORD = "admin123";

bool bacaTeks(const string &pesan, string &teks) {
    while (true) {
        cout << pesan << " : ";
        if (!getline(cin, teks)) {
            return false;
        }
        if (!teks.empty()) {
            return true;
        }
        cout << "Teks tidak boleh kosong.\n";
    }
}

int bacaInt(string pesan) {
    int angka;
    cout << pesan << " : ";
    while (!(cin >> angka)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka! " << pesan << " : ";
    }
    cin.ignore(1000, '\n');
    return angka;
}

// Data awal: tiga kategori dan tujuh game.
void seedData(ListKategori &katalog) {
    addressKategori rpg = createParent("K01", "RPG");
    addressKategori fps = createParent("K02", "FPS / Shooter");
    addressKategori sport = createParent("K03", "Sports & Racing");
    insertParent(katalog, rpg);
    insertParent(katalog, fps);
    insertParent(katalog, sport);

    insertChild(rpg, createChild("G001", "Elden Ring", "Action RPG", 499, 4.9));
    insertChild(rpg, createChild("G002", "Persona 5 Royal", "JRPG", 399, 4.8));
    insertChild(rpg, createChild("G003", "Baldur's Gate 3", "CRPG", 599, 4.9));
    insertChild(fps, createChild("G004", "Valorant", "Tactical FPS", 0, 4.3));
    insertChild(fps, createChild("G005", "Counter-Strike 2", "Tactical FPS", 0, 4.5));
    insertChild(sport, createChild("G006", "EA Sports FC 26", "Sports", 699, 4.2));
    insertChild(sport, createChild("G007", "Forza Horizon 5", "Racing", 499, 4.7));
}

void menuPemain() {
    cout << "\n========================================" << endl;
    cout << "       GAME CORNER - MENU PEMAIN" << endl;
    cout << "========================================" << endl;
    cout << "1. Jelajahi katalog" << endl;
    cout << "2. Cari game" << endl;
    cout << "3. Game per kategori" << endl;
    cout << "4. Beli game" << endl;
    cout << "5. Koleksi saya" << endl;
    cout << "6. Refund game" << endl;
    cout << "7. Masuk sebagai admin" << endl;
    cout << "0. Keluar" << endl;
    cout << "========================================" << endl;
}

void menuAdmin() {
    cout << "\n========================================" << endl;
    cout << "       GAME CORNER - MENU ADMIN" << endl;
    cout << "========================================" << endl;
    cout << "1. Tambah kategori" << endl;
    cout << "2. Hapus kategori" << endl;
    cout << "3. Cari kategori" << endl;
    cout << "4. Daftar kategori" << endl;
    cout << "5. Tambah game" << endl;
    cout << "6. Hapus game" << endl;
    cout << "7. Cari game" << endl;
    cout << "8. Game per kategori" << endl;
    cout << "9. Kembali ke menu pemain" << endl;
    cout << "0. Keluar" << endl;
    cout << "========================================" << endl;
}

// Menyamakan pilihan pemain dengan operasi pada menu admin.
int petakanPilihan(int pilihan, bool admin) {
    if (admin) {
        if (pilihan == 9) {
            return 13;
        }
        if (pilihan >= 0 && pilihan <= 8) {
            return pilihan;
        }
        return -1;
    }

    switch (pilihan) {
        case 0:
            return 0;
        case 1:
            return 12;
        case 2:
            return 7;
        case 3:
            return 8;
        case 4:
            return 9;
        case 5:
            return 11;
        case 6:
            return 10;
        case 7:
            return 13;
        default:
            return -1;
    }
}

void sesi(ListKategori &katalog, ListOwned &koleksi) {
    bool admin = false;
    bool tampilMenu = true;
    string kode, id, nama, judul, genre, password;
    int pilihan, harga, rating;
    addressKategori K, asal;
    addressGame G;
    addressOwned O;

    while (true) {
        if (tampilMenu) {
            if (admin) {
                menuAdmin();
            } else {
                menuPemain();
            }
            cout << "Total game di katalog: " << hitungTotalGame(katalog) << endl;
        } else {
            cout << "\n99. Lihat menu | 0. Keluar" << endl;
        }
        tampilMenu = false;

        pilihan = bacaInt("Pilihan");
        if (pilihan == 99) {
            tampilMenu = true;
        } else {
            switch (petakanPilihan(pilihan, admin)) {
                case 0:
                    return;

                case 1:
                    cout << "\nTAMBAH KATEGORI" << endl;
                    if (!bacaTeks("Kode kategori", kode)) {
                        return;
                    }
                    if (findParent(katalog, kode) != Nil) {
                        cout << "Kode kategori sudah dipakai." << endl;
                        break;
                    }
                    if (!bacaTeks("Nama kategori", nama)) {
                        return;
                    }
                    insertParent(katalog, createParent(kode, nama));
                    cout << "Kategori berhasil ditambahkan." << endl;
                    break;

                case 2:
                    if (!bacaTeks("Kode kategori", kode)) {
                        return;
                    }
                    if (deleteParent(katalog, kode)) {
                        cout << "Kategori dan seluruh game berhasil dihapus." << endl;
                    } else {
                        cout << "Kategori tidak ditemukan." << endl;
                    }
                    break;

                case 3:
                    if (!bacaTeks("Kode kategori", kode)) {
                        return;
                    }
                    K = findParent(katalog, kode);
                    if (K != Nil) {
                        cout << "Kode        : " << K->info.kodeKategori << endl;
                        cout << "Nama        : " << K->info.namaKategori << endl;
                        cout << "Jumlah game : " << hitungJumlahGame(K) << endl;
                    } else {
                        cout << "Kategori tidak ditemukan." << endl;
                    }
                    break;

                case 4:
                    printParent(katalog);
                    break;

                case 5:
                    cout << "\nTAMBAH GAME" << endl;
                    if (!bacaTeks("Kode kategori", kode)) {
                        return;
                    }
                    K = findParent(katalog, kode);
                    if (K == Nil) {
                        cout << "Kategori tidak ditemukan." << endl;
                        break;
                    }
                    if (!bacaTeks("ID game", id)) {
                        return;
                    }
                    if (findGameGlobal(katalog, id, asal) != Nil) {
                        cout << "ID game sudah dipakai." << endl;
                        break;
                    }

                    if (!bacaTeks("Judul", judul)) {
                        return;
                    }
                    if (!bacaTeks("Genre", genre)) {
                        return;
                    }
                    do {
                        harga = bacaInt("Harga (ribuan rupiah)");
                        if (harga < 0) {
                            cout << "Harga minimal 0." << endl;
                        }
                    } while (harga < 0);

                    do {
                        rating = bacaInt("Rating (0-5)");
                        if (rating < 0 || rating > 5) {
                            cout << "Rating harus 0 sampai 5." << endl;
                        }
                    } while (rating < 0 || rating > 5);

                    insertChild(K, createChild(id, judul, genre, harga, rating));
                    cout << "Game berhasil ditambahkan." << endl;
                    break;

                case 6:
                    if (!bacaTeks("Kode kategori", kode)) {
                        return;
                    }
                    K = findParent(katalog, kode);
                    if (K == Nil) {
                        cout << "Kategori tidak ditemukan." << endl;
                        break;
                    }
                    if (!bacaTeks("ID game", id)) {
                        return;
                    }
                    if (deleteChild(K, id)) {
                        cout << "Game berhasil dihapus." << endl;
                    } else {
                        cout << "Game tidak ditemukan." << endl;
                    }
                    break;

                case 7:
                    if (!bacaTeks("ID game", id)) {
                        return;
                    }
                    G = findGameGlobal(katalog, id, K);
                    if (G == Nil) {
                        cout << "Game tidak ditemukan." << endl;
                        break;
                    }
                    cout << "ID       : " << G->info.idGame << endl;
                    cout << "Judul    : " << G->info.judul << endl;
                    cout << "Kategori : " << K->info.namaKategori << endl;
                    cout << "Genre    : " << G->info.genre << endl;
                    cout << "Harga    : ";
                    printHarga(G->info.harga);
                    cout << endl;
                    cout << "Rating   : " << G->info.rating << "/5" << endl;
                    if (findOwned(koleksi, id) != Nil) {
                        cout << "Status   : Sudah dimiliki" << endl;
                    } else {
                        cout << "Status   : Belum dimiliki" << endl;
                    }
                    break;

                case 8:
                    printParent(katalog);
                    if (!isEmptyKategori(katalog)) {
                        if (!bacaTeks("Kode kategori", kode)) {
                            return;
                        }
                        printChild(findParent(katalog, kode));
                    }
                    break;

                case 9:
                    if (!bacaTeks("ID game", id)) {
                        return;
                    }
                    G = findGameGlobal(katalog, id, K);
                    if (G == Nil) {
                        cout << "Game tidak ditemukan." << endl;
                        break;
                    }
                    O = createOwned(id, G->info.judul, K->info.namaKategori,
                                    G->info.harga);
                    if (!insertOwned(koleksi, O)) {
                        dealokasiOwned(O);
                        cout << "Game sudah dimiliki." << endl;
                    } else {
                        cout << "Game berhasil dibeli: " << G->info.judul << endl;
                        cout << "Dibayar: ";
                        if (G->info.harga == 0) {
                            cout << "Rp0";
                        } else {
                            printHarga(G->info.harga);
                        }
                        cout << endl;
                    }
                    break;

                case 10:
                    if (isEmptyOwned(koleksi)) {
                        cout << "Koleksi masih kosong." << endl;
                        break;
                    }
                    if (!bacaTeks("ID game", id)) {
                        return;
                    }
                    O = findOwned(koleksi, id);
                    if (O == Nil) {
                        cout << "Game tidak ada di koleksi." << endl;
                    } else {
                        cout << "Refund: " << O->info.judul << endl;
                        cout << "Dikembalikan: ";
                        if (O->info.hargaBeli == 0) {
                            cout << "Rp0";
                        } else {
                            printHarga(O->info.hargaBeli);
                        }
                        cout << endl;
                        deleteOwned(koleksi, id);
                        cout << "Refund berhasil." << endl;
                    }
                    break;

                case 11:
                    printOwned(koleksi);
                    break;

                case 12:
                    printAll(katalog);
                    break;

                case 13:
                    if (admin) {
                        admin = false;
                        cout << "Kembali ke menu pemain." << endl;
                    } else {
                        if (!bacaTeks("Password admin", password)) {
                            return;
                        }
                        if (password == ADMIN_PASSWORD) {
                            admin = true;
                            cout << "Berhasil masuk sebagai admin." << endl;
                        } else {
                            cout << "Password salah." << endl;
                        }
                    }
                    tampilMenu = true;
                    break;

                default:
                    cout << "Pilihan tidak tersedia." << endl;
                    break;
            }
        }
    }
}

int main() {
    ListKategori katalog;
    ListOwned koleksi;

    createListKategori(katalog);
    createListOwned(koleksi);
    seedData(katalog);
    sesi(katalog, koleksi);

    while (!isEmptyOwned(koleksi)) {
        deleteOwned(koleksi, koleksi.first->info.idGame);
    }

    while (!isEmptyKategori(katalog)) {
        deleteParent(katalog, katalog.first->info.kodeKategori);
    }

    cout << "\nProgram selesai." << endl;
    return 0;
}
