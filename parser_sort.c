#include "header.h"

void inisialisasi_abjad(KelompokAbjad grup[26]) {
    for (int i = 0; i < 26; i++) {
        grup[i].abjad = 'a' + i;
        grup[i].jumlah_kata = 0;
        grup[i].kapasitas = 0;
        grup[i].daftar_kata = NULL;
    }
}

int proses_file_teks(const char *nama_file_txt, KelompokAbjad grup[26]) {
    grup[0].jumlah_kata = 3;
    grup[0].kapasitas = 3;
    grup[0].daftar_kata = (DataKata *)malloc(3 * sizeof(DataKata));

    strcpy(grup[0].daftar_kata[0].kata, "alamak");
    grup[0].daftar_kata[0].panjang_kata = 6;
    grup[0].daftar_kata[0].frekuensi = 10;

    strcpy(grup[0].daftar_kata[1].kata, "alamat");
    grup[0].daftar_kata[1].panjang_kata = 6;
    grup[0].daftar_kata[1].frekuensi = 10;

    strcpy(grup[0].daftar_kata[2].kata, "aceh");
    grup[0].daftar_kata[2].panjang_kata = 4;
    grup[0].daftar_kata[2].frekuensi = 5;

    return 3;
}

void urutkan_semua_abjad(KelompokAbjad grup[26]) {
    // Nanti diisi Anggota 1
}

void bebaskan_memori(KelompokAbjad grup[26]) {
    for (int i = 0; i < 26; i++) {
        if (grup[i].daftar_kata != NULL) {
            free(grup[i].daftar_kata);
        }
    }
}