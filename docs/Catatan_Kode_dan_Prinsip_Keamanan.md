# Catatan Kode Sebelum, Sesudah, dan Prinsip Keamanan

Dokumen ini berisi potongan kode perbaikan terpisah per celah dari `kelompok3.c` ke `kelompok3_patched.c`. Isi tiap bagian siap langsung disalin ke Google Docs (**Bab 2.6, 3.6, 4.6, dan 5.6**).

---

## 1. Untuk Bab 2.6 — Celah Utama #1: Autentikasi Lemah (`CWE-287`)

- **Kode Sebelum Perbaikan (`kelompok3.c`, baris 97–100):**
```c
static int validasi_kode_agen(const char *kode) {
    size_t n = 4;
    return strncmp(kode, KODE_AGEN_RESMI, n) == 0;
}
```

- **Kode Sesudah Perbaikan (`kelompok3_patched.c`):**
```c
static int banding_konstan(const char *a, const char *b) {
    size_t len_a = strlen(a);
    size_t len_b = strlen(b);
    unsigned char beda = (len_a != len_b) ? 1U : 0U;
    size_t min_len = (len_a < len_b) ? len_a : len_b;

    for (size_t i = 0; i < min_len; i++) {
        beda |= (unsigned char)(a[i] ^ b[i]);
    }
    return beda == 0U;
}

static int validasi_kode_agen(const char *kode) {
    const char *kode_resmi = getenv("KODE_AGEN_RESMI");
    if (kode_resmi == NULL || kode_resmi[0] == '\0') {
        return 0;
    }
    if (kode == NULL || kode[0] == '\0') {
        return 0;
    }
    return banding_konstan(kode, kode_resmi);
}
```

- **Prinsip Keamanan yang Dipakai:**
  1. **Validasi Penuh (Exact Full-Length Match):** Memeriksa panjang dan seluruh karakter kode, sehingga potongan awal seperti `AG26` selalu ditolak.
  2. **Perbandingan Waktu Konstan (*Constant-Time Comparison*):** Menghindari penghentian awal saat karakter pertama salah agar waktu respons tidak membocorkan informasi tebakan.
  3. **Gagal Tertutup (*Fail-Closed*):** Jika variabel lingkungan `KODE_AGEN_RESMI` belum diatur atau kosong, login otomatis ditolak.

---

## 2. Untuk Bab 3.6 — Celah Utama #2: Angka Meluap / Integer Overflow (`CWE-190`)

- **Kode Sebelum Perbaikan (`kelompok3.c`, baris 148–151 dan 170–177):**
```c
static int hitung_total(int harga_per_tiket, int jumlah_tiket) {
    int total = harga_per_tiket * jumlah_tiket;
    return total;
}

/* di dalam pesan_tiket: */
printf("Jumlah tiket: ");
p->jumlah_tiket = baca_int();
if (p->jumlah_tiket <= 0) {
    printf(">> Jumlah tiket tidak valid.\n");
    return;
}

p->total_bayar = hitung_total(p->harga_per_tiket, p->jumlah_tiket);
```

- **Kode Sesudah Perbaikan (`kelompok3_patched.c`):**
```c
static int hitung_total(int harga_per_tiket, int jumlah_tiket, int *out_total) {
    if (out_total == NULL || harga_per_tiket <= 0 || jumlah_tiket <= 0) {
        return 0;
    }
    if (jumlah_tiket > INT_MAX / harga_per_tiket) {
        return 0;
    }
    *out_total = harga_per_tiket * jumlah_tiket;
    return 1;
}

/* di dalam pesan_tiket: */
printf("Jumlah tiket: ");
if (baca_int(&jumlah_tiket) != 1 || jumlah_tiket <= 0 || jumlah_tiket > MAKS_KURSI) {
    kursi_terisi[kursi - 1] = 0;
    printf(">> Jumlah tiket tidak valid (batas 1-%d tiket).\n", MAKS_KURSI);
    return;
}

if (!hitung_total(p->harga_per_tiket, jumlah_tiket, &p->total_bayar)) {
    kursi_terisi[kursi - 1] = 0;
    printf(">> Perhitungan total melebihi batas integer.\n");
    return;
}
p->jumlah_tiket = jumlah_tiket;
```

- **Prinsip Keamanan yang Dipakai:**
  1. **Pemeriksaan Batas Input (*Boundary Checking*):** Jumlah tiket dibatasi antara `1` sampai `MAKS_KURSI` (`48`), sehingga nilai ekstrem langsung ditolak.
  2. **Pencegahan Overflow Sebelum Operasi (*Pre-Multiplication Overflow Check*):** Membandingkan `jumlah_tiket > INT_MAX / harga_per_tiket` sebelum mengalikan agar tidak terjadi *undefined behavior* pada tipe `int`.
  3. **Penguraian Angka Aman (*Safe Integer Parsing*) dan Pemulihan State:** Mengganti `atoi()` dengan `strtol()` (dengan cek `errno`, `endptr`, `INT_MIN..INT_MAX`) dan membatalkan status kursi terisi jika validasi tiket gagal.

---

## 3. Untuk Bab 4.6 — Celah Utama #3: Kebocoran Data Sensitif (`CWE-200`)

- **Kode Sebelum Perbaikan (`kelompok3.c`, baris 204–207):**
```c
    if (cetak_detail) {
        printf("No Kartu       : %s\n", p->no_kartu);
        printf("Kode Otorisasi : %s\n", p->kode_otorisasi);
    }
```

