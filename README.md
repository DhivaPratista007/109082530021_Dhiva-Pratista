# Proyeksi Penjualan Produk Viral: Perpangkatan Naif vs Perpangkatan Cepat

Tugas Besar Analisis Algoritma. Membandingkan efisiensi algoritma **perpangkatan naif (iteratif, O(n))** dan **perpangkatan cepat (rekursif, O(log n))** untuk memproyeksikan pertumbuhan penjualan produk viral memakai model eksponensial **P(t) = P0 × r^t**, berdasarkan *Amazon Products Dataset 2023* (Kaggle).

## Anggota Kelompok

| Nama | NIM | Peran |
|---|---|---|
| [Nama 1] | [NIM] | Data dan algoritma inti |
| [Nama 2] | [NIM] | Laju pertumbuhan, proyeksi, web, repositori |
| [Nama 3] | [NIM] | Poster Canva dan dokumentasi |

## Struktur Repositori

```
proyeksi-penjualan-viral/
├── src/main.cpp        # program utama (algoritma, dataset, pengukuran waktu)
├── web/template.html   # template halaman web (grafik interaktif)
├── data/               # taruh amazon_products.csv di sini (tidak ikut di-commit)
├── hasil/              # output program (laporan.html, runtime.csv, proyeksi.csv)
└── README.md
```

## Cara Menjalankan

Butuh compiler C++17 (g++ 9 atau lebih baru).

```bash
g++ -O2 -std=c++17 src/main.cpp -o app
./app            # Windows: app.exe
```

Jalankan dari folder utama repositori. Program akan menanyakan:

1. Path dataset, misalnya `data/amazon_products.csv` (Enter untuk memakai nilai default).
2. Penjualan awal P0.
3. Horizon waktu T (bulan).

Lalu buka **`hasil/laporan.html`** di browser untuk melihat grafik running time dan grafik proyeksi penjualan.

## Dataset

Unduh dari Kaggle: <https://www.kaggle.com/datasets/asaniczka/amazon-products-dataset-2023-1-4m-products>, lalu simpan sebagai `data/amazon_products.csv`.

## Metode

1. **Laju pertumbuhan.** Untuk tiap produk, `g = boughtInLastMonth / reviews` (maks. 1). Baris kosong, non-angka, dan nilai ≤ 0 dibuang, dengan maksimal 10.000 sampel. Faktor pertumbuhan `r = 1 + median(g)`.
2. **Proyeksi.** `P(t) = P0 × r^t`, dengan `r^t` dihitung memakai perpangkatan cepat.
3. **Uji kebenaran.** Hasil perpangkatan naif dan cepat dibandingkan untuk t = 0..T.
4. **Running time.** Diukur pada n = 1, 10, 20, 50, 100, 500, 1000, 2000, 5000, 10000. Tiap pengukuran diulang berkali-kali lalu dirata-rata.

## Analisis Kompleksitas

| Algoritma | Relasi | Kelas |
|---|---|---|
| Naif (iteratif) | T(n) = n perkalian | **O(n)** |
| Cepat (rekursif) | T(n) = T(n/2) + O(1) | **O(log n)** |

## Fitur Web (hasil/laporan.html)

- Grafik perbandingan running time naif vs cepat (skala linear/logaritmik).
- Tabel running time dan rasio kecepatan.
- Grafik proyeksi penjualan interaktif (ubah P0, r, dan T).

## Referensi

- Levitin, A. *Introduction to the Design and Analysis of Algorithms*.
- Cormen, T. H., et al. *Introduction to Algorithms*.
- Amazon Products Dataset 2023, Kaggle (asaniczka).
