/* sorting.h - Bubble Sort untuk mengurutkan barang */
#ifndef SORTING_H
#define SORTING_H
#include "config.h"

typedef int (*Pembanding)(const Barang *, const Barang *);

/* Fungsi pembanding berdasarkan kunci */
int cmp_id(const Barang *a, const Barang *b);
int cmp_nama(const Barang *a, const Barang *b);
int cmp_kategori(const Barang *a, const Barang *b);
int cmp_stok(const Barang *a, const Barang *b);
int cmp_harga(const Barang *a, const Barang *b);
int cmp_nilai(const Barang *a, const Barang *b);

/* desc = 0 naik (kecil ke besar), desc = 1 turun. Statistik diisi otomatis. */
void sort_bubble(Barang *a, int n, Pembanding cmp, int desc, Statistik *st);

#endif
