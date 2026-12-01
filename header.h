#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Struct untuk satu kata unik
typedef struct {
    int panjang_kata;
    char kata[100];         // Langsung tulis ukuran array tanpa #define
    int frekuensi;
} DataKata;

// Struct untuk mengelompokkan kata per abjad (a - z)
typedef struct {
    char abjad;             // 'a' sampai 'z'
    int jumlah_kata;        // banyak kata unik di abjad ini
    int kapasitas;          // untuk alokasi memori dinamis (malloc/realloc)
    DataKata *daftar_kata;  // array dinamis berisi kata-kata
} KelompokAbjad;

// --- Deklarasi Fungsi Anggota 1 (parser_sort.c) ---
void inisialisasi_abjad(KelompokAbjad grup[26]);
int proses_file_teks(const char *nama_file_txt, KelompokAbjad grup[26]);
void urutkan_semua_abjad(KelompokAbjad grup[26]);
void bebaskan_memori(KelompokAbjad grup[26]);

// --- Deklarasi Fungsi Anggota 2 (binary_menu.c) ---
void simpan_ke_binari(const char *nama_file_bin, KelompokAbjad grup[26], int total_kata_unik);
void tampilkan_n_kata(const char *nama_file_bin, int n);
void cari_kata_binari(const char *nama_file_bin, const char *target_kata);