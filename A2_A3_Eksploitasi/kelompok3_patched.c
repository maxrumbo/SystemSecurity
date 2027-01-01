/*
 * Sistem Reservasi Tiket (Versi Perbaikan Keamanan)
 * Menutup: CWE-287, CWE-190, CWE-200, dan CWE-798.
 *
 * Kompilasi  : gcc -O2 -Wall -Wextra -o reservasi_tiket_patched kelompok3_patched.c
 * Konfigurasi:
 *   export KODE_AGEN_RESMI="<kode_agen>"
 *   export APP_USER="<username_pelanggan>"
 *   export APP_PASS="<password_pelanggan>"
 * Menjalankan: ./reservasi_tiket_patched
 */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_KURSI              48
#define MAKS_PESANAN            32
#define PANJANG_BARIS           64
#define HARGA_AGEN              45000
#define HARGA_PELANGGAN         55000
#define PANJANG_KARTU_MIN       13
#define PANJANG_KARTU_MAKS      19
#define PANJANG_TOKEN_ACAK      8

typedef struct {
    char kode_pesanan[16];
    char pemilik[24];
    char nama_pemesan[24];
    int  jumlah_tiket;
    int  harga_per_tiket;
    int  total_bayar;
    char no_kartu_masked[24];
    char kode_otorisasi[24];
    int  lunas;
} Pesanan;

static Pesanan arsip_pesanan[MAKS_PESANAN];
static int     jumlah_pesanan = 0;

static char kursi_terisi[MAKS_KURSI];

/* ---------- utilitas ---------- */

static void hapus_memori(void *buf, size_t n) {
    volatile unsigned char *p = (volatile unsigned char *)buf;
    while (n > 0) {
        *p++ = 0;
        n--;
    }
}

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

static int baca_baris(char *buf, size_t n) {
    if (buf == NULL || n == 0) {
        return 0;
    }
    if (fgets(buf, (int)n, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

/* Mengembalikan: 1 = valid, 0 = input tidak valid, -1 = EOF */
static int baca_int(int *out) {
    char tmp[PANJANG_BARIS];
    char *endptr = NULL;
    long val;

    if (!baca_baris(tmp, sizeof(tmp))) {
        return -1;
    }
    if (tmp[0] == '\0') {
        return 0;
    }
    errno = 0;
    val = strtol(tmp, &endptr, 10);
    if (errno == ERANGE || endptr == tmp || *endptr != '\0') {
        return 0;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    *out = (int)val;
    return 1;
}

static void buat_kode_pesanan(char *out, size_t out_sz, int idx) {
    snprintf(out, out_sz, "TRX-%05d", 10000 + idx);
}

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

static int validasi_kartu(const char *kartu) {
    size_t len = strlen(kartu);
    if (len < PANJANG_KARTU_MIN || len > PANJANG_KARTU_MAKS) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)kartu[i])) {
            return 0;
        }
    }
    return 1;
}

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

/* ---------- autentikasi ---------- */

