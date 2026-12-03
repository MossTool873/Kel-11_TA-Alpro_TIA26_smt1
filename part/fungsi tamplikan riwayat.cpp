#include <iostream>
#include <iomanip>
#include "systemFunction.cpp"
using namespace std;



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
    ratarataPemasukan = jumlahPemasukan > 0 ? totalPemasukan /
jumlahPemasukan : 0;
    ratarataPengeluaran = jumlahPengeluaran > 0 ? totalPengeluaran /
jumlahPengeluaran : 0;
    cout << "===== Laporan =====" << endl;
    cout << "Jumlah Pemasukan : " << jumlahPemasukan << " x" << endl;
    cout << "Total Pemasukan : Rp." << totalPemasukan << endl;
    cout << "Pemasukan Terbesar : Rp." << pemasukanTerbesar << endl;
    cout << "Pemasukan Terkecil : Rp." << pemasukanTerkecil << endl;
    cout << "Rata-rata Pemasukan : Rp." << ratarataPemasukan << endl;
    cout << endl;
    cout << "Jumlah Pengeluaran : " << jumlahPengeluaran << " x"<<
endl;
    cout << "Total Pengeluaran : Rp." << totalPengeluaran << endl;
    cout << "Pengeluaran Terbesar : Rp." << pengeluaranTerbesar << endl;
    cout << "Pengeluaran Terkecil : Rp." << pengeluaranTerkecil << endl;
    cout << "Rata-rata Pengeluaran : Rp." << ratarataPengeluaran << endl;
    cout << endl;

    do
    {
    cout << "===== Riwayat =====" << endl;
        cout << setw(23) << "Jumlah" << " | " << setw(12) << "Kategori" <<
" | " << setw(23) << "Saldo" << " | " << "Waktu" << endl;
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