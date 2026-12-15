#include <stdio.h>
#include <stdlib.h>
#include "config.h"

int loader_barang(struct Barang list_barang[], int max_barang, char *nama_file, int *jumlah_barang) 
{
        FILE *pFile_handle = fopen(nama_file, "r"); 
        if (pFile_handle == NULL) {
                return 1;
        }

        if (fscanf(pFile_handle, "%d\n", jumlah_barang) < 1) {
                fclose(pFile_handle);
                *jumlah_barang = 0;
                return 1;
        }

        if (*jumlah_barang > max_barang) {
                *jumlah_barang = max_barang; // Prevent buffer overflow
        }

        for (int i = 0; i < *jumlah_barang; i++) {
                fscanf(
                        pFile_handle, 
                        "%9[^;];%39[^;];%d;%d\n",
                        list_barang[i].kode,
                        list_barang[i].nama,
                        &list_barang[i].harga,
                        &list_barang[i].stok
                );
        }

        fclose(pFile_handle);
        return 0;
}


int loader_penjualan(int penjualan[][7], int max_barang, char *nama_file, int *jumlah_barang) 
{
        FILE *pFile_handle = fopen(nama_file, "r"); 
        if (pFile_handle == NULL) {
                *jumlah_barang = 0;
                return 1;
        }


        if (fscanf(pFile_handle, "%d", jumlah_barang) < 1) {
                fclose(pFile_handle);
                *jumlah_barang = 0;
                return 1;
        }


        if (*jumlah_barang > max_barang) {
                *jumlah_barang = max_barang; // Prevent buffer overflow
        }

        for (int i = 0; i < *jumlah_barang; i++) {
                for (int j = 0; j < 7; j++) {
                        if (fscanf(pFile_handle, "%d", &penjualan[i][j]) < 1) {
                                fclose(pFile_handle);
                                *jumlah_barang = i;
                                return 1;
                        }
                }
        }

        fclose(pFile_handle);
        return 0;
}


int simpan_barang(struct Barang list_barang[], int jumlah_barang, char *nama_file) 
{
        FILE *pFile_handle = fopen(nama_file, "w");

        // Cek bila error membuka file
        if (pFile_handle == NULL) {
                printf("Barang masih kosong. . . .");
                return 1;
        }

        fprintf(pFile_handle, "%d\n", jumlah_barang);

        for (int i = 0; i < jumlah_barang; i++) {
                fprintf(pFile_handle,
                        "%s;%s;%d;%d\n", 
                        list_barang[i].kode,
                        list_barang[i].nama,
                        list_barang[i].harga,
                        list_barang[i].stok
                );
        }
        fclose(pFile_handle);
        printf("Barang berhasil disimpan. . .\n");
        return 0;
}


int simpan_riwayat(const char *nama_file, struct Transaksi trx) 
{
        FILE *pFile_handle = fopen(nama_file, "a");
        if (pFile_handle == NULL) {
                printf("[!] Gagal membuka file %s!\n", nama_file);
                return 0;
        }

        fprintf(
                pFile_handle, 
                "%d;%s;%d;%d;%d\n", 
                trx.idTransaksi, 
                trx.kodeBarang, 
                trx.jumlah, 
                trx.total, 
                trx.hari
        );

        fclose(pFile_handle);

        printf("Riwayat berhasil disimpan. . .\n");
        return 0;
}


int simpan_penjualan(int penjualan[MAX_BARANG][7], int *jumlah_barang, char *nama_file) 
{
        FILE *pFile_handle = fopen(nama_file, "w");
        if (pFile_handle == NULL) {
                printf("[!] Gagal membuka file %s!\n", nama_file);
                return -1;
        }

        int deref = (*jumlah_barang);
        fprintf(pFile_handle, "%d\n", deref);

        for (int i = 0; i < deref; i++) {
                for (int j = 0; j < 7; j++) {
                        fprintf(pFile_handle, "%d ", penjualan[i][j]);
                }
                fprintf(pFile_handle, "\n");
        }

        fclose(pFile_handle);
        printf("Penjualan berhasil disimpan. . .\n");
        return 0;
}
