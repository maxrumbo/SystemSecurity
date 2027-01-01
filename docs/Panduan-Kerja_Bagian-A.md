# Panduan Kerja dan Kerangka Laporan — Proyek Bagian A

Dokumen ini adalah pegangan utama tim untuk menyelesaikan pengumpulan **Proyek - Bagian A: Eksploitasi**.

Dokumen dibagi menjadi dua bagian besar:

- **Bagian Pertama:** Panduan kerja tim, pembagian tugas, dan aturan pengumpulan.
- **Bagian Kedua:** Kerangka laporan yang akan dipindahkan ke Google Docs lalu diekspor menjadi PDF.

---

# BAGIAN PERTAMA: PANDUAN KERJA TIM

## 1. Gambaran Umum Pengumpulan Ini

- **Nama tugas di Ecourse:** Proyek - Bagian A: Eksploitasi
- **Batas waktu:** Minggu, 10 Januari 2027, pukul 20.00 WIB
- **Program target:** `kelompok3.c` (Aplikasi Reservasi Tiket)
- **Inti tugas:**
  1. Menemukan celah keamanan pada program `kelompok3.c`.
  2. Membuktikan bahwa celah tersebut benar-benar bisa disalahgunakan di Kali Linux.
  3. Memperbaiki program `kelompok3.c` agar celah tersebut tertutup.
  4. Membuktikan bahwa serangan yang sama sudah gagal pada program versi perbaikan.

---

## 2. Daftar File Akhir yang Dikumpulkan

Semua hasil kerja dikemas menjadi **1 file `.zip`** (contoh nama: `Kelompok_BagianA_Eksploitasi.zip`) dengan isi berikut:

1. **Laporan dalam format PDF** — hasil ekspor dari Google Docs.
2. **Program C versi perbaikan** (`kelompok3_patched.c`) — program yang sudah aman dan bisa dikompilasi ulang.
3. **Skrip uji serangan otomatis** (contoh: `poc_kelompok3.py`) — skrip pembuktian serangan untuk semua celah.

---

## 3. Urutan Kerja dari Awal Sampai Selesai

1. **Maxwell** membuat skrip uji serangan otomatis dan program perbaikan (`kelompok3_patched.c`).
2. **Maxwell** menjalankan uji serangan serta uji ulang di Kali Linux untuk **Celah #2** dan **Temuan Tambahan**, lalu menyimpan tangkapan layarnya.
3. **Enjel** memindahkan **Bagian Kedua (Kerangka Laporan)** dari dokumen ini ke Google Docs, lalu membagikan akses edit ke Maxwell dan Kelvin.
4. **Kelvin** mengompilasi program asli dan program perbaikan di Kali Linux, menjalankan skrip serangan otomatis, lalu menyimpan tangkapan layar untuk **Celah #1**.
5. **Enjel** menjalankan uji serangan serta uji ulang di Kali Linux untuk **Celah #3**, lalu menyimpan tangkapan layarnya.
6. **Maxwell, Kelvin, dan Enjel** mengisi bagian laporan masing-masing beserta tangkapan layar di Google Docs.
7. **Enjel** memeriksa kelengkapan laporan, mengekspor Google Docs menjadi PDF, lalu membungkus PDF, `kelompok3_patched.c`, dan skrip serangan ke dalam 1 file `.zip` untuk dikumpulkan di Ecourse.

---

## 4. Pembagian Tugas dan Hasil Setiap Anggota

| Anggota                                       | Tugas Utama                                                                                                                                                                                                                                                   | Hasil yang Harus Diserahkan                                                                                                                                                                                                                               |
| :-------------------------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | :-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Maxwell Avinda Rumahorbo** (12S24037) | 1. Membuat skrip uji serangan otomatis.2. Membuat kode perbaikan lengkap (`kelompok3_patched.c`).3. Menyiapkan potongan kode sebelum dan sesudah perbaikan beserta prinsip keamanannya.4. Menguji Celah #2 (`CWE-190`) dan Temuan Tambahan (`CWE-798`). | 1. File skrip uji serangan otomatis.2. File `kelompok3_patched.c`.3. Catatan kode sebelum dan sesudah untuk semua celah.4. Tangkapan layar uji berhasil dan uji ulang gagal untuk Celah #2 dan Temuan Tambahan.5. Isian Bab 3 dan Bab 5 di Google Docs. |
| **Kelvin Yohannes Putra** (12S24018)    | 1. Mengompilasi program asli dan versi perbaikan di Kali Linux.2. Menjalankan dan mengecek ulang skrip uji serangan otomatis.3. Menguji Celah #1 (`CWE-287`).                                                                                               | 1. Tangkapan layar uji berhasil (program asli) dan uji ulang gagal (program perbaikan) untuk Celah #1.2. Catatan hasil pengujian skrip otomatis.3. Isian Bab 2 di Google Docs.                                                                            |
| **Enjel Ayuti Napitupulu** (12S24056)   | 1. Menguji Celah #3 (`CWE-200`).2. Memindahkan kerangka laporan ke Google Docs.3. Merapikan laporan akhir dan membuat paket pengumpulan.                                                                                                                    | 1. Tangkapan layar uji berhasil dan uji ulang gagal untuk Celah #3.2. Isian Bab 4, Bab 1, dan Bab 6 di Google Docs.3. File laporan PDF hasil ekspor Google Docs.4. 1 file `.zip` siap unggah ke Ecourse.                                                |

