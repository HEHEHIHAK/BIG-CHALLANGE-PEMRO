#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* untuk satu kata unik */
typedef struct {
    int panjang_kata;
    char kata[100];
    int frekuensi;
} DataKata;

/* untuk mengelompokkan kata per abjad (a - z) */
typedef struct {
    char abjad;             
    int jumlah_kata;        
    int kapasitas;         
    DataKata *daftar_kata; 
} KelompokAbjad;

void inisialisasi_abjad(KelompokAbjad grup[26]);
int proses_file_teks(const char *nama_file_txt, KelompokAbjad grup[26]);
void urutkan_semua_abjad(KelompokAbjad grup[26]);
void bebaskan_memori(KelompokAbjad grup[26]);
void simpan_ke_binari(const char *nama_file_bin, KelompokAbjad grup[26], int total_kata_unik);
void tampilkan_n_kata(const char *nama_file_bin, int n);
void cari_kata_binari(const char *nama_file_bin, const char *target_kata);

#endif