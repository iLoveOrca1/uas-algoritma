#ifndef FILE_H
#define FILE_H

#include "config.h"

int simpan_barang(struct Barang list_barang[], int jumlah_barang, char *nama_file);
int loader_barang(struct Barang list_barang[], int max_barang, char *nama_file, int *jumlah_barang);
int simpan_riwayat(const char *nama_file, struct Transaksi trx);
int simpan_penjualan(int penjualan[MAX_BARANG][7], int *jumlah_barang, char *nama_file);
int loader_penjualan(int penjualan[][7], int max_barang, char *nama_file, int *jumlah_barang) ;

#endif