---

## 5. Aturan Wajib Tangkapan Layar Terminal

Setiap tangkapan layar terminal wajib memenuhi semua aturan berikut:

1. **Tampilkan nama lengkap, NIM, dan tanggal** di layar terminal sebelum menjalankan program atau skrip.
   - Contoh perintah di Kali Linux:
     ```bash
     echo "Nama Lengkap - NIM - $(date)"
     ```
2. **Harus ada dua jenis tangkapan layar** untuk setiap celah:
   - **Tangkapan layar pertama:** serangan **berhasil** pada program asli (`kelompok3.c`).
   - **Tangkapan layar kedua:** serangan **gagal** pada program perbaikan (`kelompok3_patched.c`).
3. **Tulisan harus terbaca jelas** (jangan terlalu kecil atau terpotong).
4. Bukti tanpa nama mahasiswa dapat membuat nilai bagian terkait menjadi **nol**.

---

## 6. Petunjuk Khusus Enjel (Google Docs sampai File Kumpul)

Lakukan langkah ini secara berurutan:

1. Buat dokumen baru di **Google Docs**.
2. Salin seluruh isi mulai dari judul **"# LAPORAN BAGIAN A: EKSPLOITASI DAN PERBAIKAN PROGRAM"** sampai selesai di Bagian Kedua dokumen ini.
3. Klik tombol **Bagikan**, lalu beri akses **Editor** kepada Maxwell dan Kelvin.
4. Setelah Maxwell dan Kelvin selesai mengisi bagian mereka, pastikan tidak ada tulisan `[ISI ...]` atau `[TEMPEL ...]` yang tersisa.
5. Unduh dokumen menjadi PDF lewat menu **File → Download → PDF Document (.pdf)**.
6. Buat 1 folder berisi:
   - File laporan PDF tersebut.
   - File `kelompok3_patched.c` dari Maxwell.
   - File skrip uji serangan otomatis dari Maxwell.
7. Kompres folder tersebut menjadi **1 file `.zip`**, lalu unggah ke Ecourse sebelum **10 Januari 2027, pukul 20.00 WIB**.

---

## 7. Daftar Periksa Sebelum Mengumpulkan

- [ ] Nama lengkap, NIM, dan tanggal terlihat di setiap tangkapan layar terminal.
- [ ] Semua 3 celah utama dan 1 temuan tambahan sudah dibahas lengkap.
- [ ] Setiap celah punya tangkapan layar serangan berhasil **dan** uji ulang gagal.
- [ ] Perbaikan kode ditulis terpisah untuk masing-masing celah.
- [ ] Bagian catatan kerja anggota dan pernyataan penggunaan alat bantu AI sudah diisi.
- [ ] File `kelompok3_patched.c` sudah bisa dikompilasi di Kali Linux tanpa error.
- [ ] File `.zip` berisi laporan PDF, `kelompok3_patched.c`, dan skrip uji serangan otomatis.

---

---

# BAGIAN KEDUA: KERANGKA LAPORAN (UNTUK GOOGLE DOCS)

*(Enjel mulai menyalin ke Google Docs dari baris di bawah ini)*

---

# LAPORAN BAGIAN A: EKSPLOITASI DAN PERBAIKAN PROGRAM

- **Mata Kuliah:** 12S3105 - System Security
- **Tugas:** Proyek - Bagian A (A2 Eksploitasi dan A3 Perbaikan)
- **File Target:** `kelompok3.c` (Sistem Reservasi Tiket)
- **Tanggal Pengumpulan:** [ISI TANGGAL PENGUMPULAN]

### Anggota Kelompok

