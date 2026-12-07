#include <string.h>
#include "sorting.h"

static int harus_tukar(const Kata *a, const Kata *b) {
    if (a->frekuensi < b->frekuensi) {
        return 1;
    }
    if (a->frekuensi == b->frekuensi) {
        if (strcmp(a->kata, b->kata) > 0) {
            return 1;
        }
    }
    return 0;
}

void urutkan_semua(DaftarAbjad wl[]) {
    for (int i = 0; i < JUMLAH_ABJAD; i++) {
        int n = wl[i].jumlah;
        if (n <= 1) {
            continue;
        }

        for (int step = 0; step < n - 1; step++) {
            for (int j = 0; j < n - 1 - step; j++) {
                if (harus_tukar(&wl[i].daftar[j], &wl[i].daftar[j + 1])) {
                    Kata temp = wl[i].daftar[j];
                    wl[i].daftar[j] = wl[i].daftar[j + 1];
                    wl[i].daftar[j + 1] = temp;
                }
            }
        }
    }
}