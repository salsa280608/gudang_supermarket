/* config.h - Konstanta, macro, dan tipe data yang dipakai bersama */
#ifndef CONFIG_H
#define CONFIG_H

#define MAKS_NAMA        40
#define MAKS_KATEGORI    20
#define KAPASITAS_AWAL   8
#define STOK_KRITIS      5      /* stok <= nilai ini dianggap kritis (perlu restok) */
#define STOK_BANYAK      100    /* stok >  nilai ini dianggap banyak (boleh diskon)  */

/* Macro fungsi */
#define NILAI_ITEM(b)    ((b).stok * (b).harga)
#define CMP_NUM(a, b)    (((a) > (b)) - ((a) < (b)))

/* Flag status memakai operator bitwise */
#define FLAG_AKTIF       0x01
#define FLAG_KRITIS      0x02
#define FLAG_DISKON      0x04

/* Data satu barang */
typedef struct {
    int           id;
    char          nama[MAKS_NAMA];
    char          kategori[MAKS_KATEGORI];
    int           stok;
    float         harga;
    unsigned char flag;
} Barang;

/* Gudang = array dinamis berisi barang (pointer + alokasi memori) */
typedef struct {
    Barang *data;
    int     jumlah;
    int     kapasitas;
} Gudang;

/* Statistik kinerja algoritma */
typedef struct {
    long   banding;   /* berapa kali membandingkan */
    long   tukar;     /* berapa kali menukar       */
    double waktu_ms;  /* lama proses               */
} Statistik;

#endif
