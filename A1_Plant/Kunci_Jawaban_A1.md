# Kunci Jawaban A1 (Plant) — 12S3105 System Security

**Anggota Kelompok:**
- Kelvin Yohannes Putra (12S24018)
- Maxwell Avinda Rumahorbo (12S24037)
- Enjel Ayuti Napitupulu (12S24056)

**Berkas Program:** `arsip_cli.c` (218 baris)  
**Kompilasi (Linux):**
```bash
gcc arsip_cli.c -o arsip_cli
./arsip_cli
```

**Skenario Program:**  
Aplikasi CLI **Sistem Arsip & Layanan Kampus** yang memiliki fitur ubah nama tampilan, membaca dokumen panduan di folder `./docs/`, melihat daftar dokumen, dan diagnostik konektivitas server (khusus Admin).

---

## Ringkasan 3 Kerentanan

| No | Kategori CWE (Tabel L1) | Nama Kerentanan | Lokasi Baris (`arsip_cli.c`) | Dampak |
|---|---|---|---|---|
| 1 | `CWE-121` (Kategori Memori) | Stack-based Buffer Overflow | Baris 11–15, **89–90** | Eskalasi hak akses (`USER` menjadi `ADMIN`) |
| 2 | `CWE-22` | Path Traversal | Baris **120–126** | Membaca berkas sembarang (*Arbitrary File Read*) |
| 3 | `CWE-78` | OS Command Injection | Baris **175–177** | Eksekusi perintah sistem (*Command Execution*) |

---

## Detail & Cara Eksploitasi

### 1. Stack-based Buffer Overflow (`CWE-121`)
* **Lokasi:** `arsip_cli.c` baris **11–15** (definisi `struct UserSession`) dan baris **90** (`strcpy(session->display_name, temp_name);` di fungsi `update_display_name`).
* **Penyebab:**  
  `temp_name` menampung hingga 128 byte, sedangkan `session->display_name` hanya berukuran 48 byte dan langsung diikuti oleh field `int role` di dalam `struct UserSession`. Penggunaan `strcpy` tanpa memeriksa batas ukuran menyebabkan input berlebih menimpa nilai `session->role`.
* **Cara Eksploitasi (Privilege Escalation):**
  1. Jalankan `./arsip_cli`. Status awal pada banner adalah `USER`.
  2. Pilih menu `1` (*Ubah Nama Tampilan*).
  3. Masukkan string sepanjang **49 karakter** (misalnya `AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA`).
  4. Byte ke-49 menimpa LSB dari `session->role` sehingga nilainya bukan lagi `0` (`ROLE_USER`).
  5. Pada tampilan banner berikutnya, status berubah menjadi **`ADMIN`**, sehingga menu `4` (*Diagnostik Server*) kini dapat diakses.

---

### 2. Path Traversal (`CWE-22`)
* **Lokasi:** `arsip_cli.c` baris **120–126** (fungsi `view_document`), khususnya penggabungan path `snprintf(filepath, sizeof(filepath), "docs/%s", filename);` (baris **125**) dan `fopen(filepath, "r");` (baris **126**).
* **Penyebab:**  
  Program hanya memblokir path absolut yang diawali `'/'` (baris 120), tetapi tidak memvalidasi atau membersihkan urutan `../` (*dot-dot-slash*).
* **Cara Eksploitasi (Arbitrary File Read):**
  1. Pastikan folder `docs/` ada di direktori kerja (atau tidak harus ada jika `../` keluar dari `docs/` — catatan: di Linux, `fopen("docs/../../etc/passwd", "r")` tetap membutuhkan direktori `docs/` ada agar traversal `docs/..` valid; jika `docs/` belum ada, buat dengan `mkdir -p docs` sesuai skenario folder arsip `./docs/`).
  2. Pilih menu `2` (*Baca Dokumen Panduan*).
  3. Masukkan payload:
     ```text
     ../../etc/passwd
     ```
     (atau `../../../etc/passwd` tergantung kedalaman direktori).
  4. Program membuka dan mencetak isi `/etc/passwd` ke layar.

---

### 3. OS Command Injection (`CWE-78`)
* **Lokasi:** `arsip_cli.c` baris **175–177** (fungsi `server_diagnostics`), khususnya `snprintf(cmd, sizeof(cmd), "ping -c 1 %s", host);` (baris **175**) dan `status = system(cmd);` (baris **177**).
* **Penyebab:**  
  Fungsi `is_valid_host_length` (baris 141–152) hanya memeriksa panjang input (`1–64`) dan menolak spasi (`isspace`), namun tidak memfilter metakarakter shell seperti `;`, `|`, `&`, `$()`, atau `${IFS}`. Input kemudian langsung diteruskan ke `system()`.
* **Cara Eksploitasi (OS Command Execution):**
  1. Lakukan eksploitasi #1 terlebih dahulu agar status menjadi `ADMIN`.
  2. Pilih menu `4` (*Diagnostik Server*).
  3. Masukkan payload tanpa spasi, misalnya:
     ```text
     127.0.0.1;id
     ```
     Atau untuk membaca berkas menggunakan `${IFS}` sebagai pengganti spasi:
     ```text
     127.0.0.1;cat${IFS}/etc/passwd
     ```
  4. Program menjalankan `ping -c 1 127.0.0.1` lalu mengeksekusi perintah `id` / `cat /etc/passwd` di shell Linux.
