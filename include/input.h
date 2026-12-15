/* Daftar fungsi validasi input */
#ifndef INPUT_H
#define INPUT_H

void input_teks(const char pesan[], char hasil[], int ukuran);
void input_kode(const char pesan[], char kode[], int ukuran);
int input_l_angka(const char pesan[], int min, int max);
int input_angka(const char *pesan);
int input_ya_tidak(const char pesan[]);

#endif
