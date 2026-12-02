#ifndef FITUR6_FILEHANDLING_H
#define FITUR6_FILEHANDLING_H

#include "struct.h"

// Menyimpan data akademik ke dalam file
void simpanDataAkademik(Mahasiswa mhs, MataKuliah daftar[], int jumlah)
{
    FILE *file;

    file = fopen("data_akademik.txt", "w");

    if (file == NULL)
    {
        printf("\nGagal membuka file!\n");
        return;
    }

    fprintf(file, "===== DATA AKADEMIK MAHASISWA =====\n\n");

    fprintf(file, "Total SKS yang Telah Ditempuh : %d SKS\n", mhs.totalSKS);
    fprintf(file, "IPK Saat Ini                 : %.2f\n", mhs.ipk);

    fprintf(file, "\n===== RENCANA MATA KULIAH SEMESTER DEPAN =====\n\n");

    if (jumlah == 0)
    {
        fprintf(file, "Belum ada rencana mata kuliah.\n");
    }
    else
    {
        for (int i = 0; i < jumlah; i++)
        {
            fprintf(file, "Mata Kuliah ke-%d\n", i + 1);
            fprintf(file, "Nama Mata Kuliah : %s\n", daftar[i].nama);
            fprintf(file, "Jumlah SKS       : %d SKS\n", daftar[i].sks);
            fprintf(file, "Target Nilai     : %.2f\n\n", daftar[i].targetNilai);
        }
    }

    fclose(file);

    printf("\nData akademik berhasil disimpan!\n");
    printf("Nama file: data_akademik.txt\n");
}

// Membaca dan menampilkan data dari file
void bacaDataAkademik()
{
    FILE *file;
    char karakter;

    file = fopen("data_akademik.txt", "r");

    if (file == NULL)
    {
        printf("\nFile data akademik belum tersedia!\n");
        return;
    }

    printf("\n===== DATA AKADEMIK DARI FILE =====\n\n");

    while ((karakter = fgetc(file)) != EOF)
    {
        putchar(karakter);
    }

    fclose(file);

    printf("\n====================================\n");
}

#endif