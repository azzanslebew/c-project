#include <iostream>
using namespace std;

int hitungHargaTiket(int tipeHari, int jenisTiket)
{
    if (tipeHari == 1) // Weekday
    {
        if (jenisTiket == 1)
        {
            return 35000; // Reguler
        }
        else if (jenisTiket == 2)
        {
            return 50000; // VIP
        }
        else
        {
            return 70000; // Premiere
        }
    }
    else // Weekend
    {
        if (jenisTiket == 1)
        {
            return 50000; // Reguler
        }
        else if (jenisTiket == 2)
        {
            return 65000; // VIP
        }
        else
        {
            return 85000; // Premiere
        }
    }
}

// Fungsi baru: Menentukan persentase diskon dinamis seperti logika kode C
float hitungPersentaseDiskon(int statusMember, int jumlahTiket, int tipeHari)
{
    if (statusMember == 1) // Member
    {
        if (jumlahTiket >= 4 && tipeHari == 1)
        {
            return 0.15; // Diskon 15% (Member + beli >= 4 di Weekday)
        }
        else
        {
            return 0.10; // Diskon 10% (Member reguler)
        }
    }
    else // Bukan Member
    {
        if (jumlahTiket >= 4 && tipeHari == 1)
        {
            return 0.05; // Diskon 5% (Non-member beli >= 4 di Weekday)
        }
        else
        {
            return 0; // Tanpa diskon (0%)
        }
    }
}

// Fungsi hitungTotal menggunakan biaya dasar dan nominal diskon
int hitungTotal(int biayaDasar, int diskon)
{
    return biayaDasar - diskon;
}

void cetakStrukTiket(int jenisTiket, int jumlah, int biayaDasar, float persentase, int diskon, int total, int bayar, int kembalian)
{
    cout << "\n=============================================";
    cout << "\n               RINCIAN TRANSAKSI             ";
    cout << "\n=============================================";
    cout << "\nJenis Tiket                 : ";
    if (jenisTiket == 1)
    {
        cout << "Reguler";
    }
    else if (jenisTiket == 2)
    {
        cout << "VIP";
    }
    else
    {
        cout << "Premiere";
    }

    cout << "\nJumlah Tiket                : " << jumlah;
    cout << "\n---------------------------------------------";
    cout << "\nBiaya Sebelum Diskon        : Rp " << biayaDasar;
    cout << "\nDiskon (" << (persentase * 100) << "%)                : Rp " << diskon;
    cout << "\n---------------------------------------------";
    cout << "\nTotal Biaya Setelah Diskon  : Rp " << total;
    cout << "\nUang Dibayarkan             : Rp " << bayar;
    cout << "\nUang Kembalian              : Rp " << kembalian;
    cout << "\n=============================================";
    cout << "\nSelamat Menonton di CinePass!";
    cout << "\n=============================================";
}

int main()
{
    int tipeHari, jenisTiket, statusMember, hargaSatuan, jumlahTiket;
    int biayaDasar, diskon, totalBiaya, uangBayar, kurang, kembalian;
    float persentase;
    char ulang;

    do
    {
        cout << "\n--- TIKET BIOSKOP CINEPASS ---\n";

        cout << "Pilih hari penayangan (1. Weekday / 2. Weekend): ";
        cin >> tipeHari;

        cout << "Pilih jenis tiket (1. Reguler / 2. VIP / 3. Premiere): ";
        cin >> jenisTiket;

        hargaSatuan = hitungHargaTiket(tipeHari, jenisTiket);

        cout << "Masukkan jumlah tiket: ";
        cin >> jumlahTiket;

        cout << "Status Member (1=Ya, 0=Tidak): ";
        cin >> statusMember;

        // Perhitungan biaya dasar, persentase, nominal diskon, dan total akhir
        biayaDasar = hargaSatuan * jumlahTiket;
        persentase = hitungPersentaseDiskon(statusMember, jumlahTiket, tipeHari);
        diskon = persentase * biayaDasar;
        totalBiaya = hitungTotal(biayaDasar, diskon);

        cout << "\nHarga tiket satuan   : Rp " << hargaSatuan;
        cout << "\nBiaya sebelum diskon : Rp " << biayaDasar;
        cout << "\nDiskon (" << (persentase * 100) << "%)         : Rp " << diskon;
        cout << "\nTotal biaya akhir    : Rp " << totalBiaya;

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

        cetakStrukTiket(jenisTiket, jumlahTiket, biayaDasar, persentase, diskon, totalBiaya, uangBayar, kembalian);

        cout << "\n\nApakah ingin melakukan transaksi lagi? (y/n): ";
        cin >> ulang;

    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nTerima kasih telah menggunakan sistem CinePass!\n";

    return 0;
}