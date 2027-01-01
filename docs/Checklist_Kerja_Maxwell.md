# Daftar Kerja Berurutan — Maxwell Avinda Rumahorbo (12S24037)

Dokumen ini adalah patokan langkah demi langkah khusus untuk tugas **Maxwell** pada pengumpulan **Proyek - Bagian A: Eksploitasi** (program target: `kelompok3.c`, batas waktu: **10 Januari 2027, pukul 20.00 WIB**).

---

## 1. Ringkasan Hasil yang Wajib Jadi

Di akhir pekerjaan ini, Maxwell harus menghasilkan 5 hal berikut:

1. File kode perbaikan lengkap: `kelompok3_patched.c`.
2. File skrip uji serangan otomatis: `poc_kelompok3.py`.
3. Catatan potongan kode **sebelum** dan **sesudah** perbaikan beserta prinsip keamanannya (untuk Bab 2.6, 3.6, 4.6, dan 5.6).
4. **4 tangkapan layar terminal** di Kali Linux (semua wajib menampilkan nama, NIM, dan tanggal).
5. Isian lengkap di Google Docs untuk bagian Maxwell.

---

## 2. Urutan Langkah Kerja

Kerjakan berurutan dari langkah 1 sampai langkah 7:

- [x] **Langkah 1 — Buat file perbaikan kode (`kelompok3_patched.c`)**
  - Tutup 3 celah utama (`CWE-287`, `CWE-190`, `CWE-200`) dan 1 temuan tambahan (`CWE-798`).
  - Pastikan semua fitur normal aplikasi reservasi tiket tetap berjalan baik.

- [x] **Langkah 2 — Buat skrip uji serangan otomatis (`poc_kelompok3.py`)**
  - Skrip harus otomatis menguji semua celah pada program asli (`reservasi_tiket`) dan versi perbaikan (`reservasi_tiket_patched`).
  - Pastikan skrip mudah dijalankan oleh Kelvin dan dosen di Kali Linux.

- [x] **Langkah 3 — Siapkan catatan kode sebelum, sesudah, dan prinsip keamanan**
  - Tersimpan di `Catatan_Kode_dan_Prinsip_Keamanan.md`, terpisah untuk masing-masing celah:
    - Celah #1 (`CWE-287` — `validasi_kode_agen`)
    - Celah #2 (`CWE-190` — `hitung_total` dan `pesan_tiket`)
    - Celah #3 (`CWE-200` — `cetak_status`)
    - Temuan Tambahan (`CWE-798` — `KODE_AGEN_RESMI`, `daftar_pengguna`, dan `kode_otorisasi`)

- [x] **Langkah 4 — Kompilasi kedua program di Kali Linux**
  - Salin `kelompok3.c`, `kelompok3_patched.c`, dan `poc_kelompok3.py` ke satu folder di Kali Linux (`~/Projects/kelompok3`).
  - Kompilasi keduanya dengan `gcc -O2` dan pastikan tidak ada error.

- [x] **Langkah 5 — Uji dan ambil 4 tangkapan layar terminal di Kali Linux**
  - Tampilkan identitas dan tanggal di terminal sebelum setiap pengujian.
  - Ambil 4 tangkapan layar sesuai daftar pada **Bagian 4** (tersimpan di `screenshots/` lokal dan `~/Projects/kelompok3/screenshots/` di Kali).

- [x] **Langkah 6 — Kirim file kerja ke grup tim**
  - Bagikan `kelompok3_patched.c`, `poc_kelompok3.py`, `Catatan_Kode_dan_Prinsip_Keamanan.md`, dan 4 tangkapan layar ke grup agar Kelvin bisa lanjut pengujian dan Enjel bisa menyusun laporan & `.zip` akhir.

- [ ] **Langkah 7 — Isi bagian Maxwell di Google Docs**
  - Isi semua slot pada **Bagian 5** setelah Enjel membagikan tautan Google Docs.
  - Periksa ulang agar tidak ada tulisan `[ISI ...]` atau `[TEMPEL ...]` yang tersisa di bagian Maxwell.

---

## 3. Perintah Siap Pakai di Kali Linux

### 3.1 Identitas Wajib (Jalankan Sebelum Setiap Tangkapan Layar)
```bash
echo "Maxwell Avinda Rumahorbo - 12S24037 - $(date)"
```

