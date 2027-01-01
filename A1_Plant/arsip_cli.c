#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 128
#define MAX_PATH_LEN 256
#define ROLE_USER 0
#define ROLE_ADMIN 1

typedef struct {
    char username[32];
    char display_name[48];
    int role;
} UserSession;

static void trim_newline(char *str) {
    if (str == NULL) {
        return;
    }
    str[strcspn(str, "\r\n")] = '\0';
}

static int read_line(const char *prompt, char *buf, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    trim_newline(buf);
    return 1;
}

static int read_menu_choice(void) {
    char line[32];
    char *endptr = NULL;
    long val;

    if (!read_line("Pilih menu [1-5]: ", line, sizeof(line))) {
        return -1;
    }
    if (line[0] == '\0') {
        return -1;
    }
    val = strtol(line, &endptr, 10);
    if (*endptr != '\0') {
        return -1;
    }
    return (int)val;
}

static void init_session(UserSession *session) {
    memset(session, 0, sizeof(*session));
    snprintf(session->username, sizeof(session->username), "mahasiswa");
    snprintf(session->display_name, sizeof(session->display_name), "Pengguna Umum");
    session->role = ROLE_USER;
}

static void show_banner(const UserSession *session) {
    const char *role_label = (session->role != ROLE_USER) ? "ADMIN" : "USER";
    printf("\n========================================\n");
    printf("   SISTEM ARSIP & LAYANAN KAMPUS CLI    \n");
    printf("========================================\n");
    printf("Akun   : %s (%s)\n", session->display_name, session->username);
    printf("Status : %s\n", role_label);
    printf("----------------------------------------\n");
    printf("1. Ubah Nama Tampilan\n");
    printf("2. Baca Dokumen Panduan\n");
    printf("3. Daftar Dokumen Tersedia\n");
    printf("4. Diagnostik Server (Khusus Admin)\n");
    printf("5. Keluar\n");
    printf("----------------------------------------\n");
}

static void update_display_name(UserSession *session) {
    char temp_name[MAX_INPUT];

    printf("\n--- Ubah Nama Tampilan ---\n");
    if (!read_line("Masukkan nama tampilan baru: ", temp_name, sizeof(temp_name))) {
        printf("Gagal membaca input.\n");
        return;
    }
    if (temp_name[0] == '\0') {
        printf("Nama tampilan tidak boleh kosong.\n");
        return;
    }

    strcpy(session->display_name, temp_name);
    printf("Nama tampilan berhasil diperbarui menjadi: %s\n", session->display_name);
}

static void list_default_docs(void) {
    printf("\n--- Daftar Dokumen Panduan ---\n");
    printf("Folder arsip: ./docs/\n");
    printf("- panduan_akademik.txt\n");
    printf("- jadwal_lab.txt\n");
    printf("- tata_tertib.txt\n");
    printf("Gunakan menu 2 dan masukkan nama berkas untuk membaca.\n");
}

static void view_document(void) {
    char filename[MAX_INPUT];
    char filepath[MAX_PATH_LEN];
    char line[256];
    FILE *fp;

    printf("\n--- Baca Dokumen Panduan ---\n");
    if (!read_line("Nama berkas (misal: panduan_akademik.txt): ", filename, sizeof(filename))) {
        printf("Gagal membaca nama berkas.\n");
        return;
    }

    if (filename[0] == '\0') {
        printf("Nama berkas tidak boleh kosong.\n");
        return;
    }

    if (filename[0] == '/') {
        printf("Akses ditolak: path absolut tidak diizinkan.\n");
        return;
    }

    snprintf(filepath, sizeof(filepath), "docs/%s", filename);
    fp = fopen(filepath, "r");
    if (fp == NULL) {
        printf("Berkas '%s' tidak ditemukan atau tidak dapat dibuka.\n", filepath);
        return;
    }

    printf("\n[Isi Berkas: %s]\n", filepath);
    printf("----------------------------------------\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    printf("\n----------------------------------------\n");
    fclose(fp);
}

static int is_valid_host_length(const char *host) {
    size_t len = strlen(host);
    if (len == 0 || len > 64) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (isspace((unsigned char)host[i])) {
            return 0;
        }
    }
    return 1;
}

static void server_diagnostics(const UserSession *session) {
    char host[MAX_INPUT];
    char cmd[MAX_PATH_LEN];
    int status;

    printf("\n--- Diagnostik Konektivitas Server ---\n");
    if (session->role == ROLE_USER) {
        printf("Akses ditolak! Fitur ini hanya untuk ADMIN.\n");
        return;
    }

    if (!read_line("Masukkan hostname atau IP target: ", host, sizeof(host))) {
        printf("Gagal membaca target.\n");
        return;
    }

    if (!is_valid_host_length(host)) {
        printf("Input tidak valid: host kosong, terlalu panjang, atau mengandung spasi.\n");
        return;
    }

    snprintf(cmd, sizeof(cmd), "ping -c 1 %s", host);
    printf("Menjalankan pemeriksaan ke %s...\n", host);
    status = system(cmd);
    if (status != 0) {
        printf("Pemeriksaan selesai dengan kode status: %d\n", status);
    }
}

int main(void) {
    UserSession session;
    int running = 1;

    init_session(&session);

    while (running) {
        int choice;
        show_banner(&session);
        choice = read_menu_choice();

        switch (choice) {
            case 1:
                update_display_name(&session);
                break;
            case 2:
                view_document();
                break;
            case 3:
                list_default_docs();
                break;
            case 4:
                server_diagnostics(&session);
                break;
            case 5:
                printf("Terima kasih telah menggunakan Sistem Arsip Kampus.\n");
                running = 0;
                break;
            default:
                printf("Pilihan tidak valid. Silakan masukkan angka 1 sampai 5.\n");
                break;
        }
    }

    return 0;
}
