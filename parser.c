#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "cleaner.h"

#define UKURAN_BUFFER 8192

int parser_baca_file(const char *nama_file, DaftarAbjad wl[])
{
    FILE *file;
    char baris[UKURAN_BUFFER];
    int dalam_body = 0;

    file = fopen(nama_file, "r");
    if (file == NULL)
    {
        fprintf(stderr, "Gagal membuka file: %s\n", nama_file);
        return -1;
    }

    //Data proyek menggunakan tag <body> dan </body>. Teks sebelum <body> (termasuk <url> dan <title>) dilewati.Hanya teks di dalam body yang dikirim ke cleaner.
     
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

            {
                char *akhir = strstr(posisi, "</body>");

                if (akhir != NULL)
                {
                    *akhir = '\0';

                    if (*posisi != '\0')
                        cleaner_proses(posisi, wl);

                    posisi = akhir + strlen("</body>");
                    dalam_body = 0;
                }
                else
                {
                    if (*posisi != '\0')
                        cleaner_proses(posisi, wl);

                    break;
                }
            }
        }
    }

    if (ferror(file))
    {
        fprintf(stderr, "Terjadi kesalahan saat membaca file: %s\n", nama_file);
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0;
}


//Fungsi penghubung untuk main.c yang memanggil proses_file() Jika proyek sudah memiliki proses_file() di file lain, hapus wrapper ini agar tidak terjadi duplikasi definisi.
 
int proses_file(const char *nama_file, DaftarAbjad wl[])
{
    return parser_baca_file(nama_file, wl);
}