static int login_pelanggan(char *pengguna_aktif, size_t ukuran) {
    const char *env_user = getenv("APP_USER");
    const char *env_pass = getenv("APP_PASS");
    char u[24], p[24];
    int cocok_user, cocok_pass;

    if (env_user == NULL || env_pass == NULL ||
        env_user[0] == '\0' || env_pass[0] == '\0') {
        printf(">> Kredensial pelanggan belum dikonfigurasi (env APP_USER & APP_PASS).\n");
        return 0;
    }

    printf("Username: ");
    if (!baca_baris(u, sizeof(u))) {
        return 0;
    }
    printf("Password: ");
    if (!baca_baris(p, sizeof(p))) {
        hapus_memori(u, sizeof(u));
        return 0;
    }

    cocok_user = banding_konstan(env_user, u);
    cocok_pass = banding_konstan(env_pass, p);
    hapus_memori(p, sizeof(p));

    if (cocok_user && cocok_pass) {
        snprintf(pengguna_aktif, ukuran, "%s", u);
        printf(">> Selamat datang, %s.\n", u);
        hapus_memori(u, sizeof(u));
        return 1;
    }
    hapus_memori(u, sizeof(u));
    printf(">> Login gagal.\n");
    return 0;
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

static int login_agen(char *pengguna_aktif, size_t ukuran) {
    const char *kode_resmi = getenv("KODE_AGEN_RESMI");
    char kode[40];
    int valid;

    if (kode_resmi == NULL || kode_resmi[0] == '\0') {
        printf(">> Kode akses agen belum dikonfigurasi (env KODE_AGEN_RESMI).\n");
        return 0;
    }

    printf("Masukkan kode akses mitra agen: ");
    if (!baca_baris(kode, sizeof(kode))) {
        return 0;
    }

    valid = validasi_kode_agen(kode);
    hapus_memori(kode, sizeof(kode));

    if (valid) {
        snprintf(pengguna_aktif, ukuran, "agen");
        printf(">> Mode mitra agen aktif (harga grosir, kuota grup besar).\n");
        return 1;
    }
    printf(">> Kode akses ditolak.\n");
    return 0;
}

/* ---------- pemilihan kursi ---------- */

static void tampilkan_kursi(void) {
    printf("\nDenah kursi (X = terisi):\n");
    for (int i = 0; i < MAKS_KURSI; i++) {
        printf(" %2d%c", i + 1, kursi_terisi[i] ? 'X' : '.');
        if ((i + 1) % 8 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

static int pilih_kursi(void) {
    int k = 0;
    tampilkan_kursi();
    printf("Pilih nomor kursi (1-%d): ", MAKS_KURSI);
    if (baca_int(&k) != 1 || k < 1 || k > MAKS_KURSI) {
        printf(">> Nomor kursi tidak valid.\n");
        return -1;
    }
    if (kursi_terisi[k - 1]) {
        printf(">> Kursi sudah terisi.\n");
        return -1;
    }
    kursi_terisi[k - 1] = 1;
    return k;
}

/* ---------- transaksi ---------- */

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

static void pesan_tiket(int adalah_agen, const char *pengguna_aktif) {
    int kursi;
    int jumlah_tiket = 0;
    char kartu_tmp[32];

    if (jumlah_pesanan >= MAKS_PESANAN) {
        printf(">> Arsip pesanan penuh.\n");
        return;
    }

    Pesanan *p = &arsip_pesanan[jumlah_pesanan];
    memset(p, 0, sizeof(*p));

    printf("Nama pemesan: ");
    if (!baca_baris(p->nama_pemesan, sizeof(p->nama_pemesan)) || p->nama_pemesan[0] == '\0') {
        printf(">> Nama pemesan tidak valid.\n");
        return;
    }

    kursi = pilih_kursi();
    if (kursi < 0) {
        return;
    }

    p->harga_per_tiket = adalah_agen ? HARGA_AGEN : HARGA_PELANGGAN;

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

    printf("Nomor kartu (16 digit): ");
    if (!baca_baris(kartu_tmp, sizeof(kartu_tmp)) || !validasi_kartu(kartu_tmp)) {
        hapus_memori(kartu_tmp, sizeof(kartu_tmp));
        kursi_terisi[kursi - 1] = 0;
        printf(">> Nomor kartu tidak valid (harus 13-19 digit angka).\n");
        return;
    }
    samarkan_kartu(kartu_tmp, p->no_kartu_masked, sizeof(p->no_kartu_masked));
    hapus_memori(kartu_tmp, sizeof(kartu_tmp));

    if (!buat_kode_otorisasi(p->kode_otorisasi, sizeof(p->kode_otorisasi))) {
        kursi_terisi[kursi - 1] = 0;
        printf(">> Gagal membuat token otorisasi transaksi.\n");
        return;
    }

    snprintf(p->pemilik, sizeof(p->pemilik), "%s", pengguna_aktif);
    buat_kode_pesanan(p->kode_pesanan, sizeof(p->kode_pesanan), jumlah_pesanan);
    p->lunas = 1;

    printf("\n== Pesanan dibuat ==\n");
    printf("Kode      : %s\n", p->kode_pesanan);
    printf("Harga/tkt : Rp %d\n", p->harga_per_tiket);
    printf("Jumlah    : %d tiket\n", p->jumlah_tiket);
    printf("Total     : Rp %d\n", p->total_bayar);

    jumlah_pesanan++;
}

/* ---------- cek status ---------- */

static void cetak_status(const Pesanan *p, int cetak_detail) {
    printf("Kode Pesanan : %s\n", p->kode_pesanan);
    printf("Pemesan      : %s\n", p->nama_pemesan);
    printf("Jumlah Tiket : %d\n", p->jumlah_tiket);
    printf("Total Bayar  : Rp %d\n", p->total_bayar);
    printf("Status       : %s\n", p->lunas ? "LUNAS" : "BELUM");

    if (cetak_detail) {
        printf("No Kartu       : %s\n", p->no_kartu_masked);
        printf("Kode Otorisasi : [TERSEMBUNYI - INTERNAL]\n");
    }
}

static void cek_status_pembayaran(const char *pengguna_aktif) {
    char kode[16];
    printf("Masukkan kode pesanan: ");
    if (!baca_baris(kode, sizeof(kode))) {
        return;
    }

    for (int i = 0; i < jumlah_pesanan; i++) {
        if (strcmp(arsip_pesanan[i].kode_pesanan, kode) == 0) {
            char jawab[8];
            int cetak_detail;

            if (strcmp(arsip_pesanan[i].pemilik, pengguna_aktif) != 0) {
                printf(">> Akses ditolak: pesanan bukan milik akun ini.\n");
                return;
            }

            printf("Cetak struk detail? (y/t): ");
            if (!baca_baris(jawab, sizeof(jawab))) {
                return;
            }
            cetak_detail = ((jawab[0] == 'y' || jawab[0] == 'Y') && jawab[1] == '\0');

            printf("\n-- Status Pemesanan --\n");
            cetak_status(&arsip_pesanan[i], cetak_detail);
            return;
        }
    }
    printf(">> Pesanan tidak ditemukan.\n");
}

/* ---------- menu ---------- */

static void menu_utama(int adalah_agen, const char *pengguna_aktif) {
    for (;;) {
        int opsi = 0;
        int rc;

        printf("\n=== MENU RESERVASI TIKET ===\n");
        printf("1. Pilih kursi\n");
        printf("2. Pesan tiket\n");
        printf("3. Cek status pembayaran\n");
        printf("4. Keluar\n");
        printf("Pilih: ");
        rc = baca_int(&opsi);
        if (rc < 0) {
            break;
        }
        if (rc == 0) {
            printf(">> Opsi tidak dikenal.\n");
            continue;
        }

        if (opsi == 1) {
            pilih_kursi();
        } else if (opsi == 2) {
            pesan_tiket(adalah_agen, pengguna_aktif);
        } else if (opsi == 3) {
            cek_status_pembayaran(pengguna_aktif);
        } else if (opsi == 4) {
            break;
        } else {
            printf(">> Opsi tidak dikenal.\n");
        }
    }
}

int main(void) {
    int jenis = 0;
    int masuk = 0;
    int adalah_agen = 0;
    char pengguna_aktif[24];

    memset(pengguna_aktif, 0, sizeof(pengguna_aktif));

    printf("Sistem Reservasi Tiket v1.1 (Patched)\n");
    printf("1. Login pelanggan\n");
    printf("2. Login mitra agen\n");
    printf("Pilih jenis login: ");
    if (baca_int(&jenis) != 1) {
        printf(">> Pilihan tidak valid.\n");
        return 1;
    }

    if (jenis == 1) {
        masuk = login_pelanggan(pengguna_aktif, sizeof(pengguna_aktif));
    } else if (jenis == 2) {
        masuk = login_agen(pengguna_aktif, sizeof(pengguna_aktif));
        adalah_agen = masuk;
    } else {
        printf(">> Pilihan tidak valid.\n");
        return 1;
    }

    if (!masuk) {
        return 1;
    }

    menu_utama(adalah_agen, pengguna_aktif);
    printf("Terima kasih.\n");
    return 0;
}
