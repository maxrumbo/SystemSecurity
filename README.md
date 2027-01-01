# 12S3105 — System Security Project (2026/2027)

Repositori kerja tim untuk proyek mata kuliah **12S3105 - System Security** (Tahap **A1 Plant** dan **A2/A3 Eksploitasi & Perbaikan**).

## Anggota Kelompok

| No | Nama Lengkap | NIM |
| :-: | :--- | :--- |
| 1 | Kelvin Yohannes Putra | 12S24018 |
| 2 | Maxwell Avinda Rumahorbo | 12S24037 |
| 3 | Enjel Ayuti Napitupulu | 12S24056 |

## Struktur Repositori

```text
.
├── A1_Plant/                       # Tahap A1: program rentan buatan tim & kunci jawaban
│   ├── arsip_cli.c                 # Aplikasi CLI Sistem Arsip & Layanan Kampus
│   ├── Kunci_Jawaban_A1.md         # Analisis & eksploitasi (CWE-121, CWE-22, CWE-78)
│   ├── Kunci_Jawaban_A1.pdf
│   └── Testing.md                  # Panduan uji A1 di Kali Linux
├── A2_A3_Eksploitasi/              # Tahap A2/A3: target kelompok3.c, patch, PoC & bukti uji
│   ├── kelompok3.c                 # Program target asli (Sistem Reservasi Tiket v1.0)
│   ├── kelompok3_patched.c         # Program versi perbaikan (v1.1)
│   ├── poc_kelompok3.py            # Skrip uji serangan otomatis (PoC)
│   └── screenshots/                # 4 bukti tangkapan layar terminal Kali (CWE-190 & CWE-798)
├── docs/                           # Dokumen spesifikasi, panduan tim, dan catatan perbaikan
│   ├── Deskripsi_Proyek_2026_2027.pdf
│   ├── Panduan-Kerja_Bagian-A.md
│   ├── Checklist_Kerja_Maxwell.md
│   └── Catatan_Kode_dan_Prinsip_Keamanan.md
├── .gitignore
└── README.md
```

## Ringkasan Celah Keamanan

### Tahap A1 (`A1_Plant/arsip_cli.c`)

| Kode CWE | Kerentanan | Dampak |
| :--- | :--- | :--- |
| `CWE-121` | Stack-based Buffer Overflow | Eskalasi hak akses (`USER` → `ADMIN`) |
| `CWE-22` | Path Traversal | Pembacaan file sembarang |
| `CWE-78` | OS Command Injection | Eksekusi perintah sistem |

### Tahap A2/A3 (`A2_A3_Eksploitasi/kelompok3.c` → `kelompok3_patched.c`)

| Kode CWE | Kerentanan | Status Perbaikan |
| :--- | :--- | :--- |
| `CWE-287` | Autentikasi lemah (prefix 4 karakter `AG26`) | Perbandingan panjang penuh waktu konstan (`banding_konstan`) & fail-closed |
| `CWE-190` | Integer overflow pada perhitungan total tiket | Validasi batas tiket (`1–48`), cek pra-perkalian, dan `strtol()` |
| `CWE-200` | Kebocoran nomor kartu & kode otorisasi internal | Masking kartu (`****-****-****-XXXX`), penghapusan data penuh di memori, & cek kepemilikan |
| `CWE-798` | Kredensial & token statis tertanam di kode/biner | Dipindah ke environment variable & token acak dari `/dev/urandom` |

## Cara Menjalankan A2/A3 di Kali Linux

```bash
cd A2_A3_Eksploitasi

# Kompilasi program asli dan perbaikan
gcc -O2 -o reservasi_tiket kelompok3.c
gcc -O2 -Wall -Wextra -o reservasi_tiket_patched kelompok3_patched.c

# Jalankan skrip uji serangan otomatis (env diatur otomatis oleh skrip)
python3 poc_kelompok3.py
```

Untuk menjalankan `./reservasi_tiket_patched` secara manual:

```bash
export KODE_AGEN_RESMI="AG26-RESV-5F7C-9821"
export APP_USER="budi"
export APP_PASS="budi123"
./reservasi_tiket_patched
```

Untuk pengecekan `strings` (`CWE-798`), gunakan kutip tunggal agar bash tidak mengekspansi `!p`:

```bash
strings reservasi_tiket | grep -E 'AG26|budi123|sari2026|kasir!pwd|AUTH-'
strings reservasi_tiket_patched | grep -E 'AG26|budi123|sari2026|kasir!pwd|AUTH-'
```

> **Catatan:** Repositori ini bersifat **private** karena menyimpan kunci jawaban tahap A1 (`A1_Plant/Kunci_Jawaban_A1.*`).
