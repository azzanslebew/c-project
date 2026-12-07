#include <iostream>
using namespace std;

// 1. Peningkatan: Harga ditentukan oleh DUA kondisi (Hari + Kategori Studio)
int hitungHargaTiket(int tipeHari, int kategoriStudio)
{
    int hargaDasar = 0;

    if (tipeHari == 1) // Weekday
    {
        if (kategoriStudio == 1)
            hargaDasar = 35000; // Reguler
        else if (kategoriStudio == 2)
            hargaDasar = 50000; // VIP
        else
            hargaDasar = 65000; // IMAX
    }
    else // Weekend
    {
        if (kategoriStudio == 1)
            hargaDasar = 50000; // Reguler
        else if (kategoriStudio == 2)
            hargaDasar = 70000; // VIP
        else
            hargaDasar = 85000; // IMAX
    }

    return hargaDasar;
}

// 2. Peningkatan: Diskon kombinasi (Promo jumlah tiket + Diskon Member)
int hitungTotal(int jumlahTiket, int hargaSatuan, char statusMember)
{
    int totalBiaya = hargaSatuan * jumlahTiket;

    // Promo beli 4 tiket atau lebih
    if (jumlahTiket >= 4)
    {
        totalBiaya = totalBiaya - 15000;
    }

    // Tambahan diskon khusus member (10%)
    if (statusMember == 'y' || statusMember == 'Y')
    {
        int diskonMember = totalBiaya * 10 / 100;
        totalBiaya = totalBiaya - diskonMember;
    }

    return totalBiaya;
}

// 3. Peningkatan: Struk menampilkan rincian lengkap
void cetakStrukTiket(int tipeHari, int kategoriStudio, int jumlah, char member, int total, int bayar, int kembalian)
{
    cout << "\n=========================================";
    cout << "\n         STRUK TIKET CINEPASS            ";
    cout << "\n=========================================";
    cout << "\nHari Penayangan     : " << (tipeHari == 1 ? "Weekday" : "Weekend");

    cout << "\nKategori Studio     : ";
    if (kategoriStudio == 1)
        cout << "Reguler";
    else if (kategoriStudio == 2)
        cout << "VIP";
    else
        cout << "IMAX";

    cout << "\nStatus Member       : " << (member == 'y' || member == 'Y' ? "Ya (Diskon 10%)" : "Tidak");
    cout << "\nJumlah Tiket        : " << jumlah;
    cout << "\nTotal Biaya         : Rp " << total;
    cout << "\nUang Dibayarkan     : Rp " << bayar;
    cout << "\nUang Kembalian      : Rp " << kembalian;
    cout << "\n=========================================";
    cout << "\n     Selamat Menonton di CinePass!       ";
    cout << "\n=========================================\n";
}

int main()
{
    int tipeHari, kategoriStudio, hargaSatuan, jumlahTiket, totalBiaya, uangBayar, kurang, kembalian;
    char statusMember, ulangTransaksi;

    // Variabel rekapitulasi harian (sering muncul di UAS)
    int totalPelanggan = 0;
    int totalTiketTerjual = 0;
    int totalPemasukanHarian = 0;

    // 4. Peningkatan: Perulangan luar untuk melayani transaksi berikutnya
    do
    {
        cout << "\n--- TIKET BIOSKOP CINEPASS ---\n";

        // Validasi input Hari (agar tidak bisa diisi angka selain 1 atau 2)
        do
        {
            cout << "Pilih hari penayangan (1. Weekday / 2. Weekend): ";
            cin >> tipeHari;
            if (tipeHari < 1 || tipeHari > 2)
            {
                cout << "Error: Pilihan hari hanya 1 atau 2!\n";
            }
        } while (tipeHari < 1 || tipeHari > 2);

        // Validasi input Kategori Studio
        do
        {
            cout << "Pilih studio (1. Reguler / 2. VIP / 3. IMAX): ";
            cin >> kategoriStudio;
            if (kategoriStudio < 1 || kategoriStudio > 3)
            {
                cout << "Error: Pilihan studio hanya 1, 2, atau 3!\n";
            }
        } while (kategoriStudio < 1 || kategoriStudio > 3);

        hargaSatuan = hitungHargaTiket(tipeHari, kategoriStudio);
        cout << "Harga tiket satuan: Rp " << hargaSatuan << endl;

        // Validasi jumlah tiket minimal 1
        do
        {
            cout << "Masukkan jumlah tiket: ";
            cin >> jumlahTiket;
            if (jumlahTiket <= 0)
            {
                cout << "Error: Jumlah tiket minimal 1!\n";
            }
        } while (jumlahTiket <= 0);

        cout << "Apakah punya kartu member? (y/n): ";
        cin >> statusMember;

        totalBiaya = hitungTotal(jumlahTiket, hargaSatuan, statusMember);

        cout << "\n--- Rincian Promo ---";
        if (jumlahTiket >= 4)
        {
            cout << "\n[v] Promo Beli 4+ Tiket (Potongan Rp 15000)";
        }
        if (statusMember == 'y' || statusMember == 'Y')
        {
            cout << "\n[v] Diskon Member 10%";
        }
        cout << "\nTotal yang harus dibayar: Rp " << totalBiaya;

        // Validasi pembayaran (sama seperti kuis kemarin)
        do
        {
            cout << "\n\nMasukkan uang yang dibayarkan: Rp ";
            cin >> uangBayar;

            if (uangBayar < totalBiaya)
            {
                kurang = totalBiaya - uangBayar;
                cout << "Error: Uang tidak cukup! Kurang Rp " << kurang << ". Silahkan masukkan ulang.";
            }
        } while (uangBayar < totalBiaya);

        kembalian = uangBayar - totalBiaya;

        cetakStrukTiket(tipeHari, kategoriStudio, jumlahTiket, statusMember, totalBiaya, uangBayar, kembalian);

        // Update rekapitulasi harian
        totalPelanggan++;
        totalTiketTerjual = totalTiketTerjual + jumlahTiket;
        totalPemasukanHarian = totalPemasukanHarian + totalBiaya;

        cout << "\nApakah ingin melayani transaksi berikutnya? (y/n): ";
        cin >> ulangTransaksi;

    } while (ulangTransaksi == 'y' || ulangTransaksi == 'Y');

    // 5. Peningkatan: Laporan penutupan kasir saat program selesai
    cout << "\n=========================================";
    cout << "\n       LAPORAN PENUTUPAN KASIR           ";
    cout << "\n=========================================";
    cout << "\nTotal Pelanggan Dilayani : " << totalPelanggan;
    cout << "\nTotal Tiket Terjual      : " << totalTiketTerjual;
    cout << "\nTotal Pemasukan Hari Ini : Rp " << totalPemasukanHarian;
    cout << "\n=========================================\n";

    return 0;
}