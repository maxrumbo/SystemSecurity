#!/usr/bin/env python3
"""
Skrip Uji Pembuktian (PoC) Otomatis — Proyek Bagian A (kelompok3.c)
Menguji 3 celah utama (CWE-287, CWE-190, CWE-200) dan 1 temuan tambahan (CWE-798)
terhadap program asli (./reservasi_tiket) dan versi perbaikan (./reservasi_tiket_patched).

Cara menjalankan di Kali Linux:
    gcc -O2 -o reservasi_tiket kelompok3.c
    gcc -O2 -Wall -Wextra -o reservasi_tiket_patched kelompok3_patched.c
    python3 poc_kelompok3.py
"""

import os
import re
import subprocess
import sys

BIN_ASLI = "./reservasi_tiket"
BIN_PATCHED = "./reservasi_tiket_patched"

DEMO_AGENT_CODE = "AG26-RESV-5F7C-9821"
DEMO_USER = "budi"
DEMO_PASS = "budi123"
DEMO_CARD = "4111222233334444"
MASKED_CARD = "****-****-****-4444"

SECRET_MARKERS = [
    DEMO_AGENT_CODE,
    DEMO_PASS,
    "sari2026",
    "kasir!pwd",
    "AUTH-",
]


def buat_env_patched():
    env = os.environ.copy()
    env["KODE_AGEN_RESMI"] = DEMO_AGENT_CODE
    env["APP_USER"] = DEMO_USER
    env["APP_PASS"] = DEMO_PASS
    return env


def jalankan(binary, stdin_data, env=None):
    hasil = subprocess.run(
        [binary],
        input=stdin_data,
        text=True,
        capture_output=True,
        timeout=5,
        env=env,
    )
    return hasil.stdout + hasil.stderr, hasil.returncode


def cari_string_rahasia(binary_path):
    with open(binary_path, "rb") as f:
        data = f.read()
    teks_ascii = re.findall(rb"[ -~]{4,}", data)
    gabungan = "\n".join(item.decode("ascii", errors="ignore") for item in teks_ascii)
    ditemukan = [marker for marker in SECRET_MARKERS if marker in gabungan]
    return ditemukan


def cetak_judul(judul):
    print("\n" + "=" * 68)
    print(judul)
    print("=" * 68)


def uji_cwe_287(binary, env=None):
    # Bypass login mitra agen hanya dengan 4 karakter awal "AG26"
    payload = "2\nAG26\n4\n"
    output, _ = jalankan(binary, payload, env=env)
    berhasil_bypass = "Mode mitra agen aktif" in output
    return berhasil_bypass, output


def uji_cwe_287_kode_lengkap(binary, env=None):
    payload = f"2\n{DEMO_AGENT_CODE}\n4\n"
    output, _ = jalankan(binary, payload, env=env)
    return "Mode mitra agen aktif" in output


def uji_cwe_190(binary, jumlah_tiket, env=None):
    payload = (
        f"1\n{DEMO_USER}\n{DEMO_PASS}\n"
        f"2\nMaxwell\n1\n{jumlah_tiket}\n{DEMO_CARD}\n"
        f"4\n"
    )
    output, _ = jalankan(binary, payload, env=env)
    cocok = re.search(r"Total\s*:\s*Rp\s*(-?\d+)", output)
    if cocok:
        total = int(cocok.group(1))
        harga_normal = 55000 * jumlah_tiket
        terjadi_overflow = (total < 0) or (total < harga_normal)
        return terjadi_overflow, total, output
    return False, None, output


def uji_cwe_200(binary, env=None):
    payload = (
        f"1\n{DEMO_USER}\n{DEMO_PASS}\n"
        f"2\nEnjel\n2\n2\n{DEMO_CARD}\n"
        f"3\nTRX-10000\ny\n"
        f"4\n"
    )
    output, _ = jalankan(binary, payload, env=env)
    bocor_kartu = DEMO_CARD in output
    bocor_auth = "AUTH-" in output
    sudah_disamarkan = MASKED_CARD in output
    return (bocor_kartu or bocor_auth), bocor_kartu, bocor_auth, sudah_disamarkan, output


