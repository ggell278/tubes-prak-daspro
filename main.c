#include <stdio.h>
<<<<<<< HEAD
#include "struktur.h"
#include "fitur1_profil.h"
#include "fitur2_rencana.h"
#include "fitur3_daftar.h"
#include "fitur4_simulasi.h"
#include "fitur5_rekursif.h"

int main()
{
    Mahasiswa mhs = {0, 0.0};
    MataKuliah daftar[MAX_MK];

    int jumlah = 0;
    int pilihan;
    int profilSudahDiisi = 0;

    do
    {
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

        switch (pilihan)
        {
        case 1:
            inputProfil(&mhs);

            if (mhs.totalSKS >= 0 &&
                mhs.ipk >= 0 && mhs.ipk <= 4)
            {
                profilSudahDiisi = 1;
            }
            else
            {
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
            if (profilSudahDiisi == 0)
            {
                printf("\nMasukkan profil akademik terlebih dahulu!\n");
            }
            else
            {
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
=======

int main(){
    printf("Hello world!");
>>>>>>> main
}