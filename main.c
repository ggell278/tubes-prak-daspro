#include <stdio.h>

#define MAX_MK 20

typedef struct {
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

int main() {
    Mahasiswa mhs = {0, 0.0};
    MataKuliah daftar[MAX_MK];

    int jumlah = 0;
    int pilihan;
    int profilSudahDiisi = 0;

    do {
        printf("\n===================================================\n");
        printf("          APLIKASI PLANNER SKS MAHASISWA\n");
        printf("===================================================\n");

        printf("Halo! Selamat datang di Planner Akademik.\n\n");

        printf("1. Input Profil Akademik Saat Ini\n");
        printf("2. Tambah Rencana Mata Kuliah Semester Depan\n");
        printf("3. Lihat Daftar Rencana Mata Kuliah\n");
        printf("4. Simulasi Target IPK\n");
        printf("5. Hitung Total SKS (Rekursif)\n");
        printf("0. Keluar\n");

        printf("===================================================\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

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
                inputRencana(daftar, &jumlah);
                break;

            case 3:
                tampilkanRencana(daftar, jumlah);
                break;

            case 4:
                if (profilSudahDiisi == 0) {
                    printf("\nMasukkan profil akademik terlebih dahulu!\n");
                } else {
                    hitungTarget(mhs, daftar, jumlah);
                }
                break;

            case 5:
                tampilkanTotalRekursif(daftar, jumlah);
                break;

            case 0:
                printf("\nTerima kasih telah menggunakan Planner SKS!\n");
                break;

            default:
                printf("\nPilihan tidak tersedia!\n");
        }

    } while (pilihan != 0);

    return 0;
}

/* 1. Input SKS dan IPK saat ini */
void inputProfil(Mahasiswa *mhs) {
    printf("\n--- Input Profil Akademik ---\n");
    printf("Total SKS yang sudah ditempuh : ");
    scanf("%d", &mhs->totalSKS);

    printf("IPK saat ini (0.0 - 4.0)      : ");
    scanf("%f", &mhs->ipk);

    printf("Profil berhasil disimpan!\n");
}

/* 2. Tambah mata kuliah ke dalam array */
void inputRencana(MataKuliah daftar[], int *jumlah) {
    if (*jumlah >= MAX_MK) {
        printf("\nDaftar mata kuliah sudah penuh!\n");
        return;
    }

    printf("\n--- Tambah Mata Kuliah ---\n");
    printf("Nama Mata Kuliah       : ");
    scanf(" %[^\n]", daftar[*jumlah].nama);

    printf("Jumlah SKS             : ");
    scanf("%d", &daftar[*jumlah].sks);

    printf("Target Nilai (0.0-4.0) : ");
    scanf("%f", &daftar[*jumlah].targetNilai);

    (*jumlah)++; // Menambah jumlah mata kuliah yang tersimpan
    printf("Mata kuliah berhasil ditambahkan!\n");
}

/* 3. Tampilkan semua mata kuliah yang sudah diinput */
void tampilkanRencana(MataKuliah daftar[], int jumlah) {
    printf("\n--- Daftar Rencana Mata Kuliah ---\n");
    if (jumlah == 0) {
        printf("Belum ada mata kuliah yang ditambahkan.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        printf("%d. %s | %d SKS | Target Nilai: %.2f\n",
               i + 1, daftar[i].nama, daftar[i].sks, daftar[i].targetNilai);
    }
}

/* 4. Hitung prediksi IPS dan IPK baru */
void hitungTarget(Mahasiswa mhs, MataKuliah daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nTambahkan rencana mata kuliah terlebih dahulu!\n");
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
    printf("\nTotal SKS Rencana (Rekursif): %d SKS\n", total);
}