#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "cleaner.h"

#define UKURAN_BUFFER 8192

int parser_baca_file(const char *nama_file, DaftarAbjad wl[])
{
    FILE *file = fopen(nama_file, "r");

    if (file == NULL)
    {
        printf("Gagal membuka file: %s\n", nama_file);
        return -1;
    }

    char baris[UKURAN_BUFFER];
    int dalam_body = 0;

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        char *posisi = baris;

        while (*posisi != '\0')
        {
            if (!dalam_body)
            {
                char *awal = strstr(posisi, "<body>");

                if (awal == NULL)
                    break;

                posisi = awal + strlen("<body>");
                dalam_body = 1;
            }

            char *akhir = strstr(posisi, "</body>");

            if (akhir != NULL)
            {
                *akhir = '\0';

                cleaner_proses(posisi, wl);

                posisi = akhir + strlen("</body>");
                dalam_body = 0;
            }
            else
            {
                cleaner_proses(posisi, wl);
                break;
            }
        }
    }

    if (ferror(file))
    {
        printf("Terjadi kesalahan saat membaca file.\n");
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0;
}