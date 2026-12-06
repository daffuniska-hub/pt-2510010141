## 1. Masalah dan pengguna

pegawai Gudang memeriksa inventaris satu per satu: pegawai gudang cek barang dan jumlah stoknya pegawai gudang
menghitung total barang pada inventaris, stok berkurang. Di akhir hari pegawai gudang ingin tahu total
stok barang. Pengguna: satu pegawai gudang, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu barang)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `namabarang[MAKS_STOK]` | `string` | nama barang | tidak |
| `jumlahstok[MAKS_STOK]` | `int` | jumlah stok tersedia tiap barang | ya, bertambah saat barang masuk dan berkurang saat barang keluar |
| `harga[MAKS_STOK]` | `int` | harga satuan | ya, berkurang saat dibeli |
| `jumlah_barang` | `int` | banyaknya barang aktif yang terpakai (6 dari kapasitas 8) | tidak |

## 3. Bagan hierarki

```
main
 |- bacaBulat             (tingkat 2, dipakai juga oleh BarangMasuk & BarangKeluar)
 |- TampilkanStok         (tingkat 1)
 |- BarangMasuk           (tingkat 1)
 |    |- TampilkanStok
 |    |- bacaBulat
 |    |- cetakLaporanMasuk (tingkat 2)
 |- BarangKeluar          (tingkat 1)
 |    |- TampilkanStok
 |    |- bacaBulat
 |    |- cetakLaporanKeluar (tingkat 2)
 |- TampilStokTipis        (tingkat 1)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat stok, barang masuk, barang keluar, stok menipis, selesai | - | `0` | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `TampilkanStok(namabarang, jumlahstok, harga, jumlahbarang)` | Mencetak daftar barang bernomor beserta harga dan jumlah stok aktif | larik `const` dan jumlah barang aktif | `void` | 2 |
| `BarangMasuk(namabarang, jumlahstok, harga, jumlahbarang)` | Mencatat barang masuk berulang, mencetak laporan, dan menambah stok | `jumlahstok` diubah (tanpa `const`); lainnya `const`/nilai | `void` | 3 |
| `BarangKeluar(namabarang, jumlahstok, harga, jumlahbarang)` | Mencatat barang keluar berulang sesuai sisa stok, mencetak laporan, dan mengurangi stok | `jumlahstok` diubah (tanpa `const`); lainnya `const`/nilai | `void` | 3 |
| `TampilStokTipis(namabarang, jumlahstok, harga, jumlahbarang)` | Menampilkan daftar barang aktif yang stoknya berada di bawah batas aman | larik `const` dan jumlah barang aktif | `void` | 2 |
| `cetakLaporanMasuk(nama, harga, masuk, jumlahbarang)` | Mencetak rincian barang yang masuk beserta subtotal dan total nilainya | tiga larik `const` dan jumlah barang aktif | `int` total | 3 |
| `cetakLaporanKeluar(nama, harga, keluar, jumlahbarang)` | Mencetak rincian barang yang keluar beserta subtotal dan total nilainya | tiga larik `const` dan jumlah barang aktif | `int` total | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): main lengkap, semua fungsi berupa stub. Program berhasil di-build, dijalankan, dan semua pilihan menu (1–4 dan 0) dapat dipilih.
2. Tahap 2: bacaBulat, TampilkanStok, dan TampilStokTipis dirinci. Menu lihat stok (1) dan stok menipis (4) berfungsi sesuai data aktif.
3. Tahap 3: BarangMasuk, BarangKeluar, cetakLaporanMasuk, dan cetakLaporanKeluar dirinci. Seluruh menu bekerja dan diuji dengan skenario masukan (contoh_masukan.txt).

## 6. Uji yang direncanakan

- Barang masuk (menu 2): Masukkan 10 Beras (14000) dan 5 Susu (25000): laporan menunjukkan subtotal dan total 265000, lalu stok Beras menjadi 60 dan stok Susu menjadi 30.

- Barang keluar normal & melebihi sisa stok (menu 3): Keluarkan 10 Beras (stok awal 50 -> 40); lalu coba keluarkan 100 pada Gula (stok 35): ditolak karena melebihi batas sisa lalu masukkan 35 hingga habis dan coba pilih Gula lagi: muncul pesan stok habis.

- Input tidak valid (abc atau luar rentang): Ketik abc atau angka di luar rentang pada pilihan menu/nomor barang: ditolak oleh bacaBulat, buffer dibersihkan, tidak terjadi loop tak berujung, dan program meminta input ulang sampai valid.

- Cek stok menipis (menu 4): Setelah stok suatu barang dikurangi hingga kurang dari 5 (misalnya Telur atau barang lain di bawah 5), pilih menu 4: barang tersebut tampil pada daftar stok menipis (atau muncul pesan tidak ada stok menipis jika semua stok minimal 5).
