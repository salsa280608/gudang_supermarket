# Aplikasi Gudang Supermarket - GUI sederhana
import tkinter as tk
from tkinter import ttk, messagebox, simpledialog
from data import buat_data, status, rupiah
from algoritma import bubble_sort, linear_search

class GudangApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Gudang Supermarket")
        self.root.geometry("850x520")
        self.data = buat_data()

        tk.Label(root, text="GUDANG SUPERMARKET", font=("Arial", 18, "bold")).pack(pady=10)
        tombol = tk.Frame(root)
        tombol.pack(pady=5)
        for teks, fungsi in [
            ("Tambah", self.tambah), ("Hapus", self.hapus),
            ("Urutkan Stok", self.urutkan), ("Cari", self.cari),
            ("Laporan", self.laporan), ("Tampilkan Semua", self.tampil)
        ]:
            tk.Button(tombol, text=teks, command=fungsi, width=14).pack(side="left", padx=3)

        kolom = ("id", "nama", "kategori", "stok", "harga", "status")
        self.tabel = ttk.Treeview(root, columns=kolom, show="headings")
        judul = ["ID", "Nama Barang", "Kategori", "Stok", "Harga", "Status"]
        lebar = [70, 210, 120, 70, 120, 90]
        for k, j, w in zip(kolom, judul, lebar):
            self.tabel.heading(k, text=j)
            self.tabel.column(k, width=w, anchor="center")
        self.tabel.pack(fill="both", expand=True, padx=12, pady=12)
        self.tampil()

    def tampil(self, data=None):
        self.tabel.delete(*self.tabel.get_children())
        for b in (self.data if data is None else data):
            self.tabel.insert("", "end", values=(
                b["id"], b["nama"], b["kategori"], b["stok"],
                rupiah(b["harga"]), status(b)))

    def tambah(self):
        nama = simpledialog.askstring("Tambah Barang", "Nama barang:")
        if not nama:
            return
        stok = simpledialog.askinteger("Tambah Barang", "Jumlah stok:", minvalue=0)
        harga = simpledialog.askinteger("Tambah Barang", "Harga barang:", minvalue=0)
        if stok is None or harga is None:
            return
        barang = {"id": max([b["id"] for b in self.data], default=1000) + 1,
                  "nama": nama, "kategori": "Umum", "stok": stok, "harga": harga}
        self.data.append(barang)
        self.tampil()

    def hapus(self):
        pilihan = self.tabel.selection()
        if not pilihan:
            messagebox.showwarning("Peringatan", "Pilih barang yang akan dihapus.")
            return
        id_barang = int(self.tabel.item(pilihan[0], "values")[0])
        self.data = [b for b in self.data if b["id"] != id_barang]
        self.tampil()

    def urutkan(self):
        self.data = bubble_sort(self.data, "stok")
        self.tampil()

    def cari(self):
        kata = simpledialog.askstring("Cari Barang", "Masukkan ID atau nama:")
        if kata:
            hasil = linear_search(self.data, kata)
            self.tampil(hasil)
            if not hasil:
                messagebox.showinfo("Hasil Pencarian", "Barang tidak ditemukan.")

    def laporan(self):
        jumlah = len(self.data)
        total = sum(b["stok"] * b["harga"] for b in self.data)
        kritis = sum(1 for b in self.data if b["stok"] <= 5)
        messagebox.showinfo("Laporan Gudang",
            f"Jumlah jenis barang: {jumlah}\nTotal nilai stok: {rupiah(total)}\nStok kritis: {kritis}")

if __name__ == "__main__":
    root = tk.Tk()
    GudangApp(root)
    root.mainloop()