- **Kode Sesudah Perbaikan (`kelompok3_patched.c`):**
```c
static void samarkan_kartu(const char *kartu, char *out, size_t out_sz) {
    size_t len = strlen(kartu);
    char akhir[5];

    if (len < 4) {
        snprintf(out, out_sz, "****");
        return;
    }
    memcpy(akhir, kartu + len - 4, 4);
    akhir[4] = '\0';
    snprintf(out, out_sz, "****-****-****-%s", akhir);
}

/* di dalam cetak_status: */
    if (cetak_detail) {
        printf("No Kartu       : %s\n", p->no_kartu_masked);
        printf("Kode Otorisasi : [TERSEMBUNYI - INTERNAL]\n");
    }
```

- **Prinsip Keamanan yang Dipakai:**
  1. **Penyamaran Data (*Data Masking*):** Hanya 4 digit terakhir nomor kartu yang ditampilkan ke layar pengguna.
  2. **Minimalisasi Data (*Data Minimization*):** Program tidak menyimpan nomor kartu utuh di dalam `struct Pesanan` dan langsung menghapus buffer input sementara dari memori (`hapus_memori`).
  3. **Pembatasan Informasi (*Least Disclosure*) dan Cek Kepemilikan:** Kode otorisasi internal tidak lagi dicetak ke pengguna akhir, dan `cek_status_pembayaran` memeriksa bahwa pesanan memang milik akun yang sedang login.

---

## 4. Untuk Bab 5.6 — Temuan Tambahan: Kredensial Tertanam di Kode (`CWE-798`)

- **Kode Sebelum Perbaikan (`kelompok3.c`, baris 18, 38–42, dan 181):**
```c
static const char *KODE_AGEN_RESMI = "AG26-RESV-5F7C-9821";

static Pengguna daftar_pengguna[] = {
    { "budi",  "budi123",  0 },
    { "sari",  "sari2026",  0 },
    { "kasir", "kasir!pwd", 0 },
};

/* di dalam pesan_tiket: */
snprintf(p->kode_otorisasi, sizeof(p->kode_otorisasi), "AUTH-%04d-OK", 2026);
```

- **Kode Sesudah Perbaikan (`kelompok3_patched.c`):**
```c
/* Kredensial dibaca dari variabel lingkungan saat program dijalankan */
const char *env_user = getenv("APP_USER");
const char *env_pass = getenv("APP_PASS");
const char *kode_resmi = getenv("KODE_AGEN_RESMI");

/* Token otorisasi dibuat acak dari /dev/urandom */
static int buat_kode_otorisasi(char *out, size_t out_sz) {
    unsigned char acak[PANJANG_TOKEN_ACAK];
    FILE *fp;
    size_t n;

    if (out == NULL || out_sz < (PANJANG_TOKEN_ACAK * 2 + 1)) {
        return 0;
    }
    fp = fopen("/dev/urandom", "rb");
    if (fp == NULL) {
        return 0;
    }
    n = fread(acak, 1, sizeof(acak), fp);
    fclose(fp);
    if (n != sizeof(acak)) {
        hapus_memori(acak, sizeof(acak));
        return 0;
    }

    for (size_t i = 0; i < sizeof(acak); i++) {
        snprintf(out + (i * 2), out_sz - (i * 2), "%02X", acak[i]);
    }
    hapus_memori(acak, sizeof(acak));
    return 1;
}
```

- **Prinsip Keamanan yang Dipakai:**
  1. **Pemisahan Rahasia dari Kode (*Externalized Secrets Management*):** Menghapus seluruh kode akses dan kata sandi polos dari kode sumber serta file biner dengan memindahkannya ke konfigurasi runtime (`getenv`).
  2. **Token Acak Kriptografis (*CSPRNG Token Generation*):** Mengganti kode otorisasi statis dengan nilai acak 64-bit (16 karakter heksadesimal) dari `/dev/urandom` sehingga tidak dapat ditebak.
  3. **Pembersihan Memori (*Sensitive Memory Zeroization*):** Menimpa buffer kata sandi, nomor kartu sementara, dan byte acak di stack dengan nilai nol setelah selesai dipakai.
  4. **Catatan Produksi:** Untuk sistem nyata, kata sandi pengguna sebaiknya disimpan di basis data dalam bentuk *hash* ber-*salt* (seperti Argon2id atau bcrypt), bukan sebagai teks polos di variabel lingkungan.

---

## 5. Draf Singkat untuk Bab 3.4, 3.5, 5.4, dan 5.5

- **Bab 3.4 (Dampak `CWE-190`):** Pengguna dapat memanipulasi total pembayaran menjadi angka negatif (misalnya 40.000 tiket menghasilkan `Rp -2094967296`) atau jauh lebih murah melalui efek putaran angka (*wrap-around*, misalnya 78.091 tiket).
- **Bab 3.5 (Mitigasi `CWE-190`):** Batasi jumlah maksimum tiket per pesanan, cek potensi luapan angka sebelum perkalian (`INT_MAX / harga_per_tiket`), dan ganti `atoi()` dengan `strtol()` yang memvalidasi batas.
- **Bab 5.4 (Dampak `CWE-798`):** Siapa pun yang memiliki file biner program dapat langsung membaca kode akses agen resmi, kata sandi akun pelanggan, dan pola kode otorisasi hanya menggunakan perintah `strings`.
- **Bab 5.5 (Mitigasi `CWE-798`):** Hapus semua rahasia tertulis dari kode sumber, muat kredensial dari variabel lingkungan atau penyimpanan rahasia terpisah, gunakan *hash* kata sandi di produksi, dan buat kode otorisasi secara acak dari `/dev/urandom`.
