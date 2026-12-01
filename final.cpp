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

// Tambah Pemasukan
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

// Riwayat
void TampilkanLaporanRiwayat(Riwayat *riwayat, int banyakRiwayat)
{
    int pilihan = 1;

    float jumlahPemasukan = 0;
    float totalPemasukan = 0;
    float pemasukanTerbesar = 0;
    float pemasukanTerkecil = 0;
    float ratarataPemasukan = 0;
    
    float jumlahPengeluaran = 0;
    float totalPengeluaran = 0;
    float pengeluaranTerbesar = 0;
    float pengeluaranTerkecil = 0;
    float ratarataPengeluaran = 0;

    for (int i = 0; i < banyakRiwayat; i++)
    {
        if (riwayat[i].kategori == PEMASUKAN)
        {
            jumlahPemasukan++;
            totalPemasukan += riwayat[i].jumlah;
            if (riwayat[i].jumlah > pemasukanTerbesar)
                pemasukanTerbesar = riwayat[i].jumlah;
            if (jumlahPemasukan == 1)
                pemasukanTerkecil = riwayat[i].jumlah;
            if (riwayat[i].jumlah < pemasukanTerkecil)
                pemasukanTerkecil = riwayat[i].jumlah;
        }
        else
        {
            jumlahPengeluaran++;
            totalPengeluaran += riwayat[i].jumlah;
            if (riwayat[i].jumlah > pengeluaranTerbesar)
                pengeluaranTerbesar = riwayat[i].jumlah;
            if (jumlahPengeluaran == 1)
                pengeluaranTerkecil = riwayat[i].jumlah;
            if (riwayat[i].jumlah < pengeluaranTerkecil)
                pengeluaranTerkecil = riwayat[i].jumlah;
        }
    }
    ratarataPemasukan = jumlahPemasukan > 0 ? totalPemasukan / jumlahPemasukan : 0;
    ratarataPengeluaran = jumlahPengeluaran > 0 ? totalPengeluaran / jumlahPengeluaran : 0;
    cout << "===== Laporan =====" << endl;
    cout << "Jumlah Pemasukan      : " << jumlahPemasukan << " x" << endl;
    cout << "Total Pemasukan       : Rp." << totalPemasukan << endl;
    cout << "Pemasukan Terbesar    : Rp." << pemasukanTerbesar << endl;
    cout << "Pemasukan Terkecil    : Rp." << pemasukanTerkecil << endl;
    cout << "Rata-rata Pemasukan   : Rp." << ratarataPemasukan << endl;
    cout << endl;
    cout << "Jumlah Pengeluaran    : " << jumlahPengeluaran << " x"<< endl;
    cout << "Total Pengeluaran     : Rp." << totalPengeluaran << endl;
    cout << "Pengeluaran Terbesar  : Rp." << pengeluaranTerbesar << endl;
    cout << "Pengeluaran Terkecil  : Rp." << pengeluaranTerkecil << endl;
    cout << "Rata-rata Pengeluaran : Rp." << ratarataPengeluaran << endl;
    cout << endl;

    do
    {
    cout << "===== Riwayat =====" << endl;
        cout << setw(23) << "Jumlah" << " | " << setw(12) << "Kategori" << " | " << setw(23) << "Saldo" << " | " << "Waktu" << endl;
        for (int i = 0; i < banyakRiwayat; i++)
        {
            if(pilihan == 2 && riwayat[i].kategori != PEMASUKAN) continue;
            if(pilihan == 3 && riwayat[i].kategori == PEMASUKAN) continue;
            cout << "Rp." << setw(20) << riwayat[i].jumlah << " | "
                 << setw(12) << KategoriText(riwayat[i].kategori) << " | "
                 << setw(23) << riwayat[i].saldo << " | "
                 << riwayat[i].waktu.hari << "-"
                 << riwayat[i].waktu.bulan << "-"
                 << riwayat[i].waktu.tahun << " "
                 << riwayat[i].waktu.jam << ":"
                 << riwayat[i].waktu.menit << ":"
                 << riwayat[i].waktu.detik << endl;
        }
        cout << "1.Tampilkan Semua" << endl;
        cout << "2.hanya Tampilkan Pemasukan" << endl;
        cout << "3.hanya Tampilkan Pengeluaran" << endl;
        cout << "4.Kembali" << endl;
        cout << "Pilihan : ";
        cin >> pilihan;
        cout << endl;
    } while (pilihan >= 1 && pilihan <= 3);
    cout << endl;
}


int main()
{
    int pilihanMenu;
    Kategori kategori;

    float saldo = 0;
    int banyakRiwayat = 0;
    Riwayat *riwayat = new Riwayat[banyakRiwayat];

    cout << left << fixed << setprecision(2);

    while (true)
    {
        // Menu
        cout << "Saldo saat ini : Rp." << saldo << endl;
        cout << "===== PILIH MENU ======" << endl;
        cout << "1. Tambah Pemasukan" << endl;
        cout << "2. Tambah Pengeluaran" << endl;
        cout << "3. Tampilkan Laporan & Riwayat" << endl;
        cout << "Pilih Menu : ";
        cin >> pilihanMenu;
        cout << endl;

        switch (pilihanMenu)
        {
        case 1:
            TambahRiwayat(saldo, riwayat, banyakRiwayat, true);
            break;
        case 2:
            TambahRiwayat(saldo, riwayat, banyakRiwayat, false);
            break;
        case 3:
            TampilkanLaporanRiwayat(riwayat, banyakRiwayat);
            break;

        default:
            break;
        }
    }
}