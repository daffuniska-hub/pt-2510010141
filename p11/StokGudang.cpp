#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_STOK = 8;

//tingkat 1
void TampilkanStok(const string namabarang[], const int jumlahstok[], const double harga[], int jumlahbarang);
void BarangMasuk(const string namabarang[], int jumlahstok[], const double harga[], int jumlahbarang);
void BarangKeluar(const string namabarang[], int jumlahstok[], const double harga[], int jumlahbarang);
void TampilStokTipis(const string namabarang[], const int jumlahstok[], const double harga[], int jumlahbarang);
//tingkat 2
int bacaBulat(string label, int bawah, int atas);
int cetakLaporanMasuk(const string nama[], const double harga[], const int masuk[], int jumlahbarang);
int cetakLaporanKeluar(const string nama[], const double harga[], const int keluar[], int jumlahbarang);

int main () {
    string namabarang[MAKS_STOK] = {"Beras", "Gula", "Susu", "Telur", "Tepung Terigu", "Mie Instan"};
    int jumlahstok[MAKS_STOK] = {50, 35, 25, 15, 20, 25};
    double harga[MAKS_STOK] = {14000, 20000, 25000, 18000, 10000, 3200};
    int jumlah_barang = 6;

    int pilihan = 0;
    do {
        cout << "\n=== Inventaris Gudang ===\n";
        cout << "1. Lihat Stok\n";
        cout << "2. Barang Masuk\n";
        cout << "3. Barang Keluar\n";
        cout << "4. Stok Barang Yang Menipis\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                TampilkanStok(namabarang, jumlahstok, harga, jumlah_barang);
                break;
            case 2:
                BarangMasuk(namabarang, jumlahstok, harga, jumlah_barang);
                break;
            case 3:
                BarangKeluar(namabarang, jumlahstok, harga, jumlah_barang);
                break;
            case 4:
                TampilStokTipis(namabarang, jumlahstok, harga, jumlah_barang);
                break;
            default:
                cout << "Program Inventaris ditutup.\n";
        }
    } while (pilihan != 0);
    return 0;
}

void TampilkanStok(const string namabarang[], const int jumlahstok[], const double harga[], int jumlahbarang) {
    cout << "\nNo  Barang            Harga  Stok\n";
    for (int i = 0; i < jumlahbarang; i++) {
        cout << setw(2) << i + 1 << "  " << left << setw(14) << namabarang[i]
             << right << setw(7) << harga[i] << setw(6) << jumlahstok[i] << "\n";
    }
}

void BarangMasuk(const string namabarang[], int jumlahstok[], const double harga[], int jumlahbarang) {
    int masuk[MAKS_STOK] = {};
    TampilkanStok(namabarang, jumlahstok, harga, jumlahbarang);

    int nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlahbarang);
    while (nomor != 0) {
        int i = nomor - 1;           
        int banyak = bacaBulat("Jumlah masuk", 1, 1000);
        masuk[i] += banyak;
        nomor = bacaBulat("Nomor barang (0 selesai)", 0, jumlahbarang);
    }

    int total = cetakLaporanMasuk(namabarang, harga, masuk, jumlahbarang);
    if (total > 0) {
        for (int i = 0; i < jumlahbarang; i++) {
            jumlahstok[i] += masuk[i];
        }
    }
}


void BarangKeluar(const string namabarang[], int jumlahstok[], const double harga[], int jumlahbarang) {
    int keluar[MAKS_STOK] = {};
    TampilkanStok(namabarang, jumlahstok, harga, jumlahbarang);

    int nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlahbarang);
    while (nomor != 0) {
        int i = nomor - 1;                          // nomor menu 1..jumlah, indeks 0..jumlah-1
        int sisa = jumlahstok[i] - keluar[i];
        if (sisa <= 0) {
            cout << "Stok " << namabarang[i] << " habis.\n";
        } else {
            cout << "Sisa " << namabarang[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Banyak", 1, sisa);
            keluar[i] += banyak;
        }
        nomor = bacaBulat("Nomor Barang (0 selesai)", 0, jumlahbarang);
    }

    int total = cetakLaporanKeluar(namabarang, harga, keluar, jumlahbarang);
    if (total > 0) {
        for (int i = 0; i < jumlahbarang; i++) {
            jumlahstok[i] -= keluar[i];
        }
    }
}

void TampilStokTipis(const string namabarang[], const int jumlahstok[], const double harga[], int jumlahbarang) {
    bool adaTipis = false;
    cout << "\n--- Stok Barang Yang Menipis ---\n";
    cout << "No  Barang            Harga  Stok\n";
    for (int i = 0; i < jumlahbarang; i++) {
        if (jumlahstok[i] < 5) {
            cout << setw(2) << i + 1 << "  " << left << setw(14) << namabarang[i]
                 << right << setw(7) << harga[i] << setw(6) << jumlahstok[i] << "\n";
            adaTipis = true;
        }
    }
    if (!adaTipis) {
        cout << "Tidak ada barang dengan stok menipis.\n";
    }
}

int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

int cetakLaporanMasuk(const string nama[], const double harga[], const int masuk[], int jumlahbarang) {
    int total = 0;
    cout << "\n--- Laporan Barang Masuk ---\n";
    for (int i = 0; i < jumlahbarang; i++) {
        if (masuk[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(3) << masuk[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << masuk[i] * harga[i] << "\n";
            total += masuk[i] * harga[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada barang yang masuk.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}

int cetakLaporanKeluar(const string nama[], const double harga[], const int keluar[], int jumlahbarang) {
    int total = 0;
    cout << "\n--- Laporan Barang Keluar ---\n";
    for (int i = 0; i < jumlahbarang; i++) {
        if (keluar[i] > 0) {
            cout << left << setw(14) << nama[i] << right << setw(3) << keluar[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << keluar[i] * harga[i] << "\n";
            total += keluar[i] * harga[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada barang yang keluar.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}


