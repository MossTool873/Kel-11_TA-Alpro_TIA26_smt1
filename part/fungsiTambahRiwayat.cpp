```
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
