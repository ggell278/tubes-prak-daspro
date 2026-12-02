#include <stdio.h>

#define MAX_MK 20

typedef struct {
    char nama[50];
    char nim[15];
    int totalSKS;
    float ipk;
} Mahasiswa;

typedef struct {
    char nama[50];
    int sks;
    float targetNilai; // Skala 0.0 - 4.0 (contoh: A = 4.0, B = 3.0)
} MataKuliah;

/* Deklarasi Fungsi */
void inputProfil(Mahasiswa *mhs);
void inputRencana(MataKuliah daftar[], int *jumlah);
void tampilkanRencana(MataKuliah daftar[], int jumlah);
void hitungTarget(Mahasiswa mhs, MataKuliah daftar[], int jumlah);
int hitungRekursif(MataKuliah daftar[], int n);
void tampilkanTotalRekursif(MataKuliah daftar[], int jumlah);

void menu(){
    printf("\n===================================================\n");
    printf("          APLIKASI PLANNER SKS MAHASISWA\n");
    printf("===================================================\n");

    printf("Halo! Selamat datang di Planner Akademik.\n\n");

    printf("1. Input Profil Akademik Saat Ini\n");
    printf("2. Lihat Profil Akademik\n");
    printf("3. Tambah Rencana Mata Kuliah Semester Depan\n");
    printf("4. Daftar Rencana Mata Kuliah\n");
    printf("5. Simulasi Target IPK\n");
    printf("0. Keluar\n");

    printf("===================================================\n");
}

void bersihkan(){  
    while (getchar() != '\n'); //buang dan jangan simpan karakter yang != '\n' enter/baris baru
}

int main() {
    Mahasiswa mhs = {0, 0.0};
    MataKuliah daftar[MAX_MK];

    int jumlah = 0;
    int pilihan, input;
    int profilSudahDiisi = 0;

    menu();
    do {
        printf("Pilih menu: ");
        input = scanf("%d", &pilihan);
        bersihkan();

        if (input != 1) {
            printf("%5s Input angka!\n", "[!]");
            pilihan = -1;
        } else {
            switch (pilihan) {
                case 1:
                    inputProfil(&mhs);

                    if (mhs.totalSKS >= 0 && mhs.ipk >= 0 && mhs.ipk <= 4) {
                        profilSudahDiisi = 1;
                    } else {
                        profilSudahDiisi = 0;
                    }
                    break;
                
                case 2:
                    printf("Ayam\n");
                    break;

                case 3:
                if (profilSudahDiisi == 0) {
                        printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                    } else {
                        inputRencana(daftar, &jumlah);
                    }
                    break;

                case 4:
                    tampilkanRencana(daftar, jumlah);
                    break;

                case 5:
                tampilkanRencana(daftar, jumlah);
                    if (profilSudahDiisi == 0) {
                        printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                    } else {
                        hitungTarget(mhs, daftar, jumlah);
                    }
                    break;

                case 0:
                    printf("%7s Terima kasih telah menggunakan Planner SKS!\n", "[^v^]");
                    break;

                default:
                    printf("%5s Pilihan tidak tersedia!\n", "[!]");
            }
        }

        if (pilihan >= 1 && pilihan <= 5){
            menu();
        }
        printf("\n");

    } while (pilihan != 0);

    return 0;
}

/* 1. Input SKS dan IPK saat ini */
void inputProfil(Mahasiswa *mhs) {
    int input;

    printf("\n------- Input Profil Akademik -------\n");
    printf("%-15s : ",  "Nama Mahasiswa");
    fgets(mhs->nama, sizeof(mhs->nama), stdin);

    printf("%-15s : ",  "NIM");
    fgets(mhs->nim, sizeof(mhs->nim), stdin);

    printf("\n");

    do {
        printf("%-29s : ", "Total SKS yang sudah ditempuh");
        input = scanf("%d", &mhs->totalSKS);
        bersihkan();

        if (input != 1) {
            printf("%5s Input angka!\n", "[!]");
        } else if (mhs->totalSKS <= 0) {
            printf("%5s Angka harus lebih besar dari 0 !\n", "[!]");
            input = 0;
        }
    } while (input != 1);

    do {
        printf("%-29s : ", "IPK saat ini (0.0 - 4.0)");
        input = scanf("%f", &mhs->ipk);
        bersihkan();

        if (input != 1) {
            printf("%5s Input angka!\n", "[!]");
        } else if (mhs->ipk < 0) {
            printf("%5s Angka tidak boleh negatif!\n", "[!]");
            input = 0;
        }
    } while (input != 1);

    printf("Profil berhasil disimpan!\n");
}

