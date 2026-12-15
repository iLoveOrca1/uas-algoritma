#include <stdio.h>
#include <stdlib.h>
#include "config.h"

void main_menu() {
    printf(
        "===== TOKO SEJAHTERA =====\n"
        "1. Kelola Barang (tambah, tampil, cari, ubah)\n"
        "2. Transaksi Penjualan\n"
        "3. Laporan Mingguan\n"
        "4. Simpan Data\n"
        "0. Keluar (simpan otomatis)\n"
        "Input option: "
    );
}

void print_tabline(int column, int width) {
	printf("+");
	for (int i = 0; i < column; i++) {
		for (int i = 0; i < width + 2; i++) {
			printf("-");
		}
		printf("+");
	}
	printf("\n");
}

void view_barang(int width, struct Barang items[], int list_size) {
	print_tabline(4, width);
	/**
	*	- agar offset ke kanan, * agar size dinamis, s karena string
	*	Table Head
	*/
	printf(
		"| %-*s | %-*s | %-*s | %-*s |\n",
		width, "Kode",
		width, "Nama",
		width, "Harga",
		width, "Stok"
	);

	print_tabline(4, width);

	/* Table Body */
	for (int i=0; i < list_size; i++) {
		printf(
			"| %-*s | %-*s | %-*d | %-*d |\n",
			width, items[i].kode,
			width, items[i].nama,
			width, items[i].harga,
			width, items[i].stok
		);
	}

	print_tabline(4, width);
}

void view_transaksi(int width, struct Transaksi transaksi[], int list_size) {
	print_tabline(5, width);

	/* Table Head */
	printf(
		"| %-*s | %-*s | %-*s | %-*s | %-*s |\n",
		width, "id",
		width, "kode",
		width, "jumlah",
		width, "total",
		width, "hari"
	);

	print_tabline(5, width);

	/* Table Body */
	for (int i=0; i < list_size; i++) {
		printf(
			"| %-*d | %-*s | %-*d | %-*d | %-*d |\n",
			width, transaksi[i].idTransaksi,
			width, transaksi[i].kodeBarang,
			width, transaksi[i].jumlah,
			width, transaksi[i].total,
			width, transaksi[i].hari
		);
	}

	print_tabline(5, width);
}
