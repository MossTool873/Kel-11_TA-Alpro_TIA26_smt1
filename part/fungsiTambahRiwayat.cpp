#include <iostream>
#include <iomanip>
using namespace std;

enum Kategori
{
    PEMASUKAN,
    KONSUMSI,
    TRANSPORTASI,
    HIBURAN,
    LAINLAIN
};

string KategoriText(Kategori kategori)
{
    switch (kategori)
    {
    case KONSUMSI:
        return "Konsumsi";
        break;
    case PEMASUKAN:
        return "Pemasukan";
        break;
    case TRANSPORTASI:
        return "Transportasi";
        break;
    case HIBURAN:
        return "Hiburan";
        break;
    case LAINLAIN:
        return "Lain-lain";
        break;
    default:
        return "";
        break;
    }
}

struct Waktu
{
    int tahun;
    int bulan;
    int hari;
    int jam;
    int menit;
    int detik;
};

Waktu WaktuSekarang()
{
    time_t waktu = time(nullptr);
    tm *localTime = localtime(&waktu);
    Waktu waktuSekarang = {
        .tahun = localTime->tm_year + 1900,
        .bulan = localTime->tm_mon + 1,
        .hari = localTime->tm_mday,
        .jam = localTime->tm_hour,
        .menit = localTime->tm_min,
        .detik = localTime->tm_sec,
    };
    return waktuSekarang;
}

struct Riwayat
{
    float jumlah;
    Kategori kategori;
    Waktu waktu;
    float saldo;
};

template <typename T>
void TambahUkuranArray(T *&arr, int size, T newValue)
{
    T *temp = new T[size + 1];
    for (int i = 0; i < size; i++)
    {
        temp[i] = arr[i];
    }
    temp[size] = newValue;

    delete[] arr;
    arr = new T[size + 1];
    for (int i = 0; i < size + 1; i++)
    {
        arr[i] = temp[i];
    }
    delete[] temp;
}

void TambahRiwayat(float &saldo, Riwayat *&riwayat, int &banyakRiwayat, bool isPemasukan)
{
    float jumlah;
    int pilihanKategori = 0;
    Kategori kategori = PEMASUKAN;

    if (!isPemasukan)
    {
        cout << "===== Tambahkan Pengeluaran =====" << endl;
        cout << "Masukkan Jumlah Pengeluaran : ";
        cin >> jumlah;
        if (saldo - jumlah < 0)
        {
            cout << "Pengeluaran Melebihi Saldo!!" << endl;
            cout << endl;
            return;
        }
        cout << "= Daftar Kategori =" << endl;   
        cout << "1.Konsumsi" << endl;
        cout << "2.Transportasi" << endl;
        cout << "3.Hiburan" << endl;
        cout << "etc.Lain-lain" << endl;
        cout << "Masukkan Kategori : ";
        cin >> pilihanKategori;
        switch (pilihanKategori)
        {
        case 1:
            kategori = KONSUMSI;
            break;
        case 2:
            kategori = TRANSPORTASI;
            break;
        case 3:
            kategori = HIBURAN;
            break;
        default:
            kategori = LAINLAIN;
            break;
        }
    }
    else
    {
        cout << "===== Tambahkan Pemasukan =====" << endl;
        cout << "Masukkan Jumlah Pemasukan : ";
        cin >> jumlah;
    }

    Riwayat riwayatBaru = {
        .jumlah = jumlah,
        .kategori = kategori,
        .waktu = WaktuSekarang()};

    if (isPemasukan)
    {
        saldo += jumlah;
        riwayatBaru.saldo = saldo;
        TambahUkuranArray<Riwayat>(riwayat, banyakRiwayat, riwayatBaru);
        banyakRiwayat++;
    }
    else
    {
            saldo -= jumlah;
            riwayatBaru.saldo = saldo;
            TambahUkuranArray<Riwayat>(riwayat, banyakRiwayat, riwayatBaru);
            banyakRiwayat++;
    }
    cout << endl;
}
```
