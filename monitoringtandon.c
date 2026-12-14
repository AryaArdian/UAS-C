#include <stdio.h>
#include <string.h>
#include <stdlib.h>   
#include <ctype.h>    

#ifdef _WIN32
#include <windows.h>  
#else
#include <time.h>    
#endif

#define MAKS_TANDON 100
#define PANJANG_ID  20      
#define PANJANG_INPUT 128
#define BARIS_LAYAR   15    
#define LEBAR_BATANG  25    

/* warna untuk visualizer */
#define WARNA_NORMAL 0
#define WARNA_KUNING 1      /* sedang diperiksa / dibandingkan */
#define WARNA_MERAH  2      /* tidak cocok / ditukar */
#define WARNA_HIJAU  3      /* ditemukan / sudah terurut */

struct Tandon {
    char id[PANJANG_ID];
    float ketinggian;
};

/* ---------- Prototipe fungsi ---------- */
void delay(int milidetik);
void bersihkanLayar(void);
void aturWarna(int warna);
int  awalJendela(int fokus, int jumlah);
void cetakBatang(float ketinggian);
void visualSearch(const struct Tandon data[], int jumlah, const char *idCari,
                  int indeks, int hasil);
void visualSort(const struct Tandon data[], int jumlah, int j, int batas,
                int warna, int putaran, const char *keterangan);
int  bacaBaris(const char *pesan, char *buffer, int ukuran);
int  bacaBilanganBulat(const char *pesan, int minimum, int maksimum);
float bacaKetinggian(const char *pesan);
void bacaID(const char *pesan, char *id);
int  idSudahAda(const struct Tandon data[], int jumlah, const char *id);
const char *tentukanStatus(float ketinggian);
void tampilkanMenu(void);
void inputData(struct Tandon data[], int *jumlah);
void cetakTabel(const struct Tandon data[], int jumlah);
void tampilkanData(const struct Tandon data[], int jumlah);
int  linearSearch(const struct Tandon data[], int jumlah, const char *idCari);
void cariTandon(const struct Tandon data[], int jumlah);
void cetakKetinggian(const char *label, const struct Tandon data[], int jumlah);
void bubbleSort(struct Tandon data[], int jumlah);
void urutkanData(struct Tandon data[], int jumlah);
void tampilkanStatus(const struct Tandon data[], int jumlah);
void tungguEnter(void);

/* ---------- Program utama ---------- */
int main(void)
{
    struct Tandon data[MAKS_TANDON];
    int jumlah = 0;
    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaBilanganBulat("Pilih menu: ", 1, 6);

        switch (pilihan) {
            case 1: inputData(data, &jumlah);      break;
            case 2: tampilkanData(data, jumlah);   break;
            case 3: cariTandon(data, jumlah);      break;
            case 4: urutkanData(data, jumlah);     break;
            case 5: tampilkanStatus(data, jumlah); break;
            case 6: printf("\nTerima kasih. Program selesai.\n"); break;
        }

        if (pilihan != 6) {
            tungguEnter();
        }
    } while (pilihan != 6);

    return 0;
}

/* ---------- Fungsi bantu ---------- */
void delay(int milidetik)
{
    fflush(stdout);   /* pastikan teks tampil sebelum jeda */
#ifdef _WIN32
    Sleep(milidetik);
#else
    {
        clock_t akhir = clock() + (clock_t)((double)milidetik * CLOCKS_PER_SEC / 1000.0);
        while (clock() < akhir) {
            /* menunggu */
        }
    }
#endif
}

/* ---------- Fungsi visualizer ---------- */
void bersihkanLayar(void)
{
    fflush(stdout);
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

void aturWarna(int warna)
{
#ifdef _WIN32
    static HANDLE layar = NULL;
    static WORD warnaAwal = 7;
    CONSOLE_SCREEN_BUFFER_INFO info;
    WORD kode;

    if (layar == NULL) {
        layar = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(layar, &info)) {
            warnaAwal = info.wAttributes;
        }
    }

    switch (warna) {
        case WARNA_KUNING: kode = 14; break;
        case WARNA_MERAH:  kode = 12; break;
        case WARNA_HIJAU:  kode = 10; break;
        default:           kode = warnaAwal; break;
    }
    fflush(stdout);
    SetConsoleTextAttribute(layar, kode);
#else
    switch (warna) {
        case WARNA_KUNING: printf("\033[33m"); break;
        case WARNA_MERAH:  printf("\033[31m"); break;
        case WARNA_HIJAU:  printf("\033[32m"); break;
        default:           printf("\033[0m");  break;
    }
#endif
}