/* 2. Tambah mata kuliah ke dalam array */
void inputRencana(MataKuliah daftar[], int *jumlah) {
    int input;
    if (*jumlah >= MAX_MK) {
        printf("\nDaftar mata kuliah sudah penuh!\n");
        return;
    }

    printf("\n--- Tambah Mata Kuliah ---\n");
    printf("%-23s : ", "Nama Mata Kuliah");
    scanf(" %[^\n]", daftar[*jumlah].nama);

    do {
        printf("%-23s : ", "Jumlah SKS");
        input = scanf("%d", &daftar[*jumlah].sks);
        bersihkan();

        if (input != 1){
            printf("%5s Input angka!\n", "[!]");
        } else if (daftar[*jumlah].sks <= 0) {
            printf("%5s Angka harus lebih besar dari 0\n", "[!]");
            input = 0;
        }
    } while (input != 1);

    do {
        printf("%-23s : ", "Target Nilai (0.0-4.0)");
        input = scanf("%f", &daftar[*jumlah].targetNilai);
        bersihkan();

        if (input != 1){
            printf("%5s Input angka!\n", "[!]");
        } else if (daftar[*jumlah].targetNilai < 0) {
            printf("%5s Angka tidak boleh negatif!\n", "[!]");
            input = 0;
        } else if (daftar[*jumlah].targetNilai > 4) {
            printf("%5s Nilai hanya di rentang 0.00 - 4.00\n", "[!]");
            input = 0;
        }
    } while (input != 1);

    (*jumlah)++; // Menambah jumlah mata kuliah yang tersimpan
    printf("Mata kuliah berhasil ditambahkan!\n");
}

/* 3. Tampilkan semua mata kuliah yang sudah diinput */
void tampilkanRencana(MataKuliah daftar[], int jumlah) {
    printf("\n----------- Daftar Rencana Mata Kuliah -----------\n");
    if (jumlah == 0) {
        printf("%5s Belum ada mata kuliah yang ditambahkan.\n", "[!]");
        return;
    }

    printf("\n");
    printf("%-5s %-20s %10s %15s \n", "No.", "Mata Kuliah", "Jumlah", "Target Nilai");
    for (int i = 0; i < jumlah; i++) {
        printf("%-5d %-20s %5d %-7s %.2f\n",
            i + 1, daftar[i].nama, daftar[i].sks, "SKS", daftar[i].targetNilai);
    }
}

/* 4. Hitung prediksi IPS dan IPK baru */
void hitungTarget(Mahasiswa mhs, MataKuliah daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n%5s Tambahkan rencana mata kuliah terlebih dahulu!\n", "[!]");
        return;
    }

    int sksBaru = 0;
    float mutuBaru = 0;

    for (int i = 0; i < jumlah; i++) {
        sksBaru += daftar[i].sks;
        mutuBaru += daftar[i].sks * daftar[i].targetNilai;
    }

    float mutuLama = mhs.totalSKS * mhs.ipk;
    int totalSKS = mhs.totalSKS + sksBaru;

    float ips = mutuBaru / sksBaru;
    float ipkAkhir = (mutuLama + mutuBaru) / totalSKS;

    printf("\n--- Hasil Simulasi IPK ---\n");
    printf("Total SKS Rencana : %d SKS\n", sksBaru);
    printf("Prediksi IPS      : %.2f\n", ips);
    printf("Prediksi IPK Akhir: %.2f\n", ipkAkhir);
}

/* Fungsi rekursif untuk menjumlahkan SKS */
int hitungRekursif(MataKuliah daftar[], int n) {
    if (n == 0) {
        return 0; // Basis rekursi: berhenti jika data habis
    }
    return daftar[n - 1].sks + hitungRekursif(daftar, n - 1);
}

/* 5. Tampilkan total SKS dari fungsi rekursif */
void tampilkanTotalRekursif(MataKuliah daftar[], int jumlah) {
    int total = hitungRekursif(daftar, jumlah);
    printf("\nTotal SKS Rencana : %d SKS\n", total);
}