# BIG-CHALLANGE-PEMRO

NAMA        : Muhammad Gibran_260810701100084
            : Afirah El Abidah_260810701100002

link yt     : https://www.youtube.com/watch?v=PFVk20a00Nk
link GitHub : https://github.com/HEHEHIHAK/BIG-CHALLANGE-PEMRO.git

================================================================
PANDUAN MENJALANKAN PROGRAM - PROJECT BIG CHALLENGE PEMROGRAMAN
================================================================

1. MENAMBAHKAN FILE DATASET (Data-25K.txt)
   File Data-25K.txt tidak disertakan di dalam arsip .zip ini karena
   ukurannya melebihi batas unggah maksimal 10 MB.
   Sebelum menjalankan program, silakan salin (copy) file Data-25K.txt
   dan letakkan di dalam folder:

   UAS BIG PROJECT_CODE/

   Pastikan Data-25K.txt berada di folder yang sama dengan file
   header.h, main.c, parser_sort.c, dan binary_menu.c.

2. CARA KOMPILASI (COMPILE)
   Buka terminal / Command Prompt / PowerShell, masuk ke folder
   UAS BIG PROJECT_CODE, lalu jalankan perintah berikut:

   gcc main.c binary_menu.c parser_sort.c -o app

3. CARA MENJALANKAN PROGRAM (RUN)
   - Pada Windows (PowerShell / CMD):
     .\app.exe

   - Pada Linux / macOS:
     ./app

4. PENGGUNAAN PROGRAM
   - Saat diminta "Masukkan nama file input (txt):", ketik:
     Data-25K.txt
   - Pilih menu 1 sampai 4 sesuai kebutuhan:
     1) Simpan luaran dalam file binari (luaran.bin)
     2) Tampilkan maksimum n kata per abjad (0 < n <= 20)
     3) Cari kata tertentu beserta frekuensi dan peringkatnya
     4) Selesai (keluar program dan membebaskan memori)

