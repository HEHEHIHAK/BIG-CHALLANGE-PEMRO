#include "header.h"
#define UKURAN_BARIS 16384 
#define MIN_PANJANG  4      
#define MAKS_KATA    100     

static void bersihkan_teks(char *teks){
    int i, j;        
    unsigned char c;
    i = 0;
    j = 0;

    while (teks[i] != '\0') {
        c = (unsigned char) teks[i];
        if (c >= 'A' && c <= 'Z') {
            teks[j] = (char) (c - 'A' + 'a');   /* jadikan huruf kecil */
            j++;
        } else if (c >= 'a' && c <= 'z') {
            teks[j] = (char) c;            
            j++;
        } else if (c == '\'') {
        } else {
            teks[j] = ' ';
            j++;
        }
        i++;
    }
    teks[j] = '\0';
}

static int tambah_kata(KelompokAbjad grup[26], const char *kata){
    int indeks, i, kapasitas_baru;
    DataKata *daftar_baru;
    KelompokAbjad *g;

    indeks = kata[0] - 'a';     /* 'a' jadi 0, 'b' jadi 1, ..., 'z' jadi 25 */
    g = &grup[indeks];

    for (i = 0; i < g->jumlah_kata; i++) {
        if (strcmp(g->daftar_kata[i].kata, kata) == 0) {
            g->daftar_kata[i].frekuensi++;
            return 1;
        }
    }

    if (g->jumlah_kata == g->kapasitas) {
        if (g->kapasitas == 0) {
            kapasitas_baru = 100;
        } else {
            kapasitas_baru = g->kapasitas * 2;
        }
        daftar_baru = (DataKata *) realloc(g->daftar_kata,
                                           kapasitas_baru * sizeof(DataKata));
        if (daftar_baru == NULL) {
            return 0;
        }
        g->daftar_kata = daftar_baru;
        g->kapasitas = kapasitas_baru;
    }

    strcpy(g->daftar_kata[g->jumlah_kata].kata, kata);
    g->daftar_kata[g->jumlah_kata].panjang_kata = (int) strlen(kata);
    g->daftar_kata[g->jumlah_kata].frekuensi = 1;
    g->jumlah_kata++;

    return 1;
}

static int cek_urutan(const DataKata *a, const DataKata *b){
    if (a->frekuensi > b->frekuensi) {
        return 1;
    }
    if (a->frekuensi < b->frekuensi) {
        return 0;
    }
    if (strcmp(a->kata, b->kata) < 0) {
        return 1;
    }
    return 0;
}

/* Insertion sort untuk satu kelompok abjad */
static void urutkan_satu_abjad(KelompokAbjad *g){
    int i, j;
    DataKata sementara;

    for (i = 1; i < g->jumlah_kata; i++) {
        sementara = g->daftar_kata[i];
        j = i - 1;
        while (j >= 0 && cek_urutan(&sementara, &g->daftar_kata[j])) {
            g->daftar_kata[j + 1] = g->daftar_kata[j];   /* geser ke kanan */
            j--;
        }
        g->daftar_kata[j + 1] = sementara;
    }
}

void inisialisasi_abjad(KelompokAbjad grup[26]){
    int i;
    for (i = 0; i < 26; i++) {
        grup[i].abjad = (char) ('a' + i);
        grup[i].jumlah_kata = 0;
        grup[i].kapasitas = 0;
        grup[i].daftar_kata = NULL;
    }
}

int proses_file_teks(const char *nama_file_txt, KelompokAbjad grup[26])
{
    FILE *fp;
    char *baris, *awal_body, *akhir_body, *token;      
    int i, total;

    fp = fopen(nama_file_txt, "r");
    if (fp == NULL) {
        printf("Gagal membuka file '%s'!\n", nama_file_txt);
        return -1;
    }

    baris = (char *) malloc(UKURAN_BARIS);
    if (baris == NULL) {
        printf("Memori tidak cukup!\n");
        fclose(fp);
        return -1;
    }

    while (fgets(baris, UKURAN_BARIS, fp) != NULL) {
        awal_body = strstr(baris, "<body>");
        if (awal_body == NULL) {
            continue;
        }
        awal_body = awal_body + 6;      /* lompati tulisan "<body>" */
        akhir_body = strstr(awal_body, "</body>");
        if (akhir_body != NULL) {
            *akhir_body = '\0';
        }

        bersihkan_teks(awal_body);

        /* pecah per kata pakai spasi */
        token = strtok(awal_body, " ");
        while (token != NULL) {
            if (strlen(token) >= MIN_PANJANG && strlen(token) < MAKS_KATA) {
                if (tambah_kata(grup, token) == 0) {
                    printf("Memori tidak cukup!\n");
                    free(baris);
                    fclose(fp);
                    return -1;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    free(baris);
    fclose(fp);

    total = 0;
    for (i = 0; i < 26; i++) {
        total = total + grup[i].jumlah_kata;
    }

    return total;
}

void urutkan_semua_abjad(KelompokAbjad grup[26]){
    int i;
    for (i = 0; i < 26; i++) {
        urutkan_satu_abjad(&grup[i]);
    }
}

void bebaskan_memori(KelompokAbjad grup[26]){
    int i;
    for (i = 0; i < 26; i++) {
        free(grup[i].daftar_kata);
        grup[i].daftar_kata = NULL;
        grup[i].jumlah_kata = 0;
        grup[i].kapasitas = 0;
    }
}