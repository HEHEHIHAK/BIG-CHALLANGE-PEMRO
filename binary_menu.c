#include "header.h"

void simpan_ke_binari(const char *nama_file_bin, KelompokAbjad grup[26], int total_kata_unik) {
    FILE *fp = fopen(nama_file_bin, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file binari untuk ditulis!\n");
        return;
    }

    // 1. Tulis header [total_kata_unik] di awal
    fwrite(&total_kata_unik, sizeof(int), 1, fp);

    // 2. Looping 26 abjad
    for (int i = 0; i < 26; i++) {
        fwrite(&grup[i].abjad, sizeof(char), 1, fp);
        fwrite(&grup[i].jumlah_kata, sizeof(int), 1, fp);

        // 3. Looping kata di abjad tersebut
        for (int j = 0; j < grup[i].jumlah_kata; j++) {
            fwrite(&grup[i].daftar_kata[j].panjang_kata, sizeof(int), 1, fp);
            fwrite(grup[i].daftar_kata[j].kata, sizeof(char), grup[i].daftar_kata[j].panjang_kata, fp);
            fwrite(&grup[i].daftar_kata[j].frekuensi, sizeof(int), 1, fp);
        }
    }

    fclose(fp);
}

void tampilkan_n_kata(const char *nama_file_bin, int n) {
    FILE *fp = fopen(nama_file_bin, "rb");
    if (fp == NULL) {
        printf("Gagal membaca file binari!\n");
        return;
    }

    int total_unik = 0;
    fread(&total_unik, sizeof(int), 1, fp);

    for (int i = 0; i < 26; i++) {
        char abjad;
        int jumlah_kata = 0;

        fread(&abjad, sizeof(char), 1, fp);
        fread(&jumlah_kata, sizeof(int), 1, fp);

        printf("%c\t{", abjad);

        for (int j = 0; j < jumlah_kata; j++) {
            int panjang = 0;
            char kata[100];
            int frek = 0;

            fread(&panjang, sizeof(int), 1, fp);
            fread(kata, sizeof(char), panjang, fp);
            kata[panjang] = '\0'; // Wajib penutup string
            fread(&frek, sizeof(int), 1, fp);

            if (j < n) {
                if (j > 0) {
                    printf(", ");
                }
                printf("%s (%d)", kata, frek);
            }
        }
        printf("}\n");
    }

    printf("Total kata unik: %d\n", total_unik);
    fclose(fp);
}

void cari_kata_binari(const char *nama_file_bin, const char *target_kata) {
    char dicari[100];
    int len_target = strlen(target_kata);
    for (int i = 0; i < len_target; i++) {
        dicari[i] = tolower(target_kata[i]);
    }
    dicari[len_target] = '\0';

    FILE *fp = fopen(nama_file_bin, "rb");
    if (fp == NULL) {
        printf("Gagal membaca file binari!\n");
        return;
    }

    int total_unik = 0;
    fread(&total_unik, sizeof(int), 1, fp);

    int ketemu = 0;

    for (int i = 0; i < 26; i++) {
        char abjad;
        int jumlah_kata = 0;

        fread(&abjad, sizeof(char), 1, fp);
        fread(&jumlah_kata, sizeof(int), 1, fp);

        for (int j = 0; j < jumlah_kata; j++) {
            int panjang = 0;
            char kata[100];
            int frek = 0;

            fread(&panjang, sizeof(int), 1, fp);
            fread(kata, sizeof(char), panjang, fp);
            kata[panjang] = '\0';
            fread(&frek, sizeof(int), 1, fp);

            if (strcmp(kata, dicari) == 0) {
                printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n", kata, abjad, frek, j + 1);
                ketemu = 1;
                break;
            }
        }
        if (ketemu == 1) {
            break;
        }
    }

    if (ketemu == 0) {
        printf("Kata '%s' tidak ada.\n", dicari);
    }

    fclose(fp);
}