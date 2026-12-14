#include <stdio.h>
#include <string.h>

typedef struct {
    int id, stok;
    char nama[40], kategori[20];
    float harga;
} Barang;

Barang data[100] = {
    {1007,4,"Beras Premium 5kg","Sembako",68000},
    {1012,64,"Minyak Goreng 2L","Sembako",38000},
    {1023,12,"Gula Pasir 1kg","Sembako",17500},
    {1034,90,"Susu Bubuk Coklat","Minuman",6500},
    {1042,35,"Teh Botol 450ml","Minuman",5500},
    {1056,150,"Air Mineral 600ml","Minuman",3500},
    {1063,2,"Telur Ayam 1kg","Segar",29000},
    {1071,27,"Sabun Mandi Cair","Perawatan",21500}
};
int jumlah = 8;

void tampilkan(void) {
    printf("\n%-6s %-24s %-14s %-7s %-12s %-12s\n",
           "ID","Nama","Kategori","Stok","Harga","Nilai");
    for (int i=0; i<jumlah; i++)
        printf("%-6d %-24s %-14s %-7d Rp%-10.0f Rp%.0f\n",
          data[i].id,data[i].nama,data[i].kategori,data[i].stok,
          data[i].harga,data[i].stok*data[i].harga);
}

void tambah(void) {
    if (jumlah >= 100) { puts("Gudang penuh."); return; }
    Barang b;
    b.id = 1000;
    for (int i=0; i<jumlah; i++) if (data[i].id >= b.id) b.id=data[i].id+1;
    printf("Nama barang: "); scanf(" %39[^\n]",b.nama);
    printf("Kategori: "); scanf(" %19[^\n]",b.kategori);
    printf("Stok: "); scanf("%d",&b.stok);
    printf("Harga: "); scanf("%f",&b.harga);
    if (b.stok < 0 || b.harga < 0) { puts("Stok/harga tidak boleh negatif."); return; }
    data[jumlah++]=b;
    printf("Barang ditambahkan. ID: %d\n",b.id);
}

void hapus(void) {
    int id, i;
    printf("Masukkan ID yang dihapus: "); scanf("%d",&id);
    for (i=0; i<jumlah && data[i].id!=id; i++);
    if (i==jumlah) { puts("Barang tidak ditemukan."); return; }
    for (; i<jumlah-1; i++) data[i]=data[i+1];
    jumlah--;
    puts("Barang berhasil dihapus.");
}

void urutkan(void) {
    int pilihan, turun;
    Barang temp;
    printf("Urut berdasarkan: 1 ID, 2 Nama, 3 Stok, 4 Harga: ");
    scanf("%d",&pilihan);
    printf("Arah (1 naik, 2 turun): "); scanf("%d",&turun);
    for (int i=0; i<jumlah-1; i++)
        for (int j=0; j<jumlah-1-i; j++) {
            int tukar=0;
            if (pilihan==1) tukar=data[j].id>data[j+1].id;
            else if (pilihan==2) tukar=strcmp(data[j].nama,data[j+1].nama)>0;
            else if (pilihan==3) tukar=data[j].stok>data[j+1].stok;
            else tukar=data[j].harga>data[j+1].harga;
            if (turun==2) tukar=!tukar && (
                pilihan==1 ? data[j].id!=data[j+1].id :
                pilihan==2 ? strcmp(data[j].nama,data[j+1].nama)!=0 :
                pilihan==3 ? data[j].stok!=data[j+1].stok :
                             data[j].harga!=data[j+1].harga);
            if (tukar) { temp=data[j]; data[j]=data[j+1]; data[j+1]=temp; }
        }
    tampilkan();
}

void cari(void) {
    int id, ketemu=0;
    printf("Masukkan ID yang dicari: "); scanf("%d",&id);
    for (int i=0; i<jumlah; i++)
        if (data[i].id==id) { printf("Barang ditemukan:\n"); 
            printf("%d | %s | stok %d | Rp%.0f\n",data[i].id,data[i].nama,data[i].stok,data[i].harga); ketemu=1; break; }
    if (!ketemu) puts("Barang tidak ditemukan.");
}

void laporan(void) {
    float total=0; int kritis=0;
    for (int i=0; i<jumlah; i++) {
        total += data[i].stok*data[i].harga;
        if (data[i].stok<=5) kritis++;
    }
    printf("\nJumlah jenis barang : %d\nNilai seluruh stok : Rp%.0f\nStok kritis (<=5) : %d\n",
           jumlah,total,kritis);
}

int main(void) {
    int pilih;
    do {
        printf("\n=== GUDANG SUPERMARKET ===\n"
               "1. Tampilkan barang\n2. Tambah barang\n3. Hapus barang\n"
               "4. Urutkan (Bubble Sort)\n5. Cari ID (Linear Search)\n"
               "6. Laporan\n0. Keluar\nPilih: ");
        scanf("%d",&pilih);
        switch(pilih) {
            case 1: tampilkan(); break;
            case 2: tambah(); break;
            case 3: hapus(); break;
            case 4: urutkan(); break;
            case 5: cari(); break;
            case 6: laporan(); break;
            case 0: puts("Program selesai."); break;
            default: puts("Pilihan tidak valid.");
        }
    } while(pilih!=0);
    return 0;
}
