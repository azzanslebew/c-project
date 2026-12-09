#include <iostream>
using namespace std;

// 1. Peningkatan: Menggunakan switch-case untuk daftar harga tiket
int hitungHargaTiket(int kodeFilm, int tipeHari)
{
    int hargaDasar = 0;

    switch (kodeFilm)
    {
    case 1: // Film Lokal
        hargaDasar = 30000;
        break;
    case 2: // Film Hollywood
        hargaDasar = 45000;
        break;
    case 3: // Film Animasi / 3D
        hargaDasar = 55000;
        break;
    default:
        hargaDasar = 30000;
        break;
    }

    // Tambahan biaya jika Weekend (Hari == 2)
    if (tipeHari == 2)
    {
        hargaDasar = hargaDasar + 15000;
    }

    return hargaDasar;
}

// 2. Peningkatan: Fungsi tambahan untuk menghitung biaya Add-On (Makanan/Minuman)
int hitungHargaSnack(int kodePaket, int jumlahPaket)
{
    int hargaPaket = 0;

    if (kodePaket == 1)
        hargaPaket = 25000; // Popcorn + Soda
    else if (kodePaket == 2)
        hargaPaket = 40000; // Combo Couple
    else
        hargaPaket = 0; // Tidak pesan

    return hargaPaket * jumlahPaket;
}

// 3. Peningkatan: Perhitungan total akhir dengan Diskon dan Pajak (PPN 10%)
int hitungTotalAkhir(int subtotalTiket, int subtotalSnack, int totalJumlahTiket)
{
    int totalKotor = subtotalTiket + subtotalSnack;
    int diskon = 0;

    // Promo: Jika beli minimal 4 tiket ATAU belanja di atas Rp 200.000
    if (totalJumlahTiket >= 4 || totalKotor >= 200000)
    {
        diskon = 20000;
    }

    int setelahDiskon = totalKotor - diskon;
    int pajak = setelahDiskon * 10 / 100; // Pajak 10%

    return setelahDiskon + pajak;
}

// 4. Peningkatan: Struk merinci komponen Tiket, Snack, Diskon, dan Pajak
void cetakStrukLengkap(int totalTiket, int subTiket, int subSnack, int totalAkhir, int bayar, int kembalian)
{
    int totalKotor = subTiket + subSnack;
    int diskon = (totalTiket >= 4 || totalKotor >= 200000) ? 20000 : 0;
    int pajak = (totalKotor - diskon) * 10 / 100;

    cout << "\n-----------------------------------------";
    cout << "\n          STRUK PEMBAYARAN               ";
    cout << "\n-----------------------------------------";
    cout << "\nTotal Tiket Dibeli  : " << totalTiket << " tiket";
    cout << "\nSubtotal Tiket      : Rp " << subTiket;
    cout << "\nSubtotal Snack      : Rp " << subSnack;
    cout << "\nDiskon Promo        : -Rp " << diskon;
    cout << "\nPajak Hiburan (10%) : +Rp " << pajak;
    cout << "\n-----------------------------------------";
    cout << "\nTotal Tagihan Akhir : Rp " << totalAkhir;
    cout << "\nUang Dibayarkan     : Rp " << bayar;
    cout << "\nUang Kembalian      : Rp " << kembalian;
    cout << "\n-----------------------------------------";
    cout << "\n      Terima Kasih & Selamat Menonton!   ";
    cout << "\n-----------------------------------------\n";
}

int main()
{
    int tipeHari, jumlahJenisPesanan;
    int kodeFilm, jumlahTiket, hargaSatuan;
    int kodeSnack, jumlahSnack;
    int uangBayar, kurang, kembalian;

    // Variabel akumulator untuk menampung beberapa kali input dalam 1 transaksi
    int akumulasiJumlahTiket = 0;
    int akumulasiSubtotalTiket = 0;
    int subtotalSnack = 0;

    cout << "--- KASIR BIOSKOP CINEPASS (MULTI-ITEM) ---\n";

    // Input Hari berlaku untuk 1 transaksi
    do
    {
        cout << "Pilih hari penayangan (1. Weekday / 2. Weekend): ";
        cin >> tipeHari;
    } while (tipeHari != 1 && tipeHari != 2);

    // 5. Peningkatan: Menggunakan perulangan FOR untuk membeli lebih dari 1 jenis film
    cout << "\nBerapa jenis film yang ingin dibeli? ";
    cin >> jumlahJenisPesanan;

    for (int i = 1; i <= jumlahJenisPesanan; i++)
    {
        cout << "\n--- Pesanan Film ke-" << i << " ---\n";
        cout << "1. Film Lokal (Rp 30.000)\n";
        cout << "2. Film Hollywood (Rp 45.000)\n";
        cout << "3. Film 3D/IMAX (Rp 55.000)\n";
        cout << "*Weekend +Rp 15.000/tiket\n";

        do
        {
            cout << "Pilih kode film (1-3): ";
            cin >> kodeFilm;
        } while (kodeFilm < 1 || kodeFilm > 3);

        cout << "Masukkan jumlah tiket: ";
        cin >> jumlahTiket;

        hargaSatuan = hitungHargaTiket(kodeFilm, tipeHari);
        int subtotalItem = hargaSatuan * jumlahTiket;

        cout << "Subtotal film ke-" << i << ": Rp " << subtotalItem << endl;

        // Menambahkan ke total keranjang
        akumulasiJumlahTiket = akumulasiJumlahTiket + jumlahTiket;
        akumulasiSubtotalTiket = akumulasiSubtotalTiket + subtotalItem;
    }

    // 6. Peningkatan: Penawaran Menu Tambahan (Add-on)
    cout << "\n--- Tambahan Paket Snack ---\n";
    cout << "0. Tidak pesan snack\n";
    cout << "1. Paket Single (Popcorn + Soda) - Rp 25.000\n";
    cout << "2. Paket Couple (2 Popcorn + 2 Soda) - Rp 40.000\n";
    cout << "Pilih kode snack (0-2): ";
    cin >> kodeSnack;

    if (kodeSnack == 1 || kodeSnack == 2)
    {
        cout << "Masukkan jumlah paket snack: ";
        cin >> jumlahSnack;
        subtotalSnack = hitungHargaSnack(kodeSnack, jumlahSnack);
    }

    // Hitung total keseluruhan
    int totalAkhir = hitungTotalAkhir(akumulasiSubtotalTiket, subtotalSnack, akumulasiJumlahTiket);

    cout << "\n=========================================";
    cout << "\nTotal Tagihan (Termasuk Pajak 10%): Rp " << totalAkhir;

    // Validasi pembayaran (pola tetap sama dengan kuis)
    do
    {
        cout << "\nMasukkan uang yang dibayarkan: Rp ";
        cin >> uangBayar;

        if (uangBayar < totalAkhir)
        {
            kurang = totalAkhir - uangBayar;
            cout << "Error: Uang tidak cukup! Kurang Rp " << kurang << ". Silahkan masukkan ulang.";
        }
    } while (uangBayar < totalAkhir);

    kembalian = uangBayar - totalAkhir;

    cetakStrukLengkap(akumulasiJumlahTiket, akumulasiSubtotalTiket, subtotalSnack, totalAkhir, uangBayar, kembalian);

    return 0;
}