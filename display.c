#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "display.h"

static int banding_kata(const Kata *a, const Kata *b)
{
    if (a->frekuensi < b->frekuensi)
        return 1;

    if (a->frekuensi > b->frekuensi)
        return -1;

    return strcmp(a->kata, b->kata);
}

static void urutkan_kata(Kata daftar[], int jumlah)
{
    int i, j;
    Kata sementara;

    for (i = 0; i < jumlah - 1; i++)
    {
        for (j = 0; j < jumlah - i - 1; j++)
        {
            if (banding_kata(&daftar[j], &daftar[j + 1]) > 0)
            {
                sementara = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = sementara;
            }
        }
    }
}

static Kata sementara[MAX_KATA_PER_ABJAD];

void tampil_n_kata(DaftarAbjad wl[])
{
    int n, i, j;
    int total = 0;

    printf("Masukkan jumlah kata (1-20): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > 20)
    {
        printf("Masukan tidak valid.\n");
        while (getchar() != '\n');
        return;
    }

    while (getchar() != '\n');

    for (i = 0; i < JUMLAH_ABJAD; i++)
    {
        int jumlah = wl[i].jumlah;
        int tampil;

        for (j = 0; j < jumlah; j++)
            sementara[j] = wl[i].daftar[j];

        urutkan_kata(sementara, jumlah);

        tampil = jumlah;
        if (tampil > n)
            tampil = n;

        printf("%c {", wl[i].abjad);

        for (j = 0; j < tampil; j++)
        {
            if (j > 0)
                printf(", ");

            printf("%s (%d)", sementara[j].kata,
                   sementara[j].frekuensi);
        }

        printf("}\n");
        total += jumlah;
    }

    printf("Total kata unik: %d\n", total);
}

void cari_kata(DaftarAbjad wl[])
{
    char cari[MAX_PANJANG_KATA];
    int i, indeks;
    int ditemukan = 0;

    printf("Masukkan kata yang dicari: ");

    if (scanf("%49s", cari) != 1)
        return;

    for (i = 0; cari[i] != '\0'; i++)
        cari[i] = (char)tolower((unsigned char)cari[i]);

    if (cari[0] < 'a' || cari[0] > 'z')
    {
        printf("Kata tidak ditemukan.\n");
        return;
    }

    indeks = cari[0] - 'a';

    for (i = 0; i < wl[indeks].jumlah; i++)
    {
        if (strcmp(wl[indeks].daftar[i].kata, cari) == 0)
        {
            printf("Huruf: %c\n", wl[indeks].abjad);
            printf("Kata: %s\n", cari);
            printf("Frekuensi: %d\n",
                   wl[indeks].daftar[i].frekuensi);
            printf("Peringkat: %d\n", i + 1);

            ditemukan = 1;
            break;
        }
    }

    if (!ditemukan)
        printf("Kata tidak ditemukan.\n");
} 