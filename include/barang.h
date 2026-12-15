/* Struct, konstanta, dan daftar fungsi Modul A */
#ifndef BARANG_H
#define BARANG_H

#include "config.h"

int cari_index_barang(const struct Barang barang[], int jumlah_barang, const char kode[]);
void tambah_barang(struct Barang barang[], int *jumlah_barang);
void tampilkan_barang(const struct Barang barang[], int jumlah_barang);
void cari_barang(const struct Barang barang[], int jumlah_barang);
void ubah_barang(struct Barang barang[], int jumlah_barang);
void menu_kelola_barang(struct Barang barang[], int *jumlah_barang);

#endif