#include "barang.h"
#include "config.h"
#include "input.h"
#include "laporan.h"
#include "transaksi.h"
#include "file.h"
#include "ui.h"
#include "login.h"

#include <stdio.h>
#include <string.h>

int main(void) {
  int jumlah_barang = 0;
  int penjualan[MAX_BARANG][7] = {{0}};
  struct Barang list_barang[MAX_BARANG];
  char username[40];
  char password[40];


  // Loader bila file ada.
  load_akun(username, password);
  if (menu_login(username, password) != 0) {
    printf("Login gagal. Keluar dari program.\n");
    return 1;
  }

  loader_penjualan(penjualan, MAX_BARANG, FILE_PENJUALAN, &jumlah_barang);
  loader_barang(list_barang, MAX_BARANG, FILE_BARANG, &jumlah_barang);
  int select;

  do {
    main_menu();
    select = input_l_angka("", 0, 4);

    switch (select) {
    case 1:
      menu_kelola_barang(list_barang, &jumlah_barang);
      break;
    case 2:
      transaksi_penjualan(list_barang, jumlah_barang, penjualan, FILE_RIWAYAT);
      break;
    case 3:
      menu_laporan_mingguan(list_barang, jumlah_barang, penjualan);
      break;
    case 4:
      simpan_barang(list_barang, jumlah_barang, FILE_BARANG);
      simpan_penjualan(penjualan, &jumlah_barang, FILE_PENJUALAN); 
      break;
    case 0:
      printf("Keluar dari program...\n");
      break;
    }
    printf("\n");
  } while (select != 0);

  printf("==== System ====\n");
  simpan_barang(list_barang, jumlah_barang, FILE_BARANG);
  simpan_penjualan(penjualan, &jumlah_barang, FILE_PENJUALAN); 
  return 0;
}