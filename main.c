#include "header.h"

int main() {
    char nama_txt[100];
    char nama_bin[100] = "luaran.bin";
    KelompokAbjad grup[26];
    int total_kata_unik = 0;
    int pilihan = 0;
    int sudah_simpan = 0;

    inisialisasi_abjad(grup);

    printf("Masukkan nama file input (txt): ");
    scanf("%99s", nama_txt);

    // Memanggil fungsi Anggota 1
    total_kata_unik = proses_file_teks(nama_txt, grup);
    urutkan_semua_abjad(grup);

    do {
        printf("\nPilihan:\n");
        printf("1) Simpan luaran dalam file binari\n");
        printf("2) Tampilkan di layar monitor maksimum n buah kata (0 < n <= 20)\n");
        printf("3) Cari kata\n");
        printf("4) Selesai\n");
        printf("Pilihan anda: ");
        scanf("%d", &pilihan);

        if (pilihan == 1) {
            simpan_ke_binari(nama_bin, grup, total_kata_unik);
            sudah_simpan = 1;
            printf("Data berhasil disimpan ke dalam file binari '%s'.\n", nama_bin);
        } 
        else if (pilihan == 2) {
            int n = 0;
            if (sudah_simpan == 0) {
                simpan_ke_binari(nama_bin, grup, total_kata_unik);
                sudah_simpan = 1;
            }
            do {
                printf("Masukkan nilai n (0 < n <= 20): ");
                scanf("%d", &n);
            } while (n <= 0 || n > 20);

            tampilkan_n_kata(nama_bin, n);
        } 
        else if (pilihan == 3) {
            char target[100];
            if (sudah_simpan == 0) {
                simpan_ke_binari(nama_bin, grup, total_kata_unik);
                sudah_simpan = 1;
            }
            printf("Masukkan kata yang dicari: ");
            scanf("%99s", target);
            cari_kata_binari(nama_bin, target);
        } 
        else if (pilihan == 4) {
            printf("Program selesai.\n");
        } 
        else {
            printf("Pilihan tidak valid!\n");
        }
    } while (pilihan != 4);

    bebaskan_memori(grup);
    return 0;
}