/* indeks pertama yang ditampilkan agar data "fokus" tetap terlihat */
int awalJendela(int fokus, int jumlah)
{
    int awal = fokus - BARIS_LAYAR / 2;

    if (awal > jumlah - BARIS_LAYAR) {
        awal = jumlah - BARIS_LAYAR;
    }
    return (awal < 0) ? 0 : awal;
}

void cetakBatang(float ketinggian)
{
    int i;
    int isi = (int)(ketinggian * LEBAR_BATANG / 100.0f + 0.5f);

    printf("[");
    for (i = 0; i < LEBAR_BATANG; i++) {
        putchar(i < isi ? '#' : '.');
    }
    printf("]");
}

/*
 * Satu frame Linear Search.
 * hasil: 0 = sedang diperiksa, -1 = tidak cocok, 1 = ditemukan
 */
void visualSearch(const struct Tandon data[], int jumlah, const char *idCari,
                  int indeks, int hasil)
{
    int i;
    int awal = awalJendela(indeks, jumlah);

    bersihkanLayar();
    printf("=============== VISUALIZER LINEAR SEARCH ===============\n");
    printf("Mencari: %s    Langkah: %d dari %d\n\n", idCari, indeks + 1, jumlah);

    if (awal > 0) {
        printf("      ... %d data di atas ...\n", awal);
    }

    for (i = awal; i < jumlah && i < awal + BARIS_LAYAR; i++) {
        if (i < indeks || (i == indeks && hasil == -1)) {
            aturWarna(WARNA_MERAH);
        } else if (i == indeks) {
            aturWarna(hasil == 1 ? WARNA_HIJAU : WARNA_KUNING);
        }

        printf("%s [%3d] %-19s ", i == indeks ? "-->" : "   ", i + 1, data[i].id);

        if (i < indeks || (i == indeks && hasil == -1)) {
            printf("X  Tidak cocok");
        } else if (i == indeks) {
            printf("%s", hasil == 1 ? "V  DITEMUKAN!" : "?  Diperiksa");
        } else {
            printf(".  Menunggu");
        }

        aturWarna(WARNA_NORMAL);
        printf("\n");
    }

    if (i < jumlah) {
        printf("      ... %d data di bawah ...\n", jumlah - i);
    }

    printf("\nMemeriksa %s ... %s\n", data[indeks].id,
           hasil == 1 ? "DITEMUKAN!" : (hasil == -1 ? "Tidak cocok" : ""));
}

/*
 * Satu frame Bubble Sort.
 * j     : indeks kiri yang dibandingkan (j dan j+1), -1 jika tidak ada
 * batas : data mulai indeks ini sudah berada di posisi akhirnya
 */
void visualSort(const struct Tandon data[], int jumlah, int j, int batas,
                int warna, int putaran, const char *keterangan)
{
    int i, dipilih;
    int awal = awalJendela(j < 0 ? 0 : j, jumlah);

    bersihkanLayar();
    printf("================ VISUALIZER BUBBLE SORT ================\n");
    printf("Putaran ke-%d\n\n", putaran);

    if (awal > 0) {
        printf("      ... %d data di atas ...\n", awal);
    }

    for (i = awal; i < jumlah && i < awal + BARIS_LAYAR; i++) {
        dipilih = (j >= 0 && (i == j || i == j + 1));

        if (dipilih) {
            aturWarna(warna);
        } else if (i >= batas) {
            aturWarna(WARNA_HIJAU);
        }

        printf("%s %-19s ", dipilih ? "-->" : "   ", data[i].id);
        cetakBatang(data[i].ketinggian);
        printf(" %6.2f%%%s", data[i].ketinggian,
               (!dipilih && i >= batas) ? " OK" : "");

        aturWarna(WARNA_NORMAL);
        printf("\n");
    }

    if (i < jumlah) {
        printf("      ... %d data di bawah ...\n", jumlah - i);
    }

    printf("\n%s\n", keterangan);
    if (jumlah <= BARIS_LAYAR) {
        cetakKetinggian("Data:", data, jumlah);
    }
}

