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