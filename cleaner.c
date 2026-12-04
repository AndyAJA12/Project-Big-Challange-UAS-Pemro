#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "cleaner.h"

#define UKURAN_KATA 8192

void cleaner_proses(const char *teks, DaftarAbjad wl[])
{
    char hasil[UKURAN_KATA];
    int j = 0;

    // Mengubah huruf kecil dan membersihkan karakter
    for (int i = 0; teks[i] != '\0' && j < UKURAN_KATA - 1; i++)
    {
        unsigned char karakter = (unsigned char)teks[i];

        if (isalpha(karakter))
        {
            hasil[j++] = (char)tolower(karakter);
        }
        else if (karakter == '-')
        {
            hasil[j++] = ' ';
        }
        else
        {
            hasil[j++] = ' ';
        }
    }

    hasil[j] = '\0';

    // Memisahkan teks menjadi kata
    char *kata = strtok(hasil, " \t\n\r");

    while (kata != NULL)
    {
        // Hanya menerima kata dengan panjang minimal 4
        if (strlen(kata) >= 4)
        {
            tambah_kata(wl, kata);
        }

        kata = strtok(NULL, " \t\n\r");
    }
}