| No | Nama Lengkap             | NIM      |
| :-: | :----------------------- | :------- |
| 1 | Kelvin Yohannes Putra    | 12S24018 |
| 2 | Maxwell Avinda Rumahorbo | 12S24037 |
| 3 | Enjel Ayuti Napitupulu   | 12S24056 |

---

## Bab 1. Ringkasan Program Target

*(Penanggung jawab: Enjel)*

### 1.1 Deskripsi Singkat Program

Program `kelompok3.c` adalah aplikasi baris perintah (CLI) **Sistem Reservasi Tiket** sepanjang 274 baris. Fitur utamanya meliputi login pelanggan, login mitra agen, memilih kursi, memesan tiket, dan mengecek status pembayaran.

### 1.2 Cara Menjalankan di Kali Linux

Perintah kompilasi dan menjalankan program asli:

```bash
gcc -O2 -o reservasi_tiket kelompok3.c
./reservasi_tiket
```

Perintah kompilasi dan menjalankan program perbaikan:

```bash
gcc -O2 -o reservasi_tiket_patched kelompok3_patched.c
./reservasi_tiket_patched
```

### 1.3 Ringkasan Temuan Celah Keamanan

| No | Kode CWE    | Nama Celah (Bahasa Sederhana)                                        | Lokasi Baris di `kelompok3.c` | Jenis Temuan    |
| :-: | :---------- | :------------------------------------------------------------------- | :------------------------------ | :-------------- |
| 1 | `CWE-287` | Autentikasi Lemah (masuk agen cukup 4 huruf awal)                    | Baris 97–100                   | Celah Utama #1  |
| 2 | `CWE-190` | Angka Meluap / *Integer Overflow* (total harga jadi minus)         | Baris 148–151 dan 170–177     | Celah Utama #2  |
| 3 | `CWE-200` | Kebocoran Data Sensitif (nomor kartu dan kode internal tampil penuh) | Baris 204–207 dan 218–224     | Celah Utama #3  |
| 4 | `CWE-798` | Kata Sandi dan Kode Rahasia Tertanam di Kode Program                 | Baris 18, 38–42, dan 181       | Temuan Tambahan |

---

## Bab 2. Celah Utama #1 — Autentikasi Lemah (`CWE-287`)

*(Penanggung jawab uji dan tangkapan layar: Kelvin | Penanggung jawab kode perbaikan: Maxwell)*

### 2.1 Lokasi Kode dan Penyebab

- **Fungsi:** `validasi_kode_agen` pada baris **97–100**.
- **Penyebab:** Program hanya mencocokkan **4 huruf pertama** dari kode agen (`AG26`), bukan seluruh isi kode resmi (`AG26-RESV-5F7C-9821`).

### 2.2 Langkah Uji Serangan

1. Jalankan program asli (`./reservasi_tiket`).
2. Pilih menu `2` (*Login mitra agen*).
3. Masukkan kode palsu yang hanya diawali 4 huruf benar, misalnya `AG26`.
4. Amati bahwa program langsung mengizinkan masuk ke mode mitra agen.

### 2.3 Bukti Tangkapan Layar Serangan Berhasil

[TEMPEL TANGKAPAN LAYAR KELVIN DI SINI — harus tampak nama Kelvin, NIM, tanggal, dan pesan `Mode mitra agen aktif`]

### 2.4 Dampak yang Terjadi

[ISI PENJELASAN SINGKAT: misalnya siapa pun bisa masuk sebagai mitra agen tanpa kode lengkap dan mendapat harga lebih murah]

### 2.5 Cara Pencegahan (Mitigasi)

[ISI PENJELASAN SINGKAT: bandingkan seluruh isi kode sampai akhir karakter, bukan hanya sebagian awal]

### 2.6 Perbaikan Kode dan Prinsip Keamanan

- **Kode Sebelum Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE ASLI validasi_kode_agen DARI MAXWELL]
  ```
- **Kode Sesudah Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE PERBAIKAN validasi_kode_agen DARI MAXWELL]
  ```
- **Prinsip Keamanan yang Dipakai:**
  [ISI PENJELASAN PRINSIP KEAMANAN DARI MAXWELL]

### 2.7 Bukti Tangkapan Layar Uji Ulang Gagal

[TEMPEL TANGKAPAN LAYAR KELVIN DI SINI — jalankan ulang input `AG26` pada versi perbaikan, harus tampak nama Kelvin, NIM, tanggal, dan pesan kode ditolak]

---

## Bab 3. Celah Utama #2 — Angka Meluap / Integer Overflow (`CWE-190`)

*(Penanggung jawab penuh: Maxwell)*

### 3.1 Lokasi Kode dan Penyebab

