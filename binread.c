#include <stdio.h>
#include "binread.h"

int baca_binari(DaftarAbjad wl[])
{
    FILE *file;
    int total, jumlah_total = 0;
    int i, j;

    inisialisasi_wordlist(wl);

    file = fopen(NAMA_FILE_BIN, "rb");

    if (file == NULL) {
        printf("File binari tidak dapat dibuka.\n");
        return 0;
    }

    if (fread(&total, sizeof(int), 1, file) != 1 ||
        total < 0 || total > JUMLAH_ABJAD * MAX_KATA_PER_ABJAD) {
        fclose(file);
        return 0;
    }

    for (i = 0; i < JUMLAH_ABJAD; i++) {
        char huruf;
        int jumlah;

        if (fread(&huruf, sizeof(char), 1, file) != 1 ||
            huruf != 'a' + i) {
            fclose(file);
            inisialisasi_wordlist(wl);
            return 0;
        }

        if (fread(&jumlah, sizeof(int), 1, file) != 1 ||
            jumlah < 0 || jumlah > MAX_KATA_PER_ABJAD) {
            fclose(file);
            inisialisasi_wordlist(wl);
            return 0;
        }

        wl[i].abjad = huruf;
        wl[i].jumlah = jumlah;

        for (j = 0; j < jumlah; j++) {
            int panjang, frekuensi;

            if (fread(&panjang, sizeof(int), 1, file) != 1 ||
                panjang <= 0 || panjang >= MAX_PANJANG_KATA) {
                fclose(file);
                inisialisasi_wordlist(wl);
                return 0;
            }

            if (fread(wl[i].daftar[j].kata, sizeof(char),
                      panjang, file) != (size_t)panjang) {
                fclose(file);
                inisialisasi_wordlist(wl);
                return 0;
            }

            wl[i].daftar[j].kata[panjang] = '\0';

            if (fread(&frekuensi, sizeof(int), 1, file) != 1 ||
                frekuensi <= 0 ||
                wl[i].daftar[j].kata[0] != huruf) {
                fclose(file);
                inisialisasi_wordlist(wl);
                return 0;
            }

            wl[i].daftar[j].panjang = panjang;
            wl[i].daftar[j].frekuensi = frekuensi;
        }

        jumlah_total += jumlah;
    }

    fclose(file);

    if (jumlah_total != total) {
        inisialisasi_wordlist(wl);
        return 0;
    }

    printf("Data berhasil dibaca dari file binari.\n");
    return 1;
}