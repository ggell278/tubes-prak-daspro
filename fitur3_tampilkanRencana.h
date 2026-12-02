#ifndef FITUR3_TAMPILKANRENCANA_H
#define FITUR3_TAMPILKANRENCANA_H

#include "struct.h"

// Menampilkan seluruh rencana mata kuliah
void tampilkanRencana(MataKuliah daftar[], int jumlah)
{
    printf("\n========== DAFTAR RENCANA MATA KULIAH ==========\n");

    if (jumlah == 0)
    {
        printf("Belum ada rencana mata kuliah!\n");
        return;
    }

    printf("%-5s %-25s %-10s %-15s\n",
           "No.", "Nama Mata Kuliah", "SKS", "Target Nilai");

    for (int i = 0; i < jumlah; i++)
    {
        printf("%-5d %-25s %-10d %-15.2f\n",
               i + 1,
               daftar[i].nama,
               daftar[i].sks,
               daftar[i].targetNilai);
    }

    printf("=================================================\n");
}

#endif