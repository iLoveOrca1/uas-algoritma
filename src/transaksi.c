#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "input.h"
#include "transaksi.h"
#include "file.h"
#include "ui.h"



/* Cari indeks barang berdasarkan kode (case-insensitive) */
int cari_indeks_barang(struct Barang list_barang[], int jumlah_barang, const char *kode) {
    for (int i = 0; i < jumlah_barang; i++) {
        int j = 0, sama = 1;
        while (list_barang[i].kode[j] || kode[j]) {
            if (tolower((unsigned char)list_barang[i].kode[j]) != tolower((unsigned char)kode[j])) {
                sama = 0;
                break;
            }
            j++;
        }
        if (sama) return i;
    }
    return -1;
}

/* Ambil ID transaksi terakhir + 1 dari riwayat_transaksi.txt */
int ambil_id_transaksi_baru(const char *nama_file) {
    FILE *fp = fopen(nama_file, "r");
    if (fp == NULL) return 1;

    int id_akhir = 0, id_baca = 0;
    char baris[128];
    while (fgets(baris, sizeof(baris), fp)) {
        if (sscanf(baris, "%d;", &id_baca) == 1 && id_baca > id_akhir) {
            id_akhir = id_baca;
        }
    }
    fclose(fp);
    return id_akhir + 1;
}

/* Cetak struk pembayaran di layar */
void cetak_struk(int id_trx, int hari, struct Barang list_barang[], struct ItemStruk keranjang[], int jml_item, int total, int bayar) {
    const char *nama_hari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    printf("\n========================================================\n");
    printf("               TOKO SEJAHTERA - STRUK #%d\n", id_trx);
    printf(" Hari ke-%d (%s)\n", hari, nama_hari[hari - 1]);
    printf("--------------------------------------------------------\n");
    printf(" %-6s %-18s %8s %5s %12s\n", "Kode", "Nama", "Harga", "Jml", "Subtotal");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < jml_item; i++) {
        struct Barang b = list_barang[keranjang[i].indexBarang];
        printf(" %-6s %-18.18s %8d %5d %12d\n", b.kode, b.nama, b.harga, keranjang[i].jumlah, keranjang[i].subtotal);
    }
    printf("--------------------------------------------------------\n");
    printf(" TOTAL BELANJA                           Rp %10d\n", total);
    printf(" UANG BAYAR                              Rp %10d\n", bayar);
    printf(" KEMBALIAN                               Rp %10d\n", bayar - total);
    printf("========================================================\n");
}

/* Input item belanja ke keranjang, mengembalikan jumlah jenis barang di keranjang */
static int isi_keranjang(struct Barang list_barang[], int jumlah_barang, struct ItemStruk keranjang[], int *total) {
    int jml_item = 0;
    *total = 0;

    do {
        char kode[16];
        int c;
        printf("\nMasukkan kode barang: ");
        if (!fgets(kode, sizeof(kode), stdin)) break;
        if (!strchr(kode, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
        kode[strcspn(kode, "\r\n")] = '\0';

        int idx = cari_indeks_barang(list_barang, jumlah_barang, kode);
        if (idx == -1) {
            printf("[!] Kode barang '%s' tidak ditemukan!\n", kode);
            continue;
        }

        /* Cek apakah barang sudah ada di keranjang untuk hitung sisa stok efektif */
        int pos = -1, di_keranjang = 0;
        for (int i = 0; i < jml_item; i++) {
            if (keranjang[i].indexBarang == idx) {
                pos = i;
                di_keranjang = keranjang[i].jumlah;
                break;
            }
        }

        int sisa_stok = list_barang[idx].stok - di_keranjang;
        printf("Barang: %s | Harga: Rp %d | Stok: %d\n", list_barang[idx].nama, list_barang[idx].harga, sisa_stok);

        int qty = input_angka("Masukkan jumlah beli: ");
        if (qty <= 0 || qty > sisa_stok) {
            printf("[!] Stok tidak cukup atau jumlah tidak valid! Barang tidak diproses.\n");
        } else {
            int sub = qty * list_barang[idx].harga;
            if (pos != -1) {
                keranjang[pos].jumlah += qty;
                keranjang[pos].subtotal += sub;
            } else {
                keranjang[jml_item] = (struct ItemStruk){idx, qty, sub};
                jml_item++;
            }
            *total += sub;
            printf("[+] %s x%d masuk keranjang (Subtotal: Rp %d)\n", list_barang[idx].nama, qty, sub);
        }
    } while (input_ya_tidak("Tambah barang lagi? (y/n): ") == 1);

    return jml_item;
}

/* Fungsi utama Modul B: Transaksi Penjualan */
void transaksi_penjualan(struct Barang list_barang[], int jumlah_barang, int penjualan[][HARI_MINGGU], char *file_riwayat) {
    if (jumlah_barang <= 0) {
        printf("[!] Data barang masih kosong!\n");
        return;
    }

    int hari;
    int isHariSesuai;
    printf("\n==== Transaksi ====\n");

    do {
        hari = input_angka("Masukkan hari transaksi (1-7): ");
        isHariSesuai = hari < 1 || hari > HARI_MINGGU;
        if (isHariSesuai) printf("[!] Hari harus antara 1 sampai 7!\n");
    } while (isHariSesuai);

    view_barang(18, list_barang, jumlah_barang);

    struct ItemStruk keranjang[MAX_BARANG];
    int total = 0;
    int jml_item = isi_keranjang(list_barang, jumlah_barang, keranjang, &total);
    if (jml_item == 0) {
        printf("[!] Tidak ada barang diproses. Transaksi batal.\n");
        return;
    }

    printf("\nTotal Belanja: Rp %d\n", total);
    int bayar;
    do {
        bayar = input_angka("Masukkan uang bayar (Rp): ");
        if (bayar < total) printf("[!] Uang kurang Rp %d!\n", total - bayar);
    } while (bayar < total);

    int id_trx = ambil_id_transaksi_baru(file_riwayat);
    for (int i = 0; i < jml_item; i++) {
        int idx = keranjang[i].indexBarang;
        list_barang[idx].stok -= keranjang[i].jumlah;
        penjualan[idx][hari - 1] += keranjang[i].jumlah;

        struct Transaksi trx = {
            id_trx, 
            "", 
            keranjang[i].jumlah, 
            keranjang[i].subtotal, 
            hari
        };

        strcpy(trx.kodeBarang, list_barang[idx].kode);
        simpan_riwayat(FILE_RIWAYAT, trx);
    }
    
    cetak_struk(id_trx, hari, list_barang, keranjang, jml_item, total, bayar);
}
