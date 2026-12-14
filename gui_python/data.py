# Data awal Gudang Supermarket
STOK_KRITIS = 5
DATA_AWAL = [
    (1007, "Beras Premium 5kg", "Sembako", 4, 68000),
    (1012, "Minyak Goreng 2L", "Sembako", 64, 38000),
    (1023, "Gula Pasir 1kg", "Sembako", 12, 17500),
    (1034, "Susu Bubuk Coklat", "Minuman", 90, 6500),
    (1042, "Teh Botol 450ml", "Minuman", 35, 5500),
    (1056, "Air Mineral 600ml", "Minuman", 150, 3500),
    (1063, "Telur Ayam 1kg", "Segar", 2, 29000),
    (1071, "Sabun Mandi Cair", "Perawatan", 27, 21500),
    (1088, "Kopi Bubuk 200g", "Minuman", 18, 31000),
    (1099, "Daging Sapi 500g", "Segar", 6, 62000),
    (1115, "Mie Instan Goreng", "Makanan", 240, 3200),
    (1116, "Biskuit Coklat", "Makanan", 10, 9500),
]

def buat_data():
    return [dict(id=i, nama=n, kategori=k, stok=s, harga=h)
            for i, n, k, s, h in DATA_AWAL]

def status(b):
    if b["stok"] <= STOK_KRITIS:
        return "Kritis"
    return "Normal"

def rupiah(n):
    return "Rp " + f"{n:,.0f}".replace(",", ".")
