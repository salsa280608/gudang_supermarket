/* main.c - Menu utama Sistem Gudang Supermarket (Bubble Sort & Linear Search)

   Cara compile & jalankan:
       gcc -Wall -Wextra -std=c99 -o gudang main.c inventaris.c sorting.c searching.c
       ./gudang            (Windows: gudang.exe)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "inventaris.h"
#include "sorting.h"
#include "searching.h"

/* ---------- Input aman (fgets + strtol/strtod) ---------- */
static void baca_baris(const char *prompt, char *buf, size_t n)
{
    printf("%s", prompt);
    if (fgets(buf, (int)n, stdin) == NULL) { printf("\n[Input selesai]\n"); exit(0); }
    buf[strcspn(buf, "\r\n")] = '\0';
}

static int baca_int(const char *prompt)
{
    char buf[64], *akhir;
    long v;
    for (;;) {
        baca_baris(prompt, buf, sizeof(buf));
        v = strtol(buf, &akhir, 10);
        if (akhir != buf && *akhir == '\0') return (int)v;
        printf("  Masukan harus berupa bilangan bulat.\n");
    }
}

static float baca_float(const char *prompt)
{
    char buf[64], *akhir;
    double v;
    for (;;) {
        baca_baris(prompt, buf, sizeof(buf));
        v = strtod(buf, &akhir);
        if (akhir != buf && *akhir == '\0') return (float)v;
        printf("  Masukan harus berupa angka.\n");
    }
}

static void baca_kata(const char *prompt, char *out, size_t n)
{
    size_t i;
    do { baca_baris(prompt, out, n); } while (out[0] == '\0');
    for (i = 0; out[i] != '\0'; i++) if (out[i] == ' ') out[i] = '_';
}

static void cetak_statistik(const char *nama, const Statistik *st)
{
    printf("  %-14s | banding: %8ld | tukar: %8ld | waktu: %8.3f ms\n",
           nama, st->banding, st->tukar, st->waktu_ms);
}

/* ---------- Menu: tambah / hapus ---------- */
static void menu_tambah(Gudang *g)
{
    Barang b;
    memset(&b, 0, sizeof(b));
    b.id = id_terbesar(g) + 1;
    printf("ID baru otomatis: %d\n", b.id);
    baca_kata("Nama (spasi jadi _): ", b.nama, sizeof(b.nama));
    baca_kata("Kategori           : ", b.kategori, sizeof(b.kategori));
    do { b.stok = baca_int("Stok               : "); } while (b.stok < 0);
    do { b.harga = baca_float("Harga (Rp)         : "); } while (b.harga < 0);
    printf(gudang_tambah(g, b) ? "Barang ditambahkan.\n" : "Gagal menambah (memori).\n");
}

static void menu_hapus(Gudang *g)
{
    int id = baca_int("ID yang dihapus: ");
    printf(gudang_hapus_id(g, id) ? "Terhapus.\n" : "ID tidak ditemukan.\n");
}

/* ---------- Menu: Bubble Sort ---------- */
static void menu_urut(Gudang *g)
{
    const char *label;
    Pembanding cmp;
    Statistik st;
    int desc;

    printf("\nUrutkan berdasarkan: 1.ID  2.Nama  3.Kategori  4.Stok  5.Harga  6.Nilai(stok x harga)\n");
    switch (baca_int("Pilih kunci: ")) {
        case 1:  label = "ID";       cmp = cmp_id;       break;
        case 2:  label = "Nama";     cmp = cmp_nama;     break;
        case 3:  label = "Kategori"; cmp = cmp_kategori; break;
        case 4:  label = "Stok";     cmp = cmp_stok;     break;
        case 6:  label = "Nilai";    cmp = cmp_nilai;    break;
        default: label = "Harga";    cmp = cmp_harga;    break;
    }
    desc = (baca_int("Arah: 1.Naik (kecil ke besar)  2.Turun (besar ke kecil): ") == 2);

    sort_bubble(g->data, g->jumlah, cmp, desc, &st);
    printf("\nDiurutkan menurut %s (%s) dengan Bubble Sort\n", label, desc ? "turun" : "naik");
    cetak_statistik("Bubble Sort", &st);
    tampil_tabel(g->data, g->jumlah);
}

/* ---------- Menu: Linear Search ---------- */
static void menu_cari(Gudang *g)
{
    Statistik st = {0, 0, 0.0};
    int pilih;

    printf("\n1.Cari berdasarkan ID   2.Cari berdasarkan nama\n");
    pilih = baca_int("Pilih: ");

    if (pilih == 1) {
        int id = baca_int("ID dicari: ");
        int idx = cari_linear_id(g->data, g->jumlah, id, &st);
        if (idx >= 0) { printf("Ditemukan pada indeks %d.", idx); tampil_tabel(&g->data[idx], 1); }
        else          printf("Tidak ditemukan.\n");
        cetak_statistik("Linear Search", &st);
    } else if (pilih == 2) {
        char kata[MAKS_NAMA];
        int hasil[256], jml, i;
        baca_baris("Kata kunci nama: ", kata, sizeof(kata));
        jml = cari_linear_nama(g->data, g->jumlah, kata, hasil, 256, &st);
        if (jml == 0) printf("Tidak ada yang cocok.\n");
        else {
            Barang *cocok = (Barang *)malloc((size_t)jml * sizeof(Barang));
            if (cocok == NULL) return;
            for (i = 0; i < jml; i++) cocok[i] = g->data[hasil[i]];
            tampil_tabel(cocok, jml);
            free(cocok);
        }
        cetak_statistik("Linear Search", &st);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}

/* ---------- Menu utama ---------- */
int main(void)
{
    Gudang g;
    int pilih;

    gudang_init(&g);
    if (g.data == NULL) { printf("Gagal alokasi memori.\n"); return 1; }

    isi_contoh(&g);
    printf("Memuat %d barang contoh.\n", g.jumlah);

    do {
        printf("\n===== GUDANG SUPERMARKET =====\n"
               "1. Tampilkan data\n"
               "2. Tambah barang\n"
               "3. Hapus barang\n"
               "4. Urutkan (Bubble Sort)\n"
               "5. Cari (Linear Search)\n"
               "6. Laporan\n"
               "0. Keluar\n");
        pilih = baca_int("Pilih menu: ");
        switch (pilih) {
            case 1: tampil_tabel(g.data, g.jumlah); break;
            case 2: menu_tambah(&g); break;
            case 3: menu_hapus(&g); break;
            case 4: menu_urut(&g); break;
            case 5: menu_cari(&g); break;
            case 6: laporan(&g); break;
            case 0: printf("Sampai jumpa!\n"); break;
            default: printf("Menu tidak valid.\n");
        }
    } while (pilih != 0);

    gudang_bebas(&g);
    return 0;
}