- **Fungsi:** `hitung_total` (baris **148–151**) dan `pesan_tiket` (baris **170–177**).
- **Penyebab:** Program hanya menolak jumlah tiket `<= 0` tanpa batas maksimum, lalu mengalikan harga dan jumlah tiket dengan tipe angka terbatas (`int`). Jika jumlah tiket sangat besar, hasil perkalian melewati batas dan berubah menjadi angka negatif atau sangat kecil.

### 3.2 Langkah Uji Serangan

1. Jalankan program asli (`./reservasi_tiket`).
2. Login sebagai pelanggan (`budi` / `budi123`).
3. Pilih menu `2` (*Pesan tiket*), isi nama pemesan, dan pilih kursi yang kosong (misal `1`).
4. Pada bagian `Jumlah tiket:`, masukkan angka sangat besar (misal `40000` atau `78091`).
5. Amati nilai `Total` pada ringkasan pesanan.

### 3.3 Bukti Tangkapan Layar Serangan Berhasil

[TEMPEL TANGKAPAN LAYAR MAXWELL DI SINI — harus tampak nama Maxwell, NIM, tanggal, dan total harga menjadi minus atau sangat kecil]

### 3.4 Dampak yang Terjadi

[ISI PENJELASAN SINGKAT: pengguna bisa memanipulasi total pembayaran menjadi negatif atau jauh lebih murah dari harga seharusnya]

### 3.5 Cara Pencegahan (Mitigasi)

[ISI PENJELASAN SINGKAT: batasi jumlah maksimum tiket per pesanan dan cek potensi luapan angka sebelum melakukan perkalian]

### 3.6 Perbaikan Kode dan Prinsip Keamanan

- **Kode Sebelum Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE ASLI hitung_total DAN pesan_tiket DARI MAXWELL]
  ```
- **Kode Sesudah Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE PERBAIKAN hitung_total DAN pesan_tiket DARI MAXWELL]
  ```
- **Prinsip Keamanan yang Dipakai:**
  [ISI PENJELASAN PRINSIP KEAMANAN DARI MAXWELL]

### 3.7 Bukti Tangkapan Layar Uji Ulang Gagal

[TEMPEL TANGKAPAN LAYAR MAXWELL DI SINI — jalankan ulang input angka besar pada versi perbaikan, harus tampak nama Maxwell, NIM, tanggal, dan input ditolak]

---

## Bab 4. Celah Utama #3 — Kebocoran Data Sensitif (`CWE-200`)

*(Penanggung jawab uji dan tangkapan layar: Enjel | Penanggung jawab kode perbaikan: Maxwell)*

### 4.1 Lokasi Kode dan Penyebab

- **Fungsi:** `cetak_status` (baris **204–207**) dan `cek_status_pembayaran` (baris **218–224**).
- **Penyebab:** Nomor kartu pembayaran (`no_kartu`) dan kode otorisasi internal (`kode_otorisasi`) dicetak apa adanya tanpa disamarkan hanya dengan menjawab `y`.

### 4.2 Langkah Uji Serangan

1. Jalankan program asli (`./reservasi_tiket`), login, dan buat 1 pesanan tiket (catat kode pesanan, misal `TRX-10000`).
2. Pilih menu `3` (*Cek status pembayaran*).
3. Masukkan kode pesanan tersebut.
4. Pada pertanyaan `Cetak struk detail? (y/t):`, ketik `y`.
5. Amati bahwa seluruh nomor kartu dan kode otorisasi internal tampil di layar.

### 4.3 Bukti Tangkapan Layar Serangan Berhasil

[TEMPEL TANGKAPAN LAYAR ENJEL DI SINI — harus tampak nama Enjel, NIM, tanggal, serta nomor kartu penuh dan kode otorisasi]

### 4.4 Dampak yang Terjadi

[ISI PENJELASAN SINGKAT: data pembayaran pelanggan dan kode internal sistem dapat terbaca bebas oleh pihak yang tidak berhak]

### 4.5 Cara Pencegahan (Mitigasi)

[ISI PENJELASAN SINGKAT: samarkan sebagian besar digit nomor kartu dan jangan tampilkan kredensial internal ke layar pengguna]

### 4.6 Perbaikan Kode dan Prinsip Keamanan

- **Kode Sebelum Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE ASLI cetak_status DARI MAXWELL]
  ```
- **Kode Sesudah Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE PERBAIKAN cetak_status DARI MAXWELL]
  ```
- **Prinsip Keamanan yang Dipakai:**
  [ISI PENJELASAN PRINSIP KEAMANAN DARI MAXWELL]

