#include <stdio.h>
#include <string.h>
#include "barang.h"
#include "input.h"

/* ================= MANAJEMEN BARANG ================= */

/* Mencari barang berdasarkan kode.
   Hasil: index barang, atau -1 jika tidak ada. */
int cari_index_barang(const struct Barang barang[], int jumlah_barang, const char kode[])
{
    int i;

    for (i = 0; i < jumlah_barang; i++) {
        if (strcmp(barang[i].kode, kode) == 0) {
            return i;
        }
    }
    return -1;
}

/* Mencetak garis pembatas tabel. */
void cetak_garis(void)
{
    printf("+-----------+-----------------------------------------+------------+-------+\n");
}

/* Mencetak judul kolom tabel. */
void cetak_kepala_tabel(void)
{
    cetak_garis();
    printf("| %-9s | %-39s | %10s | %5s |\n", "Kode", "Nama Barang", "Harga", "Stok");
    cetak_garis();
}

/* Mencetak satu baris data barang. */
void cetak_baris_barang(struct Barang b)
{
    printf("| %-9s | %-39s | %10d | %5d |\n", b.kode, b.nama, b.harga, b.stok);
}

/* Menambah barang baru ke akhir array. */
void tambah_barang(struct Barang barang[], int *jumlah_barang)
{
    struct Barang baru;

    printf("\n--- Tambah Barang ---\n");

    if (*jumlah_barang >= MAX_BARANG) {
        printf("Data penuh (maksimal %d barang).\n", MAX_BARANG);
        return;
    }

    input_kode("Kode barang : ", baru.kode, (int)sizeof(baru.kode));
    if (cari_index_barang(barang, *jumlah_barang, baru.kode) != -1) {
        printf("Kode %s sudah dipakai.\n", baru.kode);
        return;
    }

    input_teks("Nama barang : ", baru.nama, (int)sizeof(baru.nama));
    baru.harga = input_l_angka("Harga       : ", 0, MAX_HARGA);
    baru.stok = input_l_angka("Stok        : ", 0, MAX_STOK);

    barang[*jumlah_barang] = baru;
    (*jumlah_barang)++;
    printf("Barang berhasil ditambahkan.\n");
}

/* Menampilkan semua barang dalam bentuk tabel. */
void tampilkan_barang(const struct Barang barang[], int jumlah_barang)
{
    int i;

    printf("\n--- Daftar Barang ---\n");

    if (jumlah_barang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    cetak_kepala_tabel();
    for (i = 0; i < jumlah_barang; i++) {
        cetak_baris_barang(barang[i]);
    }
    cetak_garis();
}

/* Mencari lalu menampilkan satu barang. */
void cari_barang(const struct Barang barang[], int jumlah_barang)
{
    char kode[10];
    int index;

    printf("\n--- Cari Barang ---\n");

    if (jumlah_barang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    input_kode("Kode barang : ", kode, (int)sizeof(kode));
    index = cari_index_barang(barang, jumlah_barang, kode);

    if (index == -1) {
        printf("Barang dengan kode %s tidak ditemukan.\n", kode);
        return;
    }

    cetak_kepala_tabel();
    cetak_baris_barang(barang[index]);
    cetak_garis();
}

/* Mengubah harga atau stok barang. */
void ubah_barang(struct Barang barang[], int jumlah_barang)
{
    char kode[10];
    int index, pilihan, nilai_baru;

    printf("\n--- Ubah Harga / Stok ---\n");

    if (jumlah_barang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    input_kode("Kode barang : ", kode, (int)sizeof(kode));
    index = cari_index_barang(barang, jumlah_barang, kode);

    if (index == -1) {
        printf("Barang dengan kode %s tidak ditemukan.\n", kode);
        return;
    }

    cetak_kepala_tabel();
    cetak_baris_barang(barang[index]);
    cetak_garis();

    printf("1. Ubah harga\n2. Ubah stok\n0. Batal\n");
    pilihan = input_l_angka("Pilihan : ", 0, 2);

    if (pilihan == 0) {
        printf("Perubahan dibatalkan.\n");
        return;
    }

    if (pilihan == 1) {
        nilai_baru = input_l_angka("Harga baru : ", 0, MAX_HARGA);
    } else {
        nilai_baru = input_l_angka("Stok baru : ", 0, MAX_STOK);
    }

    if (!input_ya_tidak("Buat perubahan? (y/n) : ")) {
        printf("Perubahan dibatalkan.\n");
        return;
    }

    if (pilihan == 1) {
        barang[index].harga = nilai_baru;
    } else {
        barang[index].stok = nilai_baru;
    }
    printf("Data berhasil diubah.\n");
}

/* Submenu Kelola Barang. */
void menu_kelola_barang(struct Barang barang[], int *jumlah_barang)
{
    int pilihan;

    do {
        printf("\n===== KELOLA BARANG =====\n");
        printf("1. Tambah barang\n");
        printf("2. Tampilkan semua barang\n");
        printf("3. Cari barang\n");
        printf("4. Ubah harga / stok\n");
        printf("0. Kembali\n");
        pilihan = input_l_angka("Pilihan : ", 0, 4);

        switch (pilihan) {
        case 1:
            tambah_barang(barang, jumlah_barang);
            break;
        case 2:
            tampilkan_barang(barang, *jumlah_barang);
            break;
        case 3:
            cari_barang(barang, *jumlah_barang);
            break;
        case 4:
            ubah_barang(barang, *jumlah_barang);
            break;
        }
    } while (pilihan != 0);
}