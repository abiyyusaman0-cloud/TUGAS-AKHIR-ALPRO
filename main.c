#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char nama[20];
    char file[40];
} Modul;

void garis(void) {
    printf("==============================================\n");
}

int bandingNama(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void bukaHalaman(const char *file) {
    char perintah[200];
#ifdef _WIN32
    snprintf(perintah, sizeof(perintah), "start \"\" \"modul\\%s\"", file);
#else
    snprintf(perintah, sizeof(perintah), "xdg-open \"modul/%s\"", file);
#endif
    system(perintah);
}

/* LINEAR SEARCH: mencari nama modul satu per satu dari awal daftar. */
void cariModul(const Modul data[], int jumlah) {
    char kata[50];
    int ditemukan = -1;

    printf("\nMasukkan nama komponen yang dicari: ");
    if (!fgets(kata, sizeof(kata), stdin)) return;
    kata[strcspn(kata, "\n")] = '\0';

    for (int i = 0; i < jumlah; i++) {
        if (bandingNama(data[i].nama, kata) == 0) {
            ditemukan = i;
            break;
        }
    }

    if (ditemukan >= 0) {
        printf("Modul %s ditemukan. Membuka browser...\n", data[ditemukan].nama);
        bukaHalaman(data[ditemukan].file);
    } else {
        printf("Modul '%s' tidak ditemukan.\n", kata);
    }
}

/* BUBBLE SORT: mengurutkan nama modul secara alfabetis A-Z. */
void urutkanModul(const Modul data[], int jumlah) {
    Modul urut[10];
    Modul sementara;
    int pilihan;

    for (int i = 0; i < jumlah; i++) urut[i] = data[i];

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - 1 - i; j++) {
            if (bandingNama(urut[j].nama, urut[j + 1].nama) > 0) {
                sementara = urut[j];
                urut[j] = urut[j + 1];
                urut[j + 1] = sementara;
            }
        }
    }

    printf("\nDAFTAR MODUL SETELAH DIURUTKAN (A-Z)\n");
    garis();
    for (int i = 0; i < jumlah; i++)
        printf("[%d] %s\n", i + 1, urut[i].nama);

    printf("\nPilih nomor modul untuk dibuka (0 untuk kembali): ");
    if (scanf("%d", &pilihan) != 1) pilihan = 0;
    while (getchar() != '\n') { }

    if (pilihan >= 1 && pilihan <= jumlah) {
        printf("Membuka modul %s di browser...\n", urut[pilihan - 1].nama);
        bukaHalaman(urut[pilihan - 1].file);
    }
}

int main(void) {
    Modul modul[] = {
        {"Resistor", "resistor.html"},
        {"Kapasitor", "kapasitor.html"},
        {"Induktor", "induktor.html"},
        {"Dioda", "dioda.html"},
        {"Transistor", "transistor.html"},
        {"LED", "led.html"},
        {"IC", "ic.html"}
    };
    int jumlah = (int)(sizeof(modul) / sizeof(modul[0]));
    char input[20];
    int pilihan;

    do {
        garis();
        printf("                 BasElearn\n");
        printf("        ELECTRONICS LEARNING SYSTEM\n");
        garis();
        printf("[1] Cari modul (Linear Search)\n");
        printf("[2] Urutkan modul A-Z (Bubble Sort)\n");
        printf("[3] Referensi YouTube\n");
        printf("[0] Keluar\n");
        garis();
        printf("Masukkan pilihan: ");

        if (!fgets(input, sizeof(input), stdin)) break;
        pilihan = atoi(input);

        switch (pilihan) {
            case 1:
                cariModul(modul, jumlah);
                break;
            case 2:
                urutkanModul(modul, jumlah);
                break;
            case 3:
                printf("Membuka referensi YouTube di browser...\n");
                bukaHalaman("referensi_youtube.html");
                break;
            case 0:
                printf("Terima kasih telah menggunakan BasElearn!\n");
                break;
            default:
                printf("Pilihan tidak valid.\n");
        }

        if (pilihan != 0) {
            printf("\nTekan ENTER untuk kembali ke menu...");
            getchar();
        }
    } while (pilihan != 0);

    return 0;
}
