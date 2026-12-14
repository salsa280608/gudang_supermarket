/* sorting.c - Bubble Sort dengan penghitung perbandingan & pertukaran */
#include <string.h>
#include <time.h>
#include "sorting.h"

/* ---------- Pembanding ---------- */
int cmp_id(const Barang *a, const Barang *b)       { return CMP_NUM(a->id, b->id); }
int cmp_nama(const Barang *a, const Barang *b)     { return strcmp(a->nama, b->nama); }
int cmp_kategori(const Barang *a, const Barang *b) { return strcmp(a->kategori, b->kategori); }
int cmp_stok(const Barang *a, const Barang *b)     { return CMP_NUM(a->stok, b->stok); }
int cmp_harga(const Barang *a, const Barang *b)    { return CMP_NUM(a->harga, b->harga); }
int cmp_nilai(const Barang *a, const Barang *b)    { return CMP_NUM(NILAI_ITEM(*a), NILAI_ITEM(*b)); }

/* ---------- Bubble Sort (dengan early-exit) ----------
   Bandingkan dua barang bersebelahan, kalau salah urutan tukar.
   Ulangi sampai satu putaran penuh tidak ada pertukaran. */
void sort_bubble(Barang *a, int n, Pembanding cmp, int desc, Statistik *st)
{
    int i, j, ada_tukar, hasil;
    Barang sementara;
    clock_t mulai = clock();

    st->banding = 0;
    st->tukar = 0;
    for (i = 0; i < n - 1; i++) {
        ada_tukar = 0;
        for (j = 0; j < n - 1 - i; j++) {
            hasil = cmp(&a[j], &a[j + 1]);
            if (desc) hasil = -hasil;
            st->banding++;
            if (hasil > 0) {                 /* salah urutan -> tukar */
                sementara = a[j];
                a[j] = a[j + 1];
                a[j + 1] = sementara;
                st->tukar++;
                ada_tukar = 1;
            }
        }
        if (!ada_tukar) break;               /* sudah urut, berhenti */
    }
    st->waktu_ms = (double)(clock() - mulai) * 1000.0 / CLOCKS_PER_SEC;
}
