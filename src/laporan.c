#include <stdio.h>
#include <string.h>
#include "config.h"
#include "laporan.h"

/* Struct bantu internal untuk mengurutkan peringkat barang terlaris (Bonus) */
struct PeringkatItem {
    int indeks;
    int total_unit;
    double total_pendapatan;
};

/* Helper: memformat angka uang menjadi "Rp 1.234.567" */
void format_rupiah(double nilai, char *hasil) {
    char angka[64];
    char terbalik[80];
    int len;
    int i;
    int j = 0;
    int hitung = 0;
    int negatif = 0;

    if (nilai < 0.0) {
        negatif = 1;
        nilai = -nilai;
    }
    sprintf(angka, "%.0f", nilai);
    len = (int)strlen(angka);

    for (i = len - 1; i >= 0; i--) {
        if (hitung > 0 && hitung % 3 == 0) {
            terbalik[j++] = '.';
        }
        terbalik[j++] = angka[i];
        hitung++;
    }
    if (negatif) {
        terbalik[j++] = '-';
    }
    terbalik[j] = '\0';

    strcpy(hasil, "Rp ");
    for (i = 0; i < j; i++) {
        hasil[3 + i] = terbalik[j - 1 - i];
    }
    hasil[3 + j] = '\0';
}

/* Helper: mengubah angka hari 1..7 menjadi nama hari */
const char *nama_hari(int hari) {
    switch (hari) {
        case 1: return "Senin";
        case 2: return "Selasa";
        case 3: return "Rabu";
        case 4: return "Kamis";
        case 5: return "Jumat";
        case 6: return "Sabtu";
        case 7: return "Minggu";
        default: return "-";
    }
}

/* 1. Menampilkan tabel matriks penjualan (barang x hari) beserta total baris & kolom */
void tampil_matriks_penjualan(FILE *out, struct Barang list_barang[],
                              int jumlah_barang, int penjualan[][JUMLAH_HARI]) {
    int i;
    int h;
    int total_per_hari[JUMLAH_HARI];
    int grand_total = 0;

    for (h = 0; h < JUMLAH_HARI; h++) {
        total_per_hari[h] = 0;
    }

    fprintf(out, "\n1. MATRIKS PENJUALAN (UNIT TERJUAL PER HARI)\n");
    fprintf(out, "+----------+----------------------+-----+-----+-----+-----+-----+-----+-----+-------+\n");
    fprintf(out, "| Kode     | Nama Barang          | H1  | H2  | H3  | H4  | H5  | H6  | H7  | Total |\n");
    fprintf(out, "+----------+----------------------+-----+-----+-----+-----+-----+-----+-----+-------+\n");

    for (i = 0; i < jumlah_barang; i++) {
        int total_per_barang = 0;

        fprintf(out, "| %-8s | %-20.20s |",
                list_barang[i].kode,
                list_barang[i].nama);

        /* Penjumlahan per baris (barang) sekaligus akumulasi kolom (hari) */
        for (h = 0; h < JUMLAH_HARI; h++) {
            int unit = penjualan[i][h];
            fprintf(out, " %3d |", unit);
            total_per_barang += unit;
            total_per_hari[h] += unit;
        }
        fprintf(out, " %5d |\n", total_per_barang);
        grand_total += total_per_barang;
    }

    fprintf(out, "+----------+----------------------+-----+-----+-----+-----+-----+-----+-----+-------+\n");
    fprintf(out, "| %-31s |", "TOTAL PER HARI (UNIT)");
    for (h = 0; h < JUMLAH_HARI; h++) {
        fprintf(out, " %3d |", total_per_hari[h]);
    }
    fprintf(out, " %5d |\n", grand_total);
    fprintf(out, "+----------+----------------------+-----+-----+-----+-----+-----+-----+-----+-------+\n");
}

/* 2. Menghitung dan menampilkan pendapatan per hari serta total satu minggu */
void hitung_pendapatan_mingguan(FILE *out, struct Barang list_barang[],
                                int jumlah_barang, int penjualan[][JUMLAH_HARI]) {
    int i;
    int h;
    double total_minggu = 0.0;
    int total_unit_minggu = 0;
    char uang_fmt[32];

    fprintf(out, "\n2. PENDAPATAN PER HARI & SATU MINGGU\n");
    fprintf(out, "+-----+------------+--------------+---------------------+\n");
    fprintf(out, "| No  | Hari       | Unit Terjual | Pendapatan          |\n");
    fprintf(out, "+-----+------------+--------------+---------------------+\n");

    for (h = 0; h < JUMLAH_HARI; h++) {
        int unit_hari = 0;
        double pendapatan_hari = 0.0;

        for (i = 0; i < jumlah_barang; i++) {
            unit_hari += penjualan[i][h];
            pendapatan_hari += (double)penjualan[i][h] * (double)list_barang[i].harga;
        }

        format_rupiah(pendapatan_hari, uang_fmt);
        fprintf(out, "|  %d  | %-10s | %12d | %19s |\n",
                h + 1, nama_hari(h + 1), unit_hari, uang_fmt);

        total_unit_minggu += unit_hari;
        total_minggu += pendapatan_hari;
    }

    fprintf(out, "+-----+------------+--------------+---------------------+\n");
    format_rupiah(total_minggu, uang_fmt);
    fprintf(out, "Total Pendapatan Satu Minggu : %s (%d unit terjual)\n",
            uang_fmt, total_unit_minggu);
}

