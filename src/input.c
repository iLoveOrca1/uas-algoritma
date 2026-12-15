#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "input.h"

#define PANJANG_BUFFER 100

/* ================= VALIDASI INPUT ================= */

/* Membaca satu baris dari keyboard.
   Hasil: 1 jika berhasil, 0 jika input kepanjangan. */
int bacaBaris(char hasil[], int ukuran)
{
    int c;
    int terpotong = 0;

    if (fgets(hasil, ukuran, stdin) == NULL) {
        printf("\nInput berakhir, program ditutup.\n");
        exit(0);
    }

    if (strchr(hasil, '\n') != NULL) {
        hasil[strcspn(hasil, "\n")] = '\0';
    } else {
        /* buang sisa ketikan agar tidak terbaca oleh input berikutnya */
        while ((c = getchar()) != '\n' && c != EOF) {
            terpotong = 1;
        }
    }

    return !terpotong;
}

/* Menghapus spasi di awal dan di akhir teks. */
void rapikanTeks(char teks[])
{
    int awal = 0;
    int akhir = (int)strlen(teks);

    while (isspace((unsigned char)teks[awal])) {
        awal++;
    }
    while (akhir > awal && isspace((unsigned char)teks[akhir - 1])) {
        akhir--;
    }

    teks[akhir] = '\0';
    memmove(teks, teks + awal, (size_t)(akhir - awal + 1));
}

/* Meminta teks: tidak boleh kosong, kepanjangan, atau berisi ';'. */
void input_teks(const char pesan[], char hasil[], int ukuran)
{
    char buffer[PANJANG_BUFFER];

    while (1) {
        printf("%s", pesan);

        if (!bacaBaris(buffer, PANJANG_BUFFER)) {
            printf("  Input terlalu panjang.\n");
            continue;
        }
        rapikanTeks(buffer);

        if (buffer[0] == '\0') {
            printf("  Input tidak boleh kosong.\n");
        } else if ((int)strlen(buffer) >= ukuran) {
            printf("  Maksimal %d karakter.\n", ukuran - 1);
        } else if (strchr(buffer, ';') != NULL) {
            printf("  Tidak boleh memakai karakter ';'.\n");
        } else {
            strcpy(hasil, buffer);
            return;
        }
    }
}

/* Meminta kode barang, lalu diubah ke huruf besar (b001 = B001). */
void input_kode(const char pesan[], char kode[], int ukuran)
{
    int i;

    input_teks(pesan, kode, ukuran);
    for (i = 0; kode[i] != '\0'; i++) {
        kode[i] = (char)toupper((unsigned char)kode[i]);
    }
}

/* Meminta angka bulat di antara min dan max. */
int input_l_angka(const char pesan[], int min, int max)
{
    char buffer[PANJANG_BUFFER];
    char *sisa;
    long angka;

    while (1) {
        printf("%s", pesan);

        if (!bacaBaris(buffer, PANJANG_BUFFER)) {
            printf("  Input terlalu panjang.\n");
            continue;
        }
        rapikanTeks(buffer);
        angka = strtol(buffer, &sisa, 10);

        if (buffer[0] == '\0' || *sisa != '\0') {
            printf("  Masukkan angka bulat.\n");
        } else if (angka < min || angka > max) {
            printf("  Angka harus antara %d dan %d.\n", min, max);
        } else {
            return (int)angka;
        }
    }
}

int input_angka(const char *pesan) 
{
    int nilai, c;
    char akhir;
    while (1) {
        printf("%s", pesan);
        if (scanf("%d%c", &nilai, &akhir) == 2 && akhir == '\n') return nilai;
        printf("[!] Input harus berupa angka bulat!\n");
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

/* Meminta jawaban y atau n. Hasil: 1 untuk y, 0 untuk n. */
int input_ya_tidak(const char pesan[])
{
    char jawab[PANJANG_BUFFER];

    while (1) {
        input_teks(pesan, jawab, PANJANG_BUFFER);

        if (strlen(jawab) == 1) {
            if (tolower((unsigned char)jawab[0]) == 'y') {
                return 1;
            }
            if (tolower((unsigned char)jawab[0]) == 'n') {
                return 0;
            }
        }
        printf("  Jawab dengan y atau n.\n");
    }
}
