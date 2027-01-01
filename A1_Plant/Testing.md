
---

### Panduan Uji Proyek A1 (`arsip_cli.c`) di Kali Linux

**1. Persiapan & Kompilasi**
Salin [arsip_cli.c](<file:///c:/Users/Asus/OneDrive/Documents/Rencana%20Studi/Semester%205/KESIS/Proyek/A1_Plant/arsip_cli.c>) ke Kali Linux, lalu jalankan di terminal:

```bash
mkdir -p docs
echo "Panduan akademik kampus" > docs/panduan_akademik.txt
gcc -Wall -Wextra arsip_cli.c -o arsip_cli
./arsip_cli
```

**2. Uji Fitur Normal**

* Menu `3` → tampil daftar dokumen di `./docs/`.
* Menu `2` → ketik `panduan_akademik.txt` → isi file tampil.
* Menu `1` → ketik nama pendek (misal `Budi`) → nama berubah, status tetap `USER`.
* Menu `4` → akses ditolak karena status masih `USER`.

**3. Uji 3 Kerentanan (Sesuai [Kunci_Jawaban_A1.md](<file:///c:/Users/Asus/OneDrive/Documents/Rencana%20Studi/Semester%205/KESIS/Proyek/A1_Plant/Kunci_Jawaban_A1.md>))**

1. **CWE-121 (Buffer Overflow):** Menu `1` → masukkan 49 huruf `A`:
   ```text
   AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
   ```

   *Hasil:* Status akun di banner berubah dari `USER` menjadi **`ADMIN`**.
2. **CWE-22 (Path Traversal):** Menu `2` → masukkan:
   ```text
   ../../etc/passwd
   ```

   *Hasil:* Isi `/etc/passwd` tampil di layar.
3. **CWE-78 (OS Command Injection):** Setelah menjadi `ADMIN`, pilih Menu `4` → masukkan:
   ```text
   127.0.0.1;id
   ```

   *Hasil:* `ping` berjalan diikuti output perintah `id`.

---

### Yang Harus Dilengkapi untuk 17 Desember 2026

- [ ] **Verifikasi kompilasi & 3 exploit** di Kali Linux berjalan lancar tanpa error/crash.
- [ ] **Siapkan 2 berkas untuk diserahkan ke dosen:**
  1. **Kode Program:** [arsip_cli.c](<file:///c:/Users/Asus/OneDrive/Documents/Rencana%20Studi/Semester%205/KESIS/Proyek/A1_Plant/arsip_cli.c>) *(sesuaikan nama file jika dosen memberi format khusus)*.
  2. **Kunci Jawaban:** [Kunci_Jawaban_A1.md](<file:///c:/Users/Asus/OneDrive/Documents/Rencana%20Studi/Semester%205/KESIS/Proyek/A1_Plant/Kunci_Jawaban_A1.md>) *(export ke PDF/Word jika dosen meminta format dokumen)*.
- [ ] **Pastikan kunci jawaban hanya diserahkan ke dosen** (jangan dibagikan ke kelompok lain).
