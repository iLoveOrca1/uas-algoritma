#ifndef LAPORAN_H
#define LAPORAN_H

#include <stdio.h>
#include "config.h"

/* Forward declaration agar tidak bentrok jika config.h di-include di file lain */
struct Barang;

/* Modul C: Fungsi utama yang dipanggil dari menu utama (case 3) */
void menu_laporan_mingguan(struct Barang list_barang[], int jumlah_barang,
                           int penjualan[][JUMLAH_HARI]);

/* Fungsi-fungsi penyusun laporan (bisa dipakai terpisah bila diperlukan) */
void tampil_matriks_penjualan(FILE *out, struct Barang list_barang[],
                              int jumlah_barang, int penjualan[][JUMLAH_HARI]);
void hitung_pendapatan_mingguan(FILE *out, struct Barang list_barang[],
                                int jumlah_barang, int penjualan[][JUMLAH_HARI]);
void tampil_barang_terlaris(FILE *out, struct Barang list_barang[],
                            int jumlah_barang, int penjualan[][JUMLAH_HARI]);
void tampil_stok_menipis(FILE *out, struct Barang list_barang[],
                         int jumlah_barang);
int ekspor_laporan_mingguan(struct Barang list_barang[], int jumlah_barang,
                            int penjualan[][JUMLAH_HARI],
                            const char *nama_file);

#endif