/*
 * Membaca satu baris input dan membuang spasi di awal/akhir.
 * Mengembalikan 1 jika berhasil, 0 jika input terlalu panjang.
 */
int bacaBaris(const char *pesan, char *buffer, int ukuran)
{
    int panjang, awal, karakter;
    int terlaluPanjang = 0;

    printf("%s", pesan);
    fflush(stdout);

    if (fgets(buffer, ukuran, stdin) == NULL) {
        printf("\nInput berakhir. Program ditutup.\n");
        exit(0);
    }

    panjang = (int)strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[--panjang] = '\0';
    } else {
        /* buang sisa karakter yang tidak muat di buffer */
        while ((karakter = getchar()) != '\n' && karakter != EOF) {
            terlaluPanjang = 1;
        }
    }

    while (panjang > 0 && isspace((unsigned char)buffer[panjang - 1])) {
        buffer[--panjang] = '\0';
    }

    awal = 0;
    while (isspace((unsigned char)buffer[awal])) {
        awal++;
    }
    memmove(buffer, buffer + awal, strlen(buffer + awal) + 1);

    return !terlaluPanjang;
}

int bacaBilanganBulat(const char *pesan, int minimum, int maksimum)
{
    char buffer[PANJANG_INPUT];
    char *sisa;
    long nilai;

    while (1) {
        if (bacaBaris(pesan, buffer, sizeof(buffer)) && buffer[0] != '\0') {
            nilai = strtol(buffer, &sisa, 10);
            if (*sisa == '\0' && nilai >= minimum && nilai <= maksimum) {
                return (int)nilai;
            }
        }
        printf("Input tidak valid! Masukkan angka %d sampai %d.\n", minimum, maksimum);
    }
}

float bacaKetinggian(const char *pesan)
{
    char buffer[PANJANG_INPUT];
    char *sisa;
    double nilai;
    int i;

    while (1) {
        if (bacaBaris(pesan, buffer, sizeof(buffer)) && buffer[0] != '\0') {
            /* terima koma sebagai tanda desimal, misal 45,5 */
            for (i = 0; buffer[i] != '\0'; i++) {
                if (buffer[i] == ',') {
                    buffer[i] = '.';
                }
            }

            /* hanya angka, titik, dan tanda +/- yang diperbolehkan */
            if (strspn(buffer, "0123456789.+-") == strlen(buffer)) {
                nilai = strtod(buffer, &sisa);
                if (sisa != buffer && *sisa == '\0') {
                    if (nilai >= 0.0 && nilai <= 100.0) {
                        /* dibulatkan 2 desimal agar status sesuai tampilan */
                        return (float)((long)(nilai * 100.0 + 0.5) / 100.0);
                    }
                    printf("Ketinggian harus berada pada rentang 0 sampai 100!\n");
                    continue;
                }
            }
        }
        printf("Input tidak valid! Masukkan angka, contoh: 45 atau 45.5\n");
    }
}

/* ID disimpan dalam huruf besar, sehingga t01 sama dengan T01 */
void bacaID(const char *pesan, char *id)
{
    char buffer[PANJANG_INPUT];
    int i;

    while (1) {
        if (!bacaBaris(pesan, buffer, sizeof(buffer)) ||
            strlen(buffer) >= PANJANG_ID) {
            printf("ID terlalu panjang! Maksimal %d karakter.\n", PANJANG_ID - 1);
        } else if (buffer[0] == '\0') {
            printf("ID tidak boleh kosong!\n");
        } else {
            for (i = 0; buffer[i] != '\0'; i++) {
                buffer[i] = (char)toupper((unsigned char)buffer[i]);
            }
            strcpy(id, buffer);
            return;
        }
    }
}

