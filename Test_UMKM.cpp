#include <iostream>
#include <string>
#include <cstring>
using namespace std;

// ===== ENUM =====
enum StatusStok { HABIS, MENIPIS, AMAN };
enum JenisKode  { KODE_ANGKA, KODE_TEKS };

// ===== UNION =====
// kode barang bisa berupa angka ATAU teks (hanya salah satu)
union Kode {
    int  angka;
    char teks[8];
};

// ===== STRUCT =====
struct Barang {
    string    nama;
    int       harga;
    int       jumlah;     // stok saat ini
    int       terjual;    // total unit terjual (untuk sorting terlaris)
    JenisKode jenis;
    Kode      kode;
};

// ===== DATA GLOBAL =====
const int BATAS_MENIPIS = 3;
const int MAX_RIWAYAT   = 100;

int riwayat[MAX_RIWAYAT];      // ARRAY statis: riwayat total transaksi
int jumlahRiwayat = 0;

Barang* daftar = nullptr;      // ARRAY DINAMIS: "database" barang
int jumlahBarang = 0;
int kapasitas    = 2;

// ===== FUNCTION =====
void perbesarArray() {
    kapasitas *= 2;
    Barang* baru = new Barang[kapasitas];
    for (int i = 0; i < jumlahBarang; i++) {
        baru[i] = daftar[i];
    }
    delete[] daftar;
    daftar = baru;
    cout << "(Kapasitas database diperbesar menjadi " << kapasitas << ")\n";
}

StatusStok cekStok(const Barang& b) {
    if (b.jumlah == 0) {
        return HABIS;
    } else if (b.jumlah <= BATAS_MENIPIS) {
        return MENIPIS;
    } else {
        return AMAN;
    }
}

void tambahBarang() {
    if (jumlahBarang == kapasitas) {
        perbesarArray();
    }
    Barang& b = daftar[jumlahBarang];

    cin.ignore(1000, '\n');
    cout << "Nama barang : ";
    getline(cin, b.nama);
    cout << "Harga       : ";
    cin >> b.harga;
    cout << "Jumlah stok : ";
    cin >> b.jumlah;
    b.terjual = 0;

    int pilihJenis;
    cout << "Jenis kode (1=angka, 2=teks): ";
    cin >> pilihJenis;
    if (pilihJenis == 1) {
        b.jenis = KODE_ANGKA;
        cout << "Kode (angka): ";
        cin >> b.kode.angka;
    } else {
        b.jenis = KODE_TEKS;
        string tmp;
        cout << "Kode (maks 7 huruf): ";
        cin >> tmp;
        strncpy(b.kode.teks, tmp.c_str(), 7);
        b.kode.teks[7] = '\0';
    }

    jumlahBarang++;
    cout << "Barang tersimpan ke database.\n";
}

void tampilBarang() {
    cout << "\n=== MENU PENJUALAN ===\n";
    for (int i = 0; i < jumlahBarang; i++) {
        cout << i + 1 << ". " << daftar[i].nama
             << " | Rp" << daftar[i].harga
             << " | Stok: " << daftar[i].jumlah
             << " | Kode: ";
        if (daftar[i].jenis == KODE_ANGKA) cout << daftar[i].kode.angka;
        else                               cout << daftar[i].kode.teks;
        cout << "\n";
    }
}

void jual() {
    if (jumlahBarang == 0) {
        cout << "Belum ada barang. Input data barang dulu.\n";
        return;
    }

    tampilBarang();
    int pilih, qty;
    cout << "Pilih nomor barang: ";
    cin >> pilih;
    if (pilih < 1 || pilih > jumlahBarang) {
        cout << "Nomor barang tidak valid.\n";
        return;
    }

    Barang& b = daftar[pilih - 1];
    StatusStok status = cekStok(b);

    // Stok = 0 ?
    if (status == HABIS) {
        cout << "[TRANSAKSI DIBLOKIR] Stok habis. Silakan pilih barang lain.\n";
        return;
    }
    // Stok <= 3 ?
    if (status == MENIPIS) {
        cout << "[PERINGATAN] Stok " << b.nama << " tinggal " << b.jumlah
             << ". Segera restock!\n";
    }

    cout << "Jumlah beli: ";
    cin >> qty;
    if (qty <= 0 || qty > b.jumlah) {
        cout << "Jumlah tidak valid atau melebihi stok.\n";
        return;
    }

    // Transaksi penjualan + stok berkurang (database diperbarui)
    b.jumlah  -= qty;
    b.terjual += qty;
    int total = qty * b.harga;
    if (jumlahRiwayat < MAX_RIWAYAT) {
        riwayat[jumlahRiwayat++] = total;
    }
    cout << "Transaksi berhasil. Total: Rp" << total
         << " | Sisa stok: " << b.jumlah << "\n";

    if (cekStok(b) == HABIS) {
        cout << "[INFO] Stok " << b.nama << " sekarang habis.\n";
    }
}

void tampilRiwayat() {
    int jumlahSemua = 0;
    cout << "\n=== RIWAYAT TRANSAKSI ===\n";
    for (int i = 0; i < jumlahRiwayat; i++) {
        cout << i + 1 << ". Rp" << riwayat[i] << "\n";
        jumlahSemua += riwayat[i];
    }
    cout << "Total pendapatan: Rp" << jumlahSemua << "\n";
}

// Sorting barang dari yang paling laris ke yang kurang laris (bubble sort)
// dilakukan pada salinan agar urutan database asli tidak berubah
void sortingTerlaris() {
    if (jumlahBarang == 0) {
        cout << "Belum ada barang.\n";
        return;
    }

    Barang* salinan = new Barang[jumlahBarang];
    for (int i = 0; i < jumlahBarang; i++) {
        salinan[i] = daftar[i];
    }

    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - i - 1; j++) {
            if (salinan[j].terjual < salinan[j + 1].terjual) {
                Barang tmp     = salinan[j];
                salinan[j]     = salinan[j + 1];
                salinan[j + 1] = tmp;
            }
        }
    }

    cout << "\n=== BARANG TERLARIS ===\n";
    for (int i = 0; i < jumlahBarang; i++) {
        cout << i + 1 << ". " << salinan[i].nama
             << " | Terjual: " << salinan[i].terjual
             << " | Sisa stok: " << salinan[i].jumlah << "\n";
    }

    delete[] salinan;
}

// Daftar semua barang yang stoknya habis / menipis (if else + enum)
void tampilStokMenipis() {
    bool ada = false;
    cout << "\n=== PERINGATAN STOK ===\n";
    for (int i = 0; i < jumlahBarang; i++) {
        StatusStok s = cekStok(daftar[i]);
        if (s == HABIS) {
            cout << "[HABIS]   " << daftar[i].nama << "\n";
            ada = true;
        } else if (s == MENIPIS) {
            cout << "[MENIPIS] " << daftar[i].nama
                 << " (sisa " << daftar[i].jumlah << ")\n";
            ada = true;
        }
    }
    if (!ada) {
        cout << "Semua stok aman.\n";
    }
}

// ===== MAIN =====
int main() {
    daftar = new Barang[kapasitas];
    int pilihan;

    do {
        cout << "\n===== KASIR UMKM =====\n"
             << "1. Input data barang / input ulang stok\n"
             << "2. Menu penjualan\n"
             << "3. Riwayat transaksi\n"
             << "4. Barang terlaris (sorting)\n"
             << "5. Cek stok menipis\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahBarang();      break;
            case 2: jual();              break;
            case 3: tampilRiwayat();     break;
            case 4: sortingTerlaris();   break;
            case 5: tampilStokMenipis(); break;
            case 0: cout << "Terima kasih.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    delete[] daftar;
    return 0;
}