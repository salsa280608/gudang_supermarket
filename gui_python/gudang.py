import tkinter as tk
from tkinter import ttk, messagebox

# Data barang: ID, nama, kategori, stok, harga
data_awal = [
    [1007, "Beras Premium 5kg", "Sembako", 4, 68000],
    [1012, "Minyak Goreng 2L", "Sembako", 64, 38000],
    [1023, "Gula Pasir 1kg", "Sembako", 12, 17500],
    [1034, "Susu Bubuk Coklat", "Minuman", 90, 6500],
    [1042, "Teh Botol 450ml", "Minuman", 35, 5500],
    [1056, "Air Mineral 600ml", "Minuman", 150, 3500],
    [1063, "Telur Ayam 1kg", "Segar", 2, 29000],
    [1071, "Sabun Mandi Cair", "Perawatan", 27, 21500],
]
data = [baris[:] for baris in data_awal]

def rupiah(angka):
    return "Rp " + f"{angka:,.0f}".replace(",", ".")

def tampilkan():
    tabel.delete(*tabel.get_children())
    for b in data:
        status = "Kritis" if b[3] <= 5 else "Banyak" if b[3] > 100 else "Normal"
        tabel.insert("", "end", values=(b[0], b[1], b[2], b[3], rupiah(b[4]), status))
    jumlah.config(text=f"Jumlah jenis barang: {len(data)}")

def tambah():
    try:
        nama, kategori = ent_nama.get().strip(), ent_kategori.get().strip()
        stok, harga = int(ent_stok.get()), int(ent_harga.get())
        if not nama or not kategori or stok < 0 or harga < 0:
            raise ValueError
    except ValueError:
        messagebox.showwarning("Periksa data", "Isi semua kolom. Stok dan harga harus angka positif.")
        return
    id_baru = max([b[0] for b in data], default=1000) + 1
    data.append([id_baru, nama, kategori, stok, harga])
    for e in (ent_nama, ent_kategori, ent_stok, ent_harga): e.delete(0, "end")
    tampilkan()

def hapus():
    pilihan = tabel.selection()
    if not pilihan:
        messagebox.showinfo("Hapus", "Pilih barang pada tabel terlebih dahulu.")
        return
    id_barang = int(tabel.item(pilihan[0], "values")[0])
    data[:] = [b for b in data if b[0] != id_barang]
    tampilkan()

def urutkan():
    kunci = pilihan_urut.get()
    kolom = {"ID": 0, "Nama": 1, "Stok": 3, "Harga": 4}[kunci]
    data.sort(key=lambda b: b[kolom], reverse=(arah.get() == "Turun"))
    tampilkan()

def cari():
    kata = ent_cari.get().lower()
    hasil = [b for b in data if kata in str(b[0]).lower() or kata in b[1].lower()]
    tabel.delete(*tabel.get_children())
    for b in hasil:
        status = "Kritis" if b[3] <= 5 else "Banyak" if b[3] > 100 else "Normal"
        tabel.insert("", "end", values=(b[0], b[1], b[2], b[3], rupiah(b[4]), status))
    if not hasil: messagebox.showinfo("Pencarian", "Barang tidak ditemukan.")

def laporan():
    total = sum(b[3] * b[4] for b in data)
    kritis = sum(1 for b in data if b[3] <= 5)
    messagebox.showinfo("Laporan", f"Jumlah jenis barang: {len(data)}\nNilai seluruh stok: {rupiah(total)}\nStok kritis: {kritis}")

root = tk.Tk()
root.title("Gudang Supermarket")
root.geometry("850x560")

ttk.Label(root, text="GUDANG SUPERMARKET", font=("Arial", 18, "bold")).pack(pady=10)
kolom = ("ID", "Nama", "Kategori", "Stok", "Harga", "Status")
tabel = ttk.Treeview(root, columns=kolom, show="headings", height=12)
for nama in kolom:
    tabel.heading(nama, text=nama)
    tabel.column(nama, width=125)
tabel.pack(fill="both", expand=True, padx=12)

form = ttk.LabelFrame(root, text="Tambah Barang")
form.pack(fill="x", padx=12, pady=8)
ent_nama = ttk.Entry(form, width=20); ent_kategori = ttk.Entry(form, width=16)
ent_stok = ttk.Entry(form, width=8); ent_harga = ttk.Entry(form, width=12)
for i, (teks, entri) in enumerate((("Nama",ent_nama),("Kategori",ent_kategori),("Stok",ent_stok),("Harga",ent_harga))):
    ttk.Label(form, text=teks).grid(row=0, column=i, padx=5)
    entri.grid(row=1, column=i, padx=5, pady=5)
ttk.Button(form, text="Tambah", command=tambah).grid(row=1, column=4, padx=8)

kontrol = ttk.Frame(root); kontrol.pack(fill="x", padx=12, pady=5)
ttk.Button(kontrol, text="Hapus pilihan", command=hapus).pack(side="left", padx=3)
pilihan_urut = tk.StringVar(value="Stok")
arah = tk.StringVar(value="Naik")
ttk.Label(kontrol, text="Urut:").pack(side="left", padx=(12,2))
ttk.Combobox(kontrol, textvariable=pilihan_urut, values=("ID","Nama","Stok","Harga"), width=8, state="readonly").pack(side="left")
ttk.Combobox(kontrol, textvariable=arah, values=("Naik","Turun"), width=8, state="readonly").pack(side="left", padx=3)
ttk.Button(kontrol, text="Urutkan", command=urutkan).pack(side="left", padx=3)
ent_cari = ttk.Entry(kontrol, width=18); ent_cari.pack(side="left", padx=(15,3))
ttk.Button(kontrol, text="Cari ID/Nama", command=cari).pack(side="left")
ttk.Button(kontrol, text="Laporan", command=laporan).pack(side="left", padx=3)
ttk.Button(kontrol, text="Tampilkan semua", command=tampilkan).pack(side="left", padx=3)

jumlah = ttk.Label(root, text=""); jumlah.pack(anchor="w", padx=15, pady=5)
tampilkan()
root.mainloop()
