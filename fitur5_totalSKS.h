#ifndef FITUR5_TOTALSKS_H
#define FITUR5_TOTALSKS_H

#include "struct.h"

// Menghitung total SKS menggunakan rekursi
int hitungRekursif(MataKuliah daftar[], int n)
{
    // Kondisi berhenti ketika seluruh data sudah dijumlahkan
    if (n <= 0)
        return 0;

    // Menjumlahkan SKS terakhir dengan hasil rekursi sebelumnya
    return daftar[n - 1].sks + hitungRekursif(daftar, n - 1);
}

// Menampilkan total SKS rencana mata kuliah
void tampilkanTotalRekursif(MataKuliah daftar[], int jumlah)
{
    if (jumlah <= 0 || jumlah > MAX_MK)
    {
        printf("\nBelum ada rencana mata kuliah!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++)
    {
        if (daftar[i].sks <= 0)
        {
            printf("\nData SKS tidak valid. Total tidak dapat dihitung!\n");
            return;
        }
    }

    int total = hitungRekursif(daftar, jumlah);

    printf("\n===== TOTAL SKS RENCANA =====\n");
    printf("Total SKS Rencana : %d SKS\n", total);
    printf("=============================\n");
}

#endif