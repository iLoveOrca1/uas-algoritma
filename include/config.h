#ifndef CONFIG_H
#define CONFIG_H

#define JUMLAH_HARI 7
#define BATAS_STOK_MENIPIS 5
#define MAX_BARANG 20

#define MAX_HARGA 1000000
#define MAX_STOK 1000

#define FILE_LAPORAN_MINGGUAN "laporan_mingguan.txt"
#define FILE_RIWAYAT "riwayat_transaksi.txt"
#define FILE_BARANG "barang.txt"
#define FILE_PENJUALAN "penjualan.txt"


struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari;      /* 1 sampai 7 */
};

#endif