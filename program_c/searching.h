/* searching.h - Linear Search untuk mencari barang */
#ifndef SEARCHING_H
#define SEARCHING_H
#include "config.h"

/* Mengembalikan indeks barang, atau -1 jika tidak ditemukan */
int cari_linear_id(const Barang *a, int n, int id, Statistik *st);

/* Cari nama (mengandung kata, tidak peka huruf besar/kecil).
   Mengisi array hasil dengan indeks yang cocok; mengembalikan jumlah yang cocok. */
int cari_linear_nama(const Barang *a, int n, const char *kata,
                     int *hasil, int maks, Statistik *st);

#endif
