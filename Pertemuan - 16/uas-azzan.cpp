#include <iostream>
#include <iomanip>
using namespace std;

int hitungTotalBayar(int kodeDaya, int nominal)
{
    int biayaAdmin;
    if (kodeDaya == 1)
    {
        biayaAdmin = 2000;
    }
    else if (kodeDaya == 2)
    {
        biayaAdmin = 3000;
    }
    else
    {
        biayaAdmin = 3500;
    }

    int total = nominal + biayaAdmin;

    if (nominal >= 100000)
    {
        return total - 5000;
    }
    else
    {
        return total;
    }
}

double hitungDapatKwh(int kodeDaya, int nominal)
{
    if (kodeDaya == 1)
    {
        return nominal / 1352.0;
    }
    else
    {
        return nominal / 1444.0;
    }
}

void tampilkanMenu()
{
    cout << "=== KASIR PEMBELIAN TOKEN LISTRIK ===\n";
    cout << "Daftar Golongan Daya:\n";
    cout << "1. 900 VA  (Tarif Rp 1.352/kWh | Admin Rp 2.000)\n";
    cout << "2. 1300 VA (Tarif Rp 1.444/kWh | Admin Rp 3.000)\n";
    cout << "1. 2200 VA (Tarif Rp 1.444/kWh | Admin Rp 3.500)\n";
    cout << "Pilihan Nominal: 20000 | 50000 | 100000 | 200000\n\n";
}

void cetakStruk(string idPelanggan, int kodeDaya, int nominal, int total, double kwh, int bayar, int kembalian)
{
    cout << "\n=========================================\n";
    cout << "           STRUK TOKEN LISTRIK          \n";
    cout << "=========================================\n";
    cout << "ID Pelanggan       : " << idPelanggan;
    cout << "\nGolongan Daya      : ";
    if (kodeDaya == 1)
    {
        cout << "900 VA";
    }
    else if (kodeDaya == 2)
    {
        cout << "1300 VA";
    }
    else
    {
        cout << "2200 VA";
    }

    cout << "\nNominal Token      : Rp " << nominal;
    cout << "\nTotal Bayar        : Rp " << total;
    cout << "\nJumlah kWh         : " << kwh << " kWh";
    cout << "\nUang Tunai         : Rp " << bayar;
    cout << "\nKembalian          : Rp " << kembalian;
    cout << "\nNomor Token        : 4412-8890-1123-7765";
    cout << "\n=========================================\n";
}

int main()
{
    string idPelanggan;
    int kodeDaya, nominal, totalTagihan, uangBayar, kembalian, kurang;
    double totalKwh;

    tampilkanMenu();

    cout << "Masukkan ID Pelanggan              : ";
    cin >> idPelanggan;

    cout << "Masukkan kode daya (1-3)           : ";
    cin >> kodeDaya;

    cout << "Masukkan Nominal Pembelian         : ";
    cin >> nominal;

    totalTagihan = hitungTotalBayar(kodeDaya, nominal);
    totalKwh = hitungDapatKwh(kodeDaya, nominal);

    cout << "\n\nTotal Tagihan (Admin & Potongan)   : Rp " << totalTagihan;
    cout << "\nTotal kWh                          : " << fixed << setprecision(2) << totalKwh << " kWh";

    do
    {
        cout << "\n\nMasukkan Uang Tunai: Rp ";
        cin >> uangBayar;

        if (uangBayar < totalTagihan)
        {
            kurang = totalTagihan - uangBayar;
            cout << "[!] Uang Anda kurang Rp " << kurang << ". Silahkan masukkan ulang.";
        }
    } while (uangBayar < totalTagihan);

    kembalian = uangBayar - totalTagihan;

    cetakStruk(idPelanggan, kodeDaya, nominal, totalTagihan, totalKwh, uangBayar, kembalian);

    return 0;
}