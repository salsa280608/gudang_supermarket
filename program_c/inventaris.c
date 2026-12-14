/* inventaris.c - Pengelolaan gudang supermarket */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventaris.h"

void gudang_init(Gudang *g)
{
    g->jumlah = 0;
    g->kapasitas = KAPASITAS_AWAL;
    g->data = (Barang *)calloc((size_t)g->kapasitas, sizeof(Barang));
}

void gudang_bebas(Gudang *g)
{
    free(g->data);
    g->data = NULL;
    g->jumlah = g->kapasitas = 0;
}

int gudang_tambah(Gudang *g, Barang b)
{
    if (g->data == NULL) return 0;
    if (g->jumlah == g->kapasitas) {            /* array penuh -> perbesar 2x */
        int baru = g->kapasitas * 2;
        Barang *tmp = (Barang *)realloc(g->data, (size_t)baru * sizeof(Barang));
        if (tmp == NULL) return 0;
        g->data = tmp;
        g->kapasitas = baru;
    }
    perbarui_flag(&b);
    g->data[g->jumlah++] = b;
    return 1;
}

int gudang_hapus_id(Gudang *g, int id)
{
    int i, idx = -1;
    for (i = 0; i < g->jumlah; i++)
        if (g->data[i].id == id) { idx = i; break; }
    if (idx < 0) return 0;
    for (i = idx; i < g->jumlah - 1; i++) g->data[i] = g->data[i + 1];
    g->jumlah--;
    return 1;
}

int id_terbesar(const Gudang *g)
{
    int i, maks = 0;
    for (i = 0; i < g->jumlah; i++)
        if (g->data[i].id > maks) maks = g->data[i].id;
    return maks;
}

/* Operator bitwise + ternary untuk mengatur flag status */
void perbarui_flag(Barang *b)
{
    b->flag |= FLAG_AKTIF;
    (b->stok <= STOK_KRITIS) ? (b->flag |= FLAG_KRITIS)
                             : (b->flag &= (unsigned char)~FLAG_KRITIS);
    (b->stok >  STOK_BANYAK) ? (b->flag |= FLAG_DISKON)
                             : (b->flag &= (unsigned char)~FLAG_DISKON);
}

const char *status_teks(const Barang *b)
{
    if (b->flag & FLAG_KRITIS) return "KRITIS";
    if (b->flag & FLAG_DISKON) return "BANYAK";
    return "normal";
}

void tampil_tabel(const Barang *a, int n)
{
    const Barang *p;
    printf("\n%-5s %-24s %-12s %6s %12s %14s  %s\n",
           "ID", "Nama", "Kategori", "Stok", "Harga (Rp)", "Nilai (Rp)", "Status");
    printf("---------------------------------------------------------------------------------------\n");
    for (p = a; p < a + n; p++)
        printf("%-5d %-24s %-12s %6d %12.0f %14.0f  %s\n",
               p->id, p->nama, p->kategori, p->stok, p->harga, (double)NILAI_ITEM(*p), status_teks(p));
    printf("---------------------------------------------------------------------------------------\n");
    printf("Total: %d barang\n", n);
}

void laporan(const Gudang *g)
{
    int i, kritis = 0;
    double total = 0.0;
    const Barang *mahal, *murah;

    if (g->jumlah == 0) { printf("Gudang kosong.\n"); return; }
    mahal = murah = &g->data[0];
    for (i = 0; i < g->jumlah; i++) {
        total += NILAI_ITEM(g->data[i]);
        if (g->data[i].harga > mahal->harga) mahal = &g->data[i];
        if (g->data[i].harga < murah->harga) murah = &g->data[i];
        if (g->data[i].flag & FLAG_KRITIS) kritis++;
    }
    printf("\n===== LAPORAN GUDANG =====\n");
    printf("Jumlah jenis barang   : %d\n", g->jumlah);
    printf("Total nilai barang    : Rp %.0f\n", total);
    printf("Termahal              : %s (Rp %.0f)\n", mahal->nama, mahal->harga);
    printf("Termurah              : %s (Rp %.0f)\n", murah->nama, murah->harga);
    printf("Barang stok kritis    : %d\n", kritis);
}

/* Mengisi gudang dengan 12 barang contoh supermarket */
void isi_contoh(Gudang *g)
{
    static const struct { int id; const char *nama, *kat; int stok; float harga; } c[] = {
        {1007, "Beras_Premium_5kg", "Sembako", 4, 68000},
        {1012, "Minyak_Goreng_2L", "Sembako", 64, 38000},
        {1023, "Gula_Pasir_1kg", "Sembako", 12, 17500},
        {1034, "Susu_Bubuk_Coklat", "Minuman", 90, 6500},
        {1042, "Teh_Botol_450ml", "Minuman", 35, 5500},
        {1056, "Air_Mineral_600ml", "Minuman", 150, 3500},
        {1063, "Telur_Ayam_1kg", "Segar", 2, 29000},
        {1071, "Sabun_Mandi_Cair", "Perawatan", 27, 21500},
        {1088, "Kopi_Bubuk_200g", "Minuman", 18, 31000},
        {1099, "Daging_Sapi_500g", "Segar", 6, 62000},
        {1115, "Mie_Instan_Goreng", "Makanan", 240, 3200},
        {1116, "Biskuit_Coklat", "Makanan", 10, 9500}
    };
    int i;
    Barang b;
    for (i = 0; i < (int)(sizeof(c) / sizeof(c[0])); i++) {
        memset(&b, 0, sizeof(b));
        b.id = c[i].id;
        strncpy(b.nama, c[i].nama, MAKS_NAMA - 1);
        strncpy(b.kategori, c[i].kat, MAKS_KATEGORI - 1);
        b.stok = c[i].stok;
        b.harga = c[i].harga;
        gudang_tambah(g, b);
    }
}
