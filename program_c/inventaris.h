/* inventaris.h - Pengelolaan data gudang dan laporan */
#ifndef INVENTARIS_H
#define INVENTARIS_H
#include "config.h"

void gudang_init(Gudang *g);
void gudang_bebas(Gudang *g);
int  gudang_tambah(Gudang *g, Barang b);
int  gudang_hapus_id(Gudang *g, int id);
int  id_terbesar(const Gudang *g);

void perbarui_flag(Barang *b);
const char *status_teks(const Barang *b);

void tampil_tabel(const Barang *a, int n);
void laporan(const Gudang *g);

void isi_contoh(Gudang *g);

#endif
