#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wordlist.h"
#include "sorting.h"

// Prototipe fungsi modul A1 (Parser & Cleaner)
int proses_file(const char *nama_file, DaftarAbjad wl[]);

// Prototipe fungsi modul A2 (Binwrite, Binread, Display)
int simpan_binari(DaftarAbjad wl[]);
int baca_binari(void);
void tampil_n_kata(void);
void cari_kata(void);

// Array penampung data kata (static agar dialokasikan di BSS segment)
static DaftarAbjad daftar_kata[JUMLAH_ABJAD];
static int sudah_disimpan = 0;

// Validasi berkas biner sebelum menu 2 & 3 dijalankan
static void pastikan_binari_tersedia(void) {
    if (!sudah_disimpan) {
        printf("\n[Sistem] Data belum disimpan ke binari. Menyimpan ke %s...\n", NAMA_FILE_BIN);
        if (simpan_binari(daftar_kata)) {
            sudah_disimpan = 1;
            baca_binari();
            printf("[Sistem] Data berhasil disimpan dan dimuat dari binari.\n");
        } else {
            printf("[Peringatan] Gagal menyimpan ke berkas biner!\n");
        }
    }
}

int main(void) {
    char nama_file[100];
    int pilihan;

    printf("====================================================\n");
    printf("   PROJECT BIG CHALLENGE - PEMROGRAMAN KELOMPOK 10  \n");
    printf("====================================================\n\n");

    inisialisasi_wordlist(daftar_kata);

    printf("Masukkan nama file teks input (contoh: Data-25K.txt): ");
    if (scanf("%99s", nama_file) != 1) {
        printf("Gagal membaca nama file.\n");
        return 1;
    }

    printf("\nSedang memproses file '%s'...\n", nama_file);
    if (!proses_file(nama_file, daftar_kata)) {
        printf("Error: File '%s' tidak ditemukan atau gagal diproses!\n", nama_file);
        return 1;
    }

    printf("Mengurutkan kata per abjad...\n");
    urutkan_semua(daftar_kata);
    printf("Proses pembacaan dan pengurutan selesai!\n");

    do {
        printf("\n================ MENU UTAMA ================\n");
        printf("1. Simpan ke File Binari (%s)\n", NAMA_FILE_BIN);
        printf("2. Tampilkan N Kata Pertama Tiap Abjad\n");
        printf("3. Cari Kata (Frekuensi & Peringkat)\n");
        printf("4. Keluar\n");
        printf("============================================\n");
        printf("Pilih menu (1-4): ");

        if (scanf("%d", &pilihan) != 1) {
            while (getchar() != '\n');
            printf("Input tidak valid! Harap masukkan angka 1-4.\n");
            continue;
        }

        switch (pilihan) {
            case 1:
                if (simpan_binari(daftar_kata)) {
                    sudah_disimpan = 1;
                    baca_binari();
                    printf("\nSukses: Data berhasil disimpan ke %s!\n", NAMA_FILE_BIN);
                } else {
                    printf("\nError: Gagal menyimpan ke file binari.\n");
                }
                break;

            case 2:
                pastikan_binari_tersedia();
                tampil_n_kata();
                break;

            case 3:
                pastikan_binari_tersedia();
                cari_kata();
                break;

            case 4:
                printf("\nKeluar dari program. Selesai.\n");
                break;

            default:
                printf("\nPilihan tidak valid! Masukkan angka 1 sampai 4.\n");
                break;
        }

    } while (pilihan != 4);

    return 0;
}