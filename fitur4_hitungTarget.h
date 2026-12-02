#ifndef FITUR4_HITUNGTARGET_H
#define FITUR4_HITUNGTARGET_H

#include "struct.h"

// Menghitung prediksi IPS dan IPK mahasiswa
void hitungTarget(Mahasiswa mhs, MataKuliah daftar[], int jumlah)
{
    if (jumlah <= 0 || jumlah > MAX_MK)
    {
        printf("\nTambahkan rencana mata kuliah terlebih dahulu!\n");
        return;
    }

    if (mhs.totalSKS <= 0 || mhs.totalSKS > 24 ||
        !(mhs.ipk >= 0.0f && mhs.ipk <= 4.0f))
    {
        printf("\nProfil akademik belum valid. Periksa kembali profil!\n");
        return;
    }

    int sksBaru = 0;
    float mutuBaru = 0;

    // Menghitung total SKS dan mutu nilai semester depan
    for (int i = 0; i < jumlah; i++)
    {
        if (daftar[i].sks <= 0 ||
            !(daftar[i].targetNilai >= 0.0f &&
              daftar[i].targetNilai <= 4.0f))
        {
            printf("\nData rencana mata kuliah tidak valid!\n");
            return;
        }

        sksBaru += daftar[i].sks;
        mutuBaru += daftar[i].sks * daftar[i].targetNilai;
    }

    if (sksBaru <= 0 || sksBaru > 24)
    {
        printf("\nTotal SKS rencana harus berada pada rentang 1-24!\n");
        return;
    }

    // Menghitung mutu akademik dari semester sebelumnya
    float mutuLama = mhs.totalSKS * mhs.ipk;

    // Menghitung total SKS setelah semester depan
    int totalSKS = mhs.totalSKS + sksBaru;

    if (totalSKS <= 0)
    {
        printf("\nTotal SKS tidak valid. Simulasi tidak dapat dilakukan!\n");
        return;
    }

    // Menghitung prediksi IPS dan IPK akhir
    float ips = mutuBaru / sksBaru;
    float ipkAkhir = (mutuLama + mutuBaru) / totalSKS;

    printf("\n========== HASIL SIMULASI IPK ==========\n");
    printf("Total SKS Rencana : %d SKS\n", sksBaru);
    printf("Prediksi IPS      : %.2f\n", ips);
    printf("Prediksi IPK Akhir: %.2f\n", ipkAkhir);
    printf("========================================\n");
}

#endif