#ifndef TRANSAKSI_H
#define TRANSAKSI_H
#define HARI_MINGGU 7
#include "config.h"

struct ItemStruk {
    int indexBarang;
    int jumlah;
    int subtotal;
};

void transaksi_penjualan(struct Barang list_barang[], int jumlah_barang, int penjualan[][HARI_MINGGU], char *file_riwayat);
int cari_indeks_barang(struct Barang list_barang[], int jumlah_barang, const char *kode);
int ambil_id_transaksi_baru(const char *nama_file);
int simpan_baris_riwayat(const char *nama_file, struct Transaksi trx);
void cetak_struk(int id_trx, int hari, struct Barang list_barang[], struct ItemStruk keranjang[], int jml_item, int total, int bayar);

#endif
