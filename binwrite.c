#include <stdio.h>
#include "binwrite.h"

int simpan_binari(DaftarAbjad wl[])
{
    FILE *file;
    int total = 0;
    int i, j;

    file = fopen(NAMA_FILE_BIN, "wb");

    if (file == NULL)
    {
        printf("File binari tidak dapat dibuat.\n");
        return 0;
    }

    /* Menghitung jumlah seluruh kata unik */
    for (i = 0; i < JUMLAH_ABJAD; i++)
    {
        total += wl[i].jumlah;
    }

    if (fwrite(&total, sizeof(int), 1, file) != 1)
    {
        fclose(file);
        return 0;
    }

    /* Menulis data setiap abjad */
    for (i = 0; i < JUMLAH_ABJAD; i++)
    {
        char huruf = wl[i].abjad;
        int jumlah = wl[i].jumlah;

        if (fwrite(&huruf, sizeof(char), 1, file) != 1 ||
            fwrite(&jumlah, sizeof(int), 1, file) != 1)
        {
            fclose(file);
            return 0;
        }

        for (j = 0; j < jumlah; j++)
        {
            int panjang = wl[i].daftar[j].panjang;
            int frekuensi = wl[i].daftar[j].frekuensi;

            if (fwrite(&panjang, sizeof(int), 1, file) != 1 ||
                fwrite(wl[i].daftar[j].kata, sizeof(char),
                       panjang, file) != (size_t)panjang ||
                fwrite(&frekuensi, sizeof(int), 1, file) != 1)
            {
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    printf("Data berhasil disimpan.\n");

    return 1;
}