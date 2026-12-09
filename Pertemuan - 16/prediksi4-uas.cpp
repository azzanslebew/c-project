#include <iostream>
using namespace std;

// 1. Menentukan tarif dasar per kWh berdasarkan golongan daya & kategori pelanggan
int hitungTarifPerKwh(int golonganDaya, int kategoriPelanggan)
{
    if (kategoriPelanggan == 1) // Rumah Tangga
    {
        if (golonganDaya == 1)
        {
            return 415; // 450 VA (Subsidi)
        }
        else if (golonganDaya == 2)
        {
            return 605; // 900 VA (Subsidi)
        }
        else
        {
            return 1444; // 1300 VA ke atas (Non-Subsidi)
        }
    }
    else // Bisnis / Usaha
    {
        if (golonganDaya == 1)
        {
            return 1114; // Bisnis Kecil
        }
        else if (golonganDaya == 2)
        {
            return 1444; // Bisnis Menengah
        }
        else
        {
            return 1699; // Bisnis Besar
        }
    }
}

// 2. Menentukan persentase diskon / subsidi dinamis
float hitungPersentaseDiskon(int tepatWaktu, float jumlahKwh, int kategoriPelanggan)
{
    if (tepatWaktu == 1) // Bayar sebelum tanggal 20
    {
        if (jumlahKwh < 100 && kategoriPelanggan == 1)
        {
            return 0.15; // Diskon hemat energi 15% (Rumah tangga pemakaian < 100 kWh + tepat waktu)
        }
        else
        {
            return 0.10; // Diskon tepat waktu 10%
        }
    }
    else // Bayar lewat tanggal 20
    {
        if (jumlahKwh < 100 && kategoriPelanggan == 1)
        {
            return 0.05; // Diskon hemat energi 5%
        }
        else
        {
            return 0; // Tidak dapat diskon (0%)
        }
    }
}

// 3. Menghitung total tagihan akhir
int hitungTotal(int biayaDasar, int diskon)
{
    return biayaDasar - diskon;
}

// 4. Mencetak struk rincian tagihan listrik
void cetakStrukListrik(int kategoriPelanggan, int golonganDaya, float jumlahKwh, int biayaDasar, float persentase, int diskon, int total, int bayar, int kembalian)
{
    cout << "\n=============================================";
    cout << "\n          STRUK PEMBAYARAN LISTRIK           ";
    cout << "\n=============================================";
    cout << "\nKategori Pelanggan          : " << (kategoriPelanggan == 1 ? "Rumah Tangga" : "Bisnis");
    cout << "\nGolongan Daya               : ";
    if (golonganDaya == 1)
    {
        cout << "450 VA / Kecil";
    }
    else if (golonganDaya == 2)
    {
        cout << "900 VA / Menengah";
    }
    else
    {
        cout << "1300 VA+ / Besar";
    }

    cout << "\nPemakaian Listrik           : " << jumlahKwh << " kWh";
    cout << "\n---------------------------------------------";
    cout << "\nBiaya Pemakaian Dasar       : Rp " << biayaDasar;
    cout << "\nDiskon / Subsidi (" << (persentase * 100) << "%)      : Rp " << diskon;
    cout << "\n---------------------------------------------";
    cout << "\nTotal Tagihan Akhir         : Rp " << total;
    cout << "\nUang Dibayarkan             : Rp " << bayar;
    cout << "\nUang Kembalian              : Rp " << kembalian;
    cout << "\n=============================================";
    cout << "\n   Terima Kasih Telah Membayar Tepat Waktu!  ";
    cout << "\n=============================================";
}

int main()
{
    int kategoriPelanggan, golonganDaya, tepatWaktu, tarifPerKwh;
    int biayaDasar, diskon, totalTagihan, uangBayar, kurang, kembalian;
    float jumlahKwh, persentase;
    char ulang;

    do
    {
        cout << "\n--- LOKET PEMBAYARAN LISTRIK (kWh) ---\n";

        cout << "Kategori pelanggan (1. Rumah Tangga / 2. Bisnis): ";
        cin >> kategoriPelanggan;

        cout << "Golongan daya (1. 450 VA / 2. 900 VA / 3. 1300 VA+): ";
        cin >> golonganDaya;

        tarifPerKwh = hitungTarifPerKwh(golonganDaya, kategoriPelanggan);

        cout << "Masukkan jumlah pemakaian (kWh): ";
        cin >> jumlahKwh;

        cout << "Bayar tepat waktu sebelum tgl 20? (1=Ya, 0=Tidak): ";
        cin >> tepatWaktu;

        // Perhitungan biaya dasar, persentase diskon, nominal diskon, dan total akhir
        biayaDasar = tarifPerKwh * jumlahKwh;
        persentase = hitungPersentaseDiskon(tepatWaktu, jumlahKwh, kategoriPelanggan);
        diskon = persentase * biayaDasar;
        totalTagihan = hitungTotal(biayaDasar, diskon);

        cout << "\nTarif per kWh        : Rp " << tarifPerKwh;
        cout << "\nBiaya sebelum diskon : Rp " << biayaDasar;
        cout << "\nDiskon (" << (persentase * 100) << "%)         : Rp " << diskon;
        cout << "\nTotal tagihan akhir  : Rp " << totalTagihan;

        do
        {
            cout << "\n\nMasukkan uang yang dibayarkan: Rp ";
            cin >> uangBayar;

            if (uangBayar < totalTagihan)
            {
                kurang = totalTagihan - uangBayar;
                cout << "Error: Uang tidak cukup! Kurang Rp " << kurang << ". Silahkan masukkan ulang.";
            }
        } while (uangBayar < totalTagihan);

        kembalian = uangBayar - totalTagihan;

        cetakStrukListrik(kategoriPelanggan, golonganDaya, jumlahKwh, biayaDasar, persentase, diskon, totalTagihan, uangBayar, kembalian);

        cout << "\n\nApakah ingin memproses tagihan pelanggan lain? (y/n): ";
        cin >> ulang;

    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nLoket ditutup. Terima kasih!\n";

    return 0;
}