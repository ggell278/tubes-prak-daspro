#ifndef FITUR2_INPUTRENCANA_H
#define FITUR2_INPUTRENCANA_H

#include <stdio.h>
#include "struct.h"

// Membersihkan sisa karakter input
void bersihkanInputMK()
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF)
        ;
}

// Memeriksa apakah nama mata kuliah kosong
int cekNamaKosong(char nama[])
{
    int i = 0;

    while (nama[i] != '\0')
    {
        if (nama[i] != ' ' && nama[i] != '\t')
            return 0;
        i++;
    }

    return 1;
}

// Membandingkan nama mata kuliah
int cekNamaSama(char nama1[], char nama2[])
{
    int i = 0;

    while (nama1[i] != '\0' && nama2[i] != '\0')
    {
        if (nama1[i] != nama2[i])
            return 0;
        i++;
    }

    return nama1[i] == '\0' && nama2[i] == '\0';
}

// Menambahkan beberapa rencana mata kuliah
void inputRencana(MataKuliah daftar[], int *jumlah)
{
    int banyak, input;
    int totalSKS = 0;

    printf("\n--- TAMBAH RENCANA MATA KULIAH ---\n");

    do
    {
        printf("Jumlah mata kuliah yang diambil: ");
        input = scanf("%d", &banyak);

        if (input != 1)
        {
            printf("Input harus berupa angka bulat!\n");
            bersihkanInputMK();
        }
        else if (banyak <= 0 || (*jumlah + banyak) > MAX_MK)
        {
            printf("Jumlah tidak valid atau melebihi batas maksimal (%d MK)!\n", MAX_MK);
            bersihkanInputMK();
        }
        else
        {
            bersihkanInputMK();
        }

    } while (input != 1 || banyak <= 0 || (*jumlah + banyak) > MAX_MK);

    // Menghitung total SKS yang sudah direncanakan
    for (int i = 0; i < *jumlah; i++)
    {
        totalSKS += daftar[i].sks;
    }

    // Perulangan input nama, SKS, dan target nilai
    for (int i = 0; i < banyak; i++)
    {
        int idx = *jumlah;
        int duplikat = 0;

        printf("\nMata Kuliah ke-%d\n", idx + 1);

        do
        {
            printf("Nama Mata Kuliah : ");

            if (fgets(daftar[idx].nama, sizeof(daftar[idx].nama), stdin) == NULL)
                return;

            int j = 0;
            while (daftar[idx].nama[j] != '\0' &&
                   daftar[idx].nama[j] != '\n')
                j++;

            if (daftar[idx].nama[j] == '\n')
            {
                daftar[idx].nama[j] = '\0';
            }
            else
            {
                bersihkanInputMK();
                printf("Nama terlalu panjang! Maksimal 49 karakter.\n");
                daftar[idx].nama[0] = '\0';
                continue;
            }

            if (cekNamaKosong(daftar[idx].nama))
            {
                printf("Nama mata kuliah tidak boleh kosong!\n");
                continue;
            }

            duplikat = 0;

            for (int k = 0; k < *jumlah; k++)
            {
                if (cekNamaSama(daftar[k].nama, daftar[idx].nama))
                {
                    duplikat = 1;
                    break;
                }
            }

            if (duplikat)
                printf("Mata kuliah sudah terdaftar!\n");

        } while (cekNamaKosong(daftar[idx].nama) || duplikat);

        do
        {
            printf("Jumlah SKS       : ");
            input = scanf("%d", &daftar[idx].sks);

            if (input != 1)
            {
                printf("Input harus berupa angka bulat!\n");
                bersihkanInputMK();
            }
            else if (daftar[idx].sks <= 0)
            {
                printf("Jumlah SKS harus lebih dari 0!\n");
                bersihkanInputMK();
            }
            else if (totalSKS + daftar[idx].sks > 24)
            {
                printf("Total SKS rencana tidak boleh melebihi 24!\n");
                bersihkanInputMK();
            }
            else
            {
                bersihkanInputMK();
            }

        } while (input != 1 ||
                 daftar[idx].sks <= 0 ||
                 totalSKS + daftar[idx].sks > 24);

        do
        {
            printf("Target Nilai (0.0-4.0): ");
            input = scanf("%f", &daftar[idx].targetNilai);

            if (input != 1)
            {
                printf("Input harus berupa angka!\n");
                bersihkanInputMK();
            }
            else if (!(daftar[idx].targetNilai >= 0.0 &&
                       daftar[idx].targetNilai <= 4.0))
            {
                printf("Target nilai harus antara 0.0-4.0!\n");
                bersihkanInputMK();
            }
            else
            {
                bersihkanInputMK();
            }

        } while (input != 1 ||
                 !(daftar[idx].targetNilai >= 0.0 &&
                   daftar[idx].targetNilai <= 4.0));

        totalSKS += daftar[idx].sks;
        (*jumlah)++;
    }

    printf("\nBerhasil menyimpan %d mata kuliah!\n", banyak);
}

#endif