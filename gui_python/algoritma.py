# Algoritma sederhana: Bubble Sort dan Linear Search

def bubble_sort(data, kolom, turun=False):
    hasil = data[:]
    for i in range(len(hasil) - 1):
        for j in range(len(hasil) - 1 - i):
            if (hasil[j][kolom] < hasil[j + 1][kolom]) == turun:
                hasil[j], hasil[j + 1] = hasil[j + 1], hasil[j]
    return hasil

def linear_search(data, kata):
    hasil = []
    for barang in data:
        if kata.lower() in str(barang["id"]).lower() or kata.lower() in barang["nama"].lower():
            hasil.append(barang)
    return hasil