int idSudahAda(const struct Tandon data[], int jumlah, const char *id)
{
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *tentukanStatus(float ketinggian)
{
    if (ketinggian <= 30.0f) {
        return "RENDAH";
    } else if (ketinggian <= 80.0f) {
        return "NORMAL";
    }
    return "TINGGI";
}

void tungguEnter(void)
{
    char buffer[PANJANG_INPUT];

    bacaBaris("\nTekan Enter untuk kembali ke menu...", buffer, sizeof(buffer));
}

void tampilkanMenu(void)
{
    printf("\n========================================\n");
    printf("     SISTEM MONITORING AIR TANDON\n\n");
    printf("1. Input Data Tandon\n");
    printf("2. Tampilkan Seluruh Data\n");
    printf("3. Cari Tandon (Linear Search)\n");
    printf("4. Urutkan Ketinggian Air (Bubble Sort)\n");
    printf("5. Tampilkan Status Tandon\n");
    printf("6. Keluar\n");
    printf("========================================\n");
}

/* ---------- Fitur 1: Input data (ditambahkan ke data lama) ---------- */
void inputData(struct Tandon data[], int *jumlah)
{
    int sisaSlot = MAKS_TANDON - *jumlah;
    int tambah, i;
    char id[PANJANG_ID];

    printf("\n--- INPUT DATA TANDON ---\n");

    if (sisaSlot == 0) {
        printf("Data penuh! Maksimal %d tandon.\n", MAKS_TANDON);
        return;
    }

    printf("Data tersimpan: %d, sisa tempat: %d\n", *jumlah, sisaSlot);
    tambah = bacaBilanganBulat("Jumlah tandon yang dimasukkan (0 = batal): ", 0, sisaSlot);

    if (tambah == 0) {
        printf("Input dibatalkan.\n");
        return;
    }

    for (i = 0; i < tambah; i++) {
        printf("\nTandon ke-%d\n", *jumlah + 1);

        while (1) {
            bacaID("  ID Tandon           : ", id);
            if (!idSudahAda(data, *jumlah, id)) {
                break;
            }
            printf("ID %s sudah digunakan! Masukkan ID lain.\n", id);
        }

        strcpy(data[*jumlah].id, id);
        data[*jumlah].ketinggian = bacaKetinggian("  Ketinggian Air (%)  : ");
        (*jumlah)++;
    }

    printf("\n%d data tandon berhasil disimpan.\n", tambah);
}

/* ---------- Fitur 2: Tampilkan data ---------- */
void cetakTabel(const struct Tandon data[], int jumlah)
{
    int i;

    printf("+-----+---------------------+----------------+--------+\n");
    printf("| No  | ID Tandon           | Ketinggian Air | Status |\n");
    printf("+-----+---------------------+----------------+--------+\n");
    for (i = 0; i < jumlah; i++) {
        printf("| %-3d | %-19s | %12.2f %% | %-6s |\n",
               i + 1, data[i].id, data[i].ketinggian,
               tentukanStatus(data[i].ketinggian));
    }
    printf("+-----+---------------------+----------------+--------+\n");
}

void tampilkanData(const struct Tandon data[], int jumlah)
{
    printf("\n--- DATA SELURUH TANDON ---\n");

    if (jumlah == 0) {
        printf("Belum ada data. Silakan pilih menu 1 terlebih dahulu.\n");
        return;
    }
    cetakTabel(data, jumlah);
}

/* ---------- Fitur 3: LINEAR SEARCH ---------- */
/* Mengembalikan indeks data jika ditemukan, atau -1 jika tidak ada */
int linearSearch(const struct Tandon data[], int jumlah, const char *idCari)
{
    int i;
    int jeda = (jumlah <= 20) ? 700 : 150;

    for (i = 0; i < jumlah; i++) {
        visualSearch(data, jumlah, idCari, i, 0);
        delay(jeda);

        if (strcmp(data[i].id, idCari) == 0) {
            visualSearch(data, jumlah, idCari, i, 1);
            return i;
        }
        visualSearch(data, jumlah, idCari, i, -1);
        delay(jeda);
    }
    return -1;
}

void cariTandon(const struct Tandon data[], int jumlah)
{
    char idCari[PANJANG_ID];
    int indeks;

    printf("\n--- CARI TANDON (LINEAR SEARCH) ---\n");

    if (jumlah == 0) {
        printf("Belum ada data. Silakan pilih menu 1 terlebih dahulu.\n");
        return;
    }

    bacaID("Masukkan ID yang dicari: ", idCari);
    indeks = linearSearch(data, jumlah, idCari);

    if (indeks != -1) {
        printf("\nData Tandon:\n");
        printf("  Posisi         : data ke-%d\n", indeks + 1);
        printf("  ID Tandon      : %s\n", data[indeks].id);
        printf("  Ketinggian Air : %.2f %%\n", data[indeks].ketinggian);
        printf("  Status         : %s\n", tentukanStatus(data[indeks].ketinggian));
    } else {
        printf("\nData dengan ID %s tidak tersedia.\n", idCari);
    }
}

/* ---------- Fitur 4: BUBBLE SORT ---------- */
void cetakKetinggian(const char *label, const struct Tandon data[], int jumlah)
{
    int i;

    printf("%s", label);
    for (i = 0; i < jumlah; i++) {
        printf(" %g", data[i].ketinggian);
    }
    printf("\n");
}

void bubbleSort(struct Tandon data[], int jumlah)
{
    int i, j;
    int batas;
    int adaPertukaran;   /* flag */
    struct Tandon sementara;
    char keterangan[128];
    int jeda = (jumlah <= 10) ? 800 : 80;

    for (i = 0; i < jumlah - 1; i++) {
        adaPertukaran = 0;
        batas = jumlah - i;

        for (j = 0; j < jumlah - 1 - i; j++) {
            sprintf(keterangan, "Perbandingan: %g (%s) dan %g (%s)",
                    data[j].ketinggian, data[j].id,
                    data[j + 1].ketinggian, data[j + 1].id);
            visualSort(data, jumlah, j, batas, WARNA_KUNING, i + 1, keterangan);
            delay(jeda);

            if (data[j].ketinggian > data[j + 1].ketinggian) {
                /* tukar seluruh struct: ID dan ketinggian tetap berpasangan */
                sementara = data[j];
                data[j] = data[j + 1];
                data[j + 1] = sementara;
                adaPertukaran = 1;
                visualSort(data, jumlah, j, batas, WARNA_MERAH, i + 1, "Ditukar!");
            } else {
                visualSort(data, jumlah, j, batas, WARNA_HIJAU, i + 1, "Tidak ditukar.");
            }
            delay(jeda);
        }

        if (!adaPertukaran) {
            visualSort(data, jumlah, -1, 0, WARNA_HIJAU, i + 1,
                       "Tidak ada pertukaran, data sudah terurut. Sorting dihentikan.");
            return;
        }
    }

    visualSort(data, jumlah, -1, 0, WARNA_HIJAU, jumlah - 1, "Sorting selesai.");
}

void urutkanData(struct Tandon data[], int jumlah)
{
    printf("\n--- URUTKAN KETINGGIAN AIR (BUBBLE SORT) ---\n");

    if (jumlah == 0) {
        printf("Belum ada data. Silakan pilih menu 1 terlebih dahulu.\n");
        return;
    }
    if (jumlah == 1) {
        printf("Hanya ada satu data, tidak perlu diurutkan.\n");
        cetakTabel(data, jumlah);
        return;
    }

    cetakKetinggian("Data awal:", data, jumlah);
    delay(2000);
    bubbleSort(data, jumlah);
    printf("\n");
    cetakKetinggian("Data akhir:", data, jumlah);
    printf("\n");
    cetakTabel(data, jumlah);
}

/* ---------- Fitur 5: Status tandon ---------- */
void tampilkanStatus(const struct Tandon data[], int jumlah)
{
    int i;
    int rendah = 0, normal = 0, tinggi = 0;
    const char *status;

    printf("\n--- STATUS TANDON ---\n");

    if (jumlah == 0) {
        printf("Belum ada data. Silakan pilih menu 1 terlebih dahulu.\n");
        return;
    }

    cetakTabel(data, jumlah);

    printf("\nKeterangan:\n");
    for (i = 0; i < jumlah; i++) {
        status = tentukanStatus(data[i].ketinggian);
        if (strcmp(status, "RENDAH") == 0) {
            rendah++;
            printf("- %s RENDAH: perlu diperiksa atau dipertimbangkan untuk pengisian air.\n",
                   data[i].id);
        } else if (strcmp(status, "NORMAL") == 0) {
            normal++;
        } else {
            tinggi++;
        }
    }

    if (rendah == 0) {
        printf("- Tidak ada tandon berstatus RENDAH.\n");
    }

    printf("\nRingkasan: RENDAH = %d, NORMAL = %d, TINGGI = %d\n",
           rendah, normal, tinggi);
}