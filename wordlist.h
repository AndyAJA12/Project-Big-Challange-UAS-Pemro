#ifndef WORDLIST_H
#define WORDLIST_H

#define JUMLAH_ABJAD 26
#define MAX_KATA_PER_ABJAD 30000
#define MAX_PANJANG_KATA 50
#define NAMA_FILE_BIN "hasil10.bin"

typedef struct {
    char kata[MAX_PANJANG_KATA];
    int panjang;
    int frekuensi;
} Kata;

typedef struct {
    char abjad;
    int jumlah;
    Kata daftar[MAX_KATA_PER_ABJAD];
} DaftarAbjad;

void inisialisasi_wordlist(DaftarAbjad wl[]);
void tambah_kata(DaftarAbjad wl[], const char *kata_baru);
int hitung_total_unik(DaftarAbjad wl[]);

#endif