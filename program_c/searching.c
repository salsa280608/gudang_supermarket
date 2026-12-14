/* searching.c - Linear Search: cek satu per satu dari awal */
#include <ctype.h>
#include <string.h>
#include "searching.h"

int cari_linear_id(const Barang *a, int n, int id, Statistik *st)
{
    int i;
    st->banding = 0;
    for (i = 0; i < n; i++) {
        st->banding++;
        if (a[i].id == id) return i;      /* ketemu */
    }
    return -1;                            /* tidak ada */
}

/* Ubah ke huruf kecil dan '_' jadi spasi, lalu cek apakah teks mengandung kata */
static int mengandung(const char *teks, const char *kata)
{
    char t[MAKS_NAMA], k[MAKS_NAMA];
    size_t i;
    for (i = 0; i < sizeof(t) - 1 && teks[i] != '\0'; i++)
        t[i] = (teks[i] == '_') ? ' ' : (char)tolower((unsigned char)teks[i]);
    t[i] = '\0';
    for (i = 0; i < sizeof(k) - 1 && kata[i] != '\0'; i++)
        k[i] = (kata[i] == '_') ? ' ' : (char)tolower((unsigned char)kata[i]);
    k[i] = '\0';
    return strstr(t, k) != NULL;
}

int cari_linear_nama(const Barang *a, int n, const char *kata,
                     int *hasil, int maks, Statistik *st)
{
    int i, jumlah = 0;
    st->banding = 0;
    for (i = 0; i < n && jumlah < maks; i++) {
        st->banding++;
        if (mengandung(a[i].nama, kata)) hasil[jumlah++] = i;
    }
    return jumlah;
}