### 3.2 Kompilasi Program Asli dan Perbaikan
```bash
gcc -O2 -o reservasi_tiket kelompok3.c
gcc -O2 -Wall -Wextra -o reservasi_tiket_patched kelompok3_patched.c
```

### 3.2b Atur Variabel Lingkungan (Wajib untuk Uji Manual Program Perbaikan)
```bash
export KODE_AGEN_RESMI="AG26-RESV-5F7C-9821"
export APP_USER="budi"
export APP_PASS="budi123"
```
*(Untuk `python3 poc_kelompok3.py`, variabel ini sudah otomatis diatur oleh skrip. Kirim perintah `export` ini ke Kelvin dan Enjel juga saat membagikan file.)*

### 3.3 Uji Celah #2 (`CWE-190`) — Manual
Jalankan program, lalu masukkan urutan berikut:
1. Pilih `1` (*Login pelanggan*).
2. Username: `budi`, Password: `budi123`.
3. Pilih `2` (*Pesan tiket*).
4. Nama pemesan: `Maxwell`, Nomor kursi: `1`.
5. Jumlah tiket: `40000` *(atau `78091`)*.
6. Pada program asli, lanjut isi nomor kartu (misal `1234567812345678`) dan lihat nilai `Total` menjadi negatif atau sangat kecil.
7. Pada program perbaikan, pastikan input `40000` langsung ditolak.

### 3.4 Uji Temuan Tambahan (`CWE-798`)
Pada program asli:
```bash
strings reservasi_tiket | grep -E 'AG26|budi123|sari2026|kasir!pwd|AUTH-'
```

Pada program perbaikan:
```bash
strings reservasi_tiket_patched | grep -E 'AG26|budi123|sari2026|kasir!pwd|AUTH-'
```
*(Gunakan tanda kutip tunggal agar bash tidak mengekspansi `!p` sebagai history expansion.)*

### 3.5 Menjalankan Skrip Otomatis (`poc_kelompok3.py`)
```bash
python3 poc_kelompok3.py
```

---

## 4. Daftar Tangkapan Layar Wajib Maxwell (Total: 4 Gambar)

Pastikan di setiap gambar terlihat nama **Maxwell Avinda Rumahorbo**, NIM **12S24037**, dan tanggal:

1. **Gambar 1 (`CWE-190` — Berhasil):** Program asli menampilkan total harga menjadi minus atau sangat kecil.
2. **Gambar 2 (`CWE-190` — Gagal):** Program perbaikan menolak jumlah tiket berlebih.
3. **Gambar 3 (`CWE-798` — Berhasil):** Perintah `strings` pada program asli menampilkan kode agen atau kata sandi polos.
4. **Gambar 4 (`CWE-798` — Gagal):** Perintah `strings` pada program perbaikan tidak lagi menampilkan kode agen atau kata sandi polos.

---

## 5. Bagian yang Diisi Maxwell di Google Docs

| Bagian di Google Docs | Isi yang Dimasukkan Maxwell |
| :--- | :--- |
| **Bab 2.6** | Potongan kode sebelum, sesudah, dan prinsip keamanan untuk `CWE-287`. |
| **Bab 3 (3.1 – 3.7)** | Seluruh penjelasan `CWE-190`, kode sebelum/sesudah, prinsip keamanan, serta **Gambar 1** dan **Gambar 2**. |
| **Bab 4.6** | Potongan kode sebelum, sesudah, dan prinsip keamanan untuk `CWE-200`. |
| **Bab 5 (5.1 – 5.7)** | Seluruh penjelasan `CWE-798`, kode sebelum/sesudah, prinsip keamanan, serta **Gambar 3** dan **Gambar 4**. |
| **Bab 6.1** | Nama file `poc_kelompok3.py` dan perintah menjalankannya (`python3 poc_kelompok3.py`). |
| **Bab 6.2** | Ringkasan pekerjaan Maxwell pada tabel catatan kerja anggota. |
| **Bab 6.3** | Catatan bagian yang dibantu AI (jika menggunakan AI). |

---

## 6. File yang Dikirim ke Grup Tim

Kirim 2 file berikut ke grup setelah **Langkah 1**, **Langkah 2**, dan **Langkah 4** selesai:

1. `kelompok3_patched.c`
2. `poc_kelompok3.py`