### 4.7 Bukti Tangkapan Layar Uji Ulang Gagal

[TEMPEL TANGKAPAN LAYAR ENJEL DI SINI — jalankan ulang cek status detail pada versi perbaikan, harus tampak nama Enjel, NIM, tanggal, dan nomor kartu sudah disamarkan serta kode internal tidak tampil]

---

## Bab 5. Temuan Tambahan — Kredensial Tertanam di Kode (`CWE-798`)

*(Penanggung jawab penuh: Maxwell)*

### 5.1 Lokasi Kode dan Penyebab

- **Lokasi:** `KODE_AGEN_RESMI` (baris **18**), `daftar_pengguna` (baris **38–42**), dan `kode_otorisasi` (baris **181**).
- **Penyebab:** Kode akses agen, kata sandi pelanggan, dan pola kode otorisasi ditulis langsung secara polos di dalam kode program sehingga mudah dibaca dari file hasil kompilasi.

### 5.2 Langkah Uji Serangan

1. Jalankan perintah berikut di Kali Linux pada file hasil kompilasi program asli:
   ```bash
   strings reservasi_tiket | grep -E "AG26|budi123|sari2026|kasir!pwd|AUTH-"
   ```
2. Amati bahwa seluruh kode rahasia dan kata sandi terbaca jelas tanpa perlu mengetahui kode sumber.

### 5.3 Bukti Tangkapan Layar Serangan Berhasil

[TEMPEL TANGKAPAN LAYAR MAXWELL DI SINI — harus tampak nama Maxwell, NIM, tanggal, dan teks rahasia yang terbaca dari perintah `strings`]

### 5.4 Dampak yang Terjadi

[ISI PENJELASAN SINGKAT: siapa pun yang memiliki file aplikasi dapat langsung mengetahui kode agen resmi dan kata sandi pengguna lain]

### 5.5 Cara Pencegahan (Mitigasi)

[ISI PENJELASAN SINGKAT: jangan menyimpan kata sandi polos di kode; pindahkan ke variabel lingkungan atau simpan dalam bentuk acak/hash]

### 5.6 Perbaikan Kode dan Prinsip Keamanan

- **Kode Sebelum Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE ASLI KODE_AGEN_RESMI / daftar_pengguna DARI MAXWELL]
  ```
- **Kode Sesudah Perbaikan:**
  ```c
  [TEMPEL POTONGAN KODE PERBAIKAN DARI MAXWELL]
  ```
- **Prinsip Keamanan yang Dipakai:**
  [ISI PENJELASAN PRINSIP KEAMANAN DARI MAXWELL]

### 5.7 Bukti Tangkapan Layar Uji Ulang Gagal

[TEMPEL TANGKAPAN LAYAR MAXWELL DI SINI — jalankan ulang perintah `strings` pada file perbaikan, harus tampak nama Maxwell, NIM, tanggal, dan rahasia tidak lagi terbaca polos]

---

## Bab 6. Lampiran

### 6.1 Skrip Uji Serangan Otomatis (PoC)

- **Nama file skrip:** [ISI NAMA FILE SKRIP DARI MAXWELL]
- **Cara menjalankan:**
  ```bash
  [ISI PERINTAH MENJALANKAN SKRIP]
  ```
- **Tangkapan layar hasil pengujian skrip otomatis oleh Kelvin:**
  [TEMPEL TANGKAPAN LAYAR KELVIN DI SINI — harus tampak nama Kelvin, NIM, dan tanggal]

### 6.2 Catatan Kerja Masing-Masing Anggota

| Nama Anggota             | NIM      | Pekerjaan yang Dilakukan        |
| :----------------------- | :------- | :------------------------------ |
| Kelvin Yohannes Putra    | 12S24018 | [ISI SINGKAT PEKERJAAN KELVIN]  |
| Maxwell Avinda Rumahorbo | 12S24037 | [ISI SINGKAT PEKERJAAN MAXWELL] |
| Enjel Ayuti Napitupulu   | 12S24056 | [ISI SINGKAT PEKERJAAN ENJEL]   |

### 6.3 Pernyataan Penggunaan Alat Bantu AI

| Bagian Pekerjaan                           | Bentuk Bantuan AI                                                                 |
| :----------------------------------------- | :-------------------------------------------------------------------------------- |
| [Contoh: Analisis awal & kerangka laporan] | [Contoh: Membantu menyusun kerangka laporan, skrip uji, atau draf perbaikan kode] |
| [Tambahkan jika ada lagi]                  | [ISI JELAS BAGIAN YANG DIBANTU]                                                   |