def main():
    if not os.path.isfile(BIN_ASLI) or not os.path.isfile(BIN_PATCHED):
        print("Berkas program belum lengkap. Kompilasi dulu dengan perintah:")
        print("  gcc -O2 -o reservasi_tiket kelompok3.c")
        print("  gcc -O2 -Wall -Wextra -o reservasi_tiket_patched kelompok3_patched.c")
        sys.exit(1)

    env_patched = buat_env_patched()
    ringkasan = []

    # 1. CWE-287 — Autentikasi Lemah
    cetak_judul("[1] CWE-287 — Autentikasi Lemah (Bypass Kode Agen 'AG26')")
    bypass_asli, _ = uji_cwe_287(BIN_ASLI)
    bypass_patch, _ = uji_cwe_287(BIN_PATCHED, env=env_patched)
    normal_agen_patch = uji_cwe_287_kode_lengkap(BIN_PATCHED, env=env_patched)
    print(f"Program asli     : {'RENTAN (bypass berhasil)' if bypass_asli else 'TIDAK RENTAN'}")
    print(f"Program perbaikan: {'AMAN (AG26 ditolak)' if not bypass_patch else 'MASIH RENTAN'}")
    print(f"Fungsi normal    : {'BERJALAN (kode lengkap diterima)' if normal_agen_patch else 'GAGAL'}")
    ringkasan.append(("CWE-287", bypass_asli, not bypass_patch and normal_agen_patch))

    # 2. CWE-190 — Integer Overflow
    cetak_judul("[2] CWE-190 — Integer Overflow (Jumlah Tiket Ekstrem)")
    ovf_asli_neg, total_neg, _ = uji_cwe_190(BIN_ASLI, 40000)
    ovf_asli_wrap, total_wrap, _ = uji_cwe_190(BIN_ASLI, 78091)
    ovf_patch, total_patch, out_patch_190 = uji_cwe_190(BIN_PATCHED, 40000, env=env_patched)
    ditolak_patch = (not ovf_patch) and (
        "Jumlah tiket tidak valid" in out_patch_190
        or "melebihi batas" in out_patch_190
    )
    print(f"Program asli (40000 tiket)     : total = Rp {total_neg} -> {'RENTAN (negatif)' if ovf_asli_neg else 'TIDAK RENTAN'}")
    print(f"Program asli (78091 tiket)     : total = Rp {total_wrap} -> {'RENTAN (wrap-around)' if ovf_asli_wrap else 'TIDAK RENTAN'}")
    print(f"Program perbaikan (40000 tiket): {'AMAN (ditolak)' if ditolak_patch else f'MASIH RENTAN (total={total_patch})'}")
    ringkasan.append(("CWE-190", ovf_asli_neg or ovf_asli_wrap, ditolak_patch))

    # 3. CWE-200 — Kebocoran Informasi Sensitif
    cetak_judul("[3] CWE-200 — Kebocoran Nomor Kartu dan Kode Otorisasi")
    bocor_asli, kartu_a, auth_a, _, _ = uji_cwe_200(BIN_ASLI)
    bocor_patch, kartu_p, auth_p, masked_p, _ = uji_cwe_200(BIN_PATCHED, env=env_patched)
    print(f"Program asli     : bocor kartu={kartu_a}, bocor AUTH={auth_a} -> {'RENTAN' if bocor_asli else 'AMAN'}")
    print(f"Program perbaikan: bocor kartu={kartu_p}, bocor AUTH={auth_p}, disamarkan={masked_p} -> {'AMAN' if (not bocor_patch and masked_p) else 'MASIH RENTAN'}")
    ringkasan.append(("CWE-200", bocor_asli, (not bocor_patch) and masked_p))

    # 4. CWE-798 — Kredensial Tertanam di Kode/Biner
    cetak_judul("[4] CWE-798 — Kredensial Tertanam di Biner (Analisis Strings)")
    temuan_asli = cari_string_rahasia(BIN_ASLI)
    temuan_patch = cari_string_rahasia(BIN_PATCHED)
    print(f"Program asli     : ditemukan {len(temuan_asli)} rahasia -> {temuan_asli}")
    print(f"Program perbaikan: ditemukan {len(temuan_patch)} rahasia -> {temuan_patch}")
    ringkasan.append(("CWE-798", len(temuan_asli) > 0, len(temuan_patch) == 0))

    # Ringkasan akhir
    cetak_judul("RINGKASAN HASIL PENGUJIAN")
    print(f"{'Celah':<10} | {'Program Asli':<18} | {'Program Perbaikan':<18}")
    print("-" * 54)
    for nama, rentan_asli, aman_patch in ringkasan:
        status_asli = "TERBUKTI RENTAN" if rentan_asli else "CEK ULANG"
        status_patch = "AMAN (TERTUTUP)" if aman_patch else "CEK ULANG"
        print(f"{nama:<10} | {status_asli:<18} | {status_patch:<18}")


if __name__ == "__main__":
    main()