/* 3. Mencari barang terlaris & mengurutkan Top 3 barang terlaris (Bonus) */
void tampil_barang_terlaris(FILE *out, struct Barang list_barang[],
                            int jumlah_barang, int penjualan[][JUMLAH_HARI]) {
    struct PeringkatItem peringkat[MAX_BARANG];
    struct PeringkatItem temp;
    int j;
    int h;
    int batas;
    char uang_fmt[32];

    for (int i = 0; i < jumlah_barang; i++) {
        int total_baris = 0;
        for (h = 0; h < JUMLAH_HARI; h++) {
            total_baris += penjualan[i][h];
        }
        peringkat[i].indeks = i;
        peringkat[i].total_unit = total_baris;
        peringkat[i].total_pendapatan =
            (double)total_baris * (double)list_barang[i].harga;
    }

    /* Urutkan menurun berdasarkan total unit terjual (Selection Sort) */
    for (int i = 0; i < jumlah_barang - 1; i++) {
        int idx_max = i;
        for (j = i + 1; j < jumlah_barang; j++) {
            if (peringkat[j].total_unit > peringkat[idx_max].total_unit ||
                (peringkat[j].total_unit == peringkat[idx_max].total_unit &&
                 peringkat[j].total_pendapatan > peringkat[idx_max].total_pendapatan)) {
                idx_max = j;
            }
        }
        if (idx_max != i) {
            temp = peringkat[i];
            peringkat[i] = peringkat[idx_max];
            peringkat[idx_max] = temp;
        }
    }

    fprintf(out, "\n3. BARANG TERLARIS (TOP 3 MINGGU INI)\n");
    if (jumlah_barang == 0 || peringkat[0].total_unit == 0) {
        fprintf(out, "  Belum ada penjualan barang pada minggu ini.\n");
        return;
    }

    format_rupiah(peringkat[0].total_pendapatan, uang_fmt);
    fprintf(out, "  Terlaris #1 : [%s] %s (%d unit, %s)\n",
            list_barang[peringkat[0].indeks].kode,
            list_barang[peringkat[0].indeks].nama,
            peringkat[0].total_unit,
            uang_fmt);

    batas = (jumlah_barang < 3) ? jumlah_barang : 3;
    fprintf(out, "  Peringkat Top %d:\n", batas);
    for (int i = 0; i < batas; i++) {
        int idx = peringkat[i].indeks;
        if (peringkat[i].total_unit == 0) {
            break;
        }
        format_rupiah(peringkat[i].total_pendapatan, uang_fmt);
        fprintf(
            out, 
            "    %d. [%s] %-25s -> %3d unit (%s)\n",
            i + 1,
            list_barang[idx].kode,
            list_barang[idx].nama,
            peringkat[i].total_unit,
            uang_fmt
        );
    }
}

/* 4. Menampilkan peringatan barang dengan stok kurang dari 5 */
void tampil_stok_menipis(FILE *out, struct Barang list_barang[],
                         int jumlah_barang) {
    int i;
    int ada_menipis = 0;

    fprintf(out, "\n4. PERINGATAN STOK MENIPIS (STOK < %d)\n", BATAS_STOK_MENIPIS);
    for (i = 0; i < jumlah_barang; i++) {
        if (list_barang[i].stok < BATAS_STOK_MENIPIS) {
            fprintf(out, "  [!] [%s] %-25s | Sisa stok: %d (%s)\n",
                    list_barang[i].kode,
                    list_barang[i].nama,
                    list_barang[i].stok,
                    (list_barang[i].stok == 0) ? "HABIS" : "MENIPIS");
            ada_menipis = 1;
        }
    }
    if (!ada_menipis) {
        fprintf(out, "  Semua stok barang aman (>= %d unit).\n",
                BATAS_STOK_MENIPIS);
    }
}

/* Menulis seluruh isi laporan ke stream tujuan (layar atau file) */
void cetak_semua_laporan(FILE *out, struct Barang list_barang[],
                                int jumlah_barang,
                                int penjualan[][JUMLAH_HARI]) {
    fprintf(out, "\n=====================================================================================\n");
    fprintf(out, "                       LAPORAN PENJUALAN MINGGUAN TOKO SEJAHTERA                     \n");
    fprintf(out, "=====================================================================================\n");

    if (jumlah_barang <= 0) {
        fprintf(out, "Belum ada data barang untuk dilaporkan.\n");
        fprintf(out, "=====================================================================================\n");
        return;
    }

    tampil_matriks_penjualan(out, list_barang, jumlah_barang, penjualan);
    hitung_pendapatan_mingguan(out, list_barang, jumlah_barang, penjualan);
    tampil_barang_terlaris(out, list_barang, jumlah_barang, penjualan);
    tampil_stok_menipis(out, list_barang, jumlah_barang);

    fprintf(out, "=====================================================================================\n");
}

/* 5. Mengekspor laporan mingguan ke file teks (laporan_mingguan.txt) */
int ekspor_laporan_mingguan(struct Barang list_barang[], int jumlah_barang,
                            int penjualan[][JUMLAH_HARI],
                            const char *nama_file) {
    FILE *fp = fopen(nama_file, "w");
    if (fp == NULL) {
        printf("  [Error] Gagal membuka file '%s' untuk ekspor laporan.\n",
               nama_file);
        return 0;
    }

    cetak_semua_laporan(fp, list_barang, jumlah_barang, penjualan);
    fclose(fp);
    return 1;
}

/* Entry point Modul C: tampilkan laporan di konsol lalu ekspor ke file */
void menu_laporan_mingguan(struct Barang list_barang[], int jumlah_barang,
                           int penjualan[][JUMLAH_HARI]) {
    cetak_semua_laporan(stdout, list_barang, jumlah_barang, penjualan);
    if (ekspor_laporan_mingguan(list_barang, jumlah_barang, penjualan,
                                FILE_LAPORAN_MINGGUAN)) {
        printf("[Sukses] Laporan mingguan berhasil diekspor ke '%s'.\n",
               FILE_LAPORAN_MINGGUAN);
    }
}
