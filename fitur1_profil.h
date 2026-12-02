#ifndef FITUR1_PROFIL_H
#define FITUR1_PROFIL_H

#include "struct.h"

// Membersihkan sisa karakter input
void bersihkanInputProfil()
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF)
        ;
}

// Menginput profil akademik mahasiswa
void inputProfil(Mahasiswa *mhs)
{
    int input;

    printf("\n===== INPUT PROFIL AKADEMIK =====\n");

    do
    {
        printf("Masukkan total SKS yang telah ditempuh: ");
        input = scanf("%d", &mhs->totalSKS);

        if (input != 1)
        {
            printf("Input harus berupa angka bulat!\n");
            bersihkanInputProfil();
        }
        else if (mhs->totalSKS <= 0 || mhs->totalSKS > 24)
        {
            printf("Total SKS harus antara 1-24!\n");
            bersihkanInputProfil();
        }
        else
        {
            bersihkanInputProfil();
        }

    } while (input != 1 ||
             mhs->totalSKS <= 0 ||
             mhs->totalSKS > 24);

    do
    {
        printf("Masukkan IPK saat ini: ");
        input = scanf("%f", &mhs->ipk);

        if (input != 1)
        {
            printf("Input harus berupa angka!\n");
            bersihkanInputProfil();
        }
        else if (!(mhs->ipk >= 0.0f && mhs->ipk <= 4.0f))
        {
            printf("IPK harus berada pada rentang 0.00-4.00!\n");
            bersihkanInputProfil();
        }
        else
        {
            bersihkanInputProfil();
        }

    } while (input != 1 ||
             !(mhs->ipk >= 0.0f && mhs->ipk <= 4.0f));

    printf("\nProfil akademik berhasil disimpan!\n");
}

// Menampilkan profil akademik mahasiswa
void tampilkanProfil(Mahasiswa mhs)
{
    printf("\n===== PROFIL AKADEMIK MAHASISWA =====\n");
    printf("Total SKS Ditempuh : %d SKS\n", mhs.totalSKS);
    printf("IPK Saat Ini       : %.2f\n", mhs.ipk);
    printf("=====================================\n");
}

#endif