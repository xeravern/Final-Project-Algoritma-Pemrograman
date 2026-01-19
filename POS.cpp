#include <iostream>
#include <vector>
#include <fstream>
#include <limits>
using namespace std;

struct Item {
    string nama;
    int stok;
    int harga;
};

vector<Item> katalog;

int readInt(const string &prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buang sisa baris
            return x;
        } else {
            cout << "Input salah.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string readLine(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    while (s.empty()) {
        cout << "Input ga bole kosong. Coba lagi.\n";
        cout << prompt;
        getline(cin, s);
    }
    return s;
}

void tampilkanKatalog() {
    cout << "\n===== KATALOG MENU =====\n";
    if (katalog.empty()) {
        cout << "Belum ada menu.\n";
        return;
    }
    for (int i = 0; i < (int)katalog.size(); i++) {
        cout << i+1 << ". " << katalog[i].nama << " | Stok: " << katalog[i].stok << " | Harga: " << katalog[i].harga << endl;
    }
}

void tambahKatalog() {
    Item baru;
    cout << "\n===== TAMBAH MENU =====\n";
    // gunakan getline agar nama bisa mengandung spasi
    baru.nama = readLine("Nama barang: ");
    baru.stok = readInt("Stok: ");
    baru.harga = readInt("Harga barang: ");

    katalog.push_back(baru);
    cout << "Menu berhasil ditambahkan!\n";
}

void transaksi() {
    if (katalog.empty()) {
        cout << "Katalog kosong! Tambah menu dulu.\n";
        return;
    }

    int pilih, qty;
    int total = 0;
    string laporan = "===== TRANSAKSI =====\n";

    while (true) {
        tampilkanKatalog();
        pilih = readInt("Pilih menu (0 untuk selesai): ");
        if (pilih == 0) break;
        if (pilih < 1 || pilih > (int)katalog.size()) {
            cout << "Pilihan ga valid!\n";
            continue;
        }

        qty = readInt("Jumlah: ");
        if (qty <= 0) {
            cout << "Jumlah harus lebih dari 0.\n";
            continue;
        }

        if (qty > katalog[pilih-1].stok) {
            cout << "Stok tidak cukup!\n";
            continue;
        }

        int subtotal = qty * katalog[pilih-1].harga;
        total += subtotal;
        katalog[pilih-1].stok -= qty;

        laporan += katalog[pilih-1].nama + " x" + to_string(qty) + " = " + to_string(subtotal) + "\n";
    }

    cout << "Total belanja: " << total << endl;
    laporan += "Total: " + to_string(total) + "\n";

    int bayar = readInt("Bayar: ");
    while (bayar < total) {
        cout << "Uang kurang. Masukkan jumlah yang cukup.\n";
        bayar = readInt("Bayar: ");
    }
    int kembali = bayar - total;

    cout << "Kembalian: " << kembali << endl;
    laporan += "Bayar: " + to_string(bayar) + "\nKembalian: " + to_string(kembali) + "\n";

    ofstream file("transaksi.txt", ios::app);
    file << laporan << "-------------------------\n";
    file.close();

    cout << "Transaksi disimpan ke transaksi.txt\n";
}

int main() {
    int pilihan;

    while (true) {
        cout << "\n===== APLIKASI KASIR =====\n";
        cout << "1. Transaksi\n";
        cout << "2. Tambah katalog\n";
        cout << "3. Keluar\n";
        pilihan = readInt("Pilih: ");

        switch (pilihan) {
            case 1: transaksi(); break;
            case 2: tambahKatalog(); break;
            case 3: cout << "Terima kasih!\n"; return 0;
            default: cout << "Pilihan tidak valid!\n";
        }
    }
}
