#include "header.h"

// =========================================================================
// PILIHAN 1: Menyimpan data ke dalam file binari
// Susunan: [total_kata_unik] lalu per abjad: [abjad][jumlah_kata]
//          lalu per kata: [panjang_kata][kata][frekuensi]
// =========================================================================
void simpan_ke_binari(const char *nama_file_bin, KelompokAbjad grup[26], int total_kata_unik) {
    FILE *fp = fopen(nama_file_bin, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file binari untuk ditulis!\n");
        return;
    }

    // 1. Tulis header [total_kata_unik] satu kali di paling awal
    fwrite(&total_kata_unik, sizeof(int), 1, fp);

    // 2. Looping untuk 26 abjad (indeks i dari 0 sampai 25)
    for (int i = 0; i < 26; i++) {
        // TODO: Tulis grup[i].abjad (sizeof(char), 1 elemen) dengan fwrite
        
        // TODO: Tulis grup[i].jumlah_kata (sizeof(int), 1 elemen) dengan fwrite

        // 3. Looping untuk setiap kata di abjad ke-i (indeks j dari 0 sampai grup[i].jumlah_kata - 1)
        for (int j = 0; j < grup[i].jumlah_kata; j++) {
            // TODO: Tulis grup[i].daftar_kata[j].panjang_kata (sizeof(int), 1 elemen)
            
            // TODO: Tulis string grup[i].daftar_kata[j].kata 
            //       (ukuran: sizeof(char), jumlah elemen: grup[i].daftar_kata[j].panjang_kata)
            
            // TODO: Tulis grup[i].daftar_kata[j].frekuensi (sizeof(int), 1 elemen)
        }
    }

    fclose(fp);
}

// =========================================================================
// PILIHAN 2: Membaca file binari dan menampilkan maksimum n kata per abjad
// =========================================================================
void tampilkan_n_kata(const char *nama_file_bin, int n) {
    FILE *fp = fopen(nama_file_bin, "rb");
    if (fp == NULL) {
        printf("Gagal membaca file binari!\n");
        return;
    }

    int total_unik = 0;
    // 1. Baca header [total_kata_unik] di awal file
    fread(&total_unik, sizeof(int), 1, fp);

    // 2. Looping 26 abjad (i = 0 sampai 25)
    for (int i = 0; i < 26; i++) {
        char abjad;
        int jumlah_kata = 0;

        // TODO: Baca abjad (sizeof(char), 1) dan jumlah_kata (sizeof(int), 1) dengan fread

        printf("%c\t{", abjad);

        // 3. Looping sebanyak jumlah_kata (j = 0 sampai jumlah_kata - 1)
        for (int j = 0; j < jumlah_kata; j++) {
            int panjang = 0;
            char kata[100];
            int frek = 0;

            // TODO: Baca panjang (sizeof(int), 1) dengan fread
            // TODO: Baca kata (sizeof(char), sebanyak 'panjang') dengan fread
            // PENTING: Tambahkan penutup string: kata[panjang] = '\0';
            // TODO: Baca frek (sizeof(int), 1) dengan fread

            // Hanya cetak ke layar jika j < n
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

// =========================================================================
// PILIHAN 3: Mencari kata di dalam file binari beserta peringkatnya
// =========================================================================
void cari_kata_binari(const char *nama_file_bin, const char *target_kata) {
    // 1. Ubah target_kata menjadi huruf kecil semua (lowercase)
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

    // 2. Looping 26 abjad dan baca persis seperti di fungsi tampilkan_n_kata
    for (int i = 0; i < 26; i++) {
        char abjad;
        int jumlah_kata = 0;

        // TODO: Baca abjad dan jumlah_kata dengan fread

        for (int j = 0; j < jumlah_kata; j++) {
            int panjang = 0;
            char kata[100];
            int frek = 0;

            // TODO: Baca panjang, kata (jangan lupa kata[panjang] = '\0'), dan frek dengan fread

            // Bandingkan kata yang dibaca dengan kata yang dicari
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