#include <stdio.h>

// Panggil file header
#include "struct.h"
#include "fitur1_profil.h"
#include "fitur2_rencana.h"
#include "fitur3_tampilkanRencana.h"
#include "fitur4_hitungTarget.h"
#include "fitur5_totalSKS.h"
#include"fitur6_fileHandling.h"

// Menu utama
void menu()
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
    printf("6. Simpan Data secara permanen\n");
    printf("0. Keluar\n");

    printf("===================================================\n");
}

// Membersihkan sisa karakter input
void bersihkan()
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF)
        ;
}

int main()
{
    // Deklarasi variabel untuk menyimpan data mahasiswa dan mata kuliah
    Mahasiswa mhs = {0};
    MataKuliah daftar[MAX_MK];

    int jumlah = 0;
    int pilihan, input;
    int profilSudahDiisi = 0;

    // Menampilkan menu saat program pertama kali dijalankan
    menu();

    do
    {
        printf("Pilih menu: ");
        input = scanf("%d", &pilihan);

        if (input == EOF)
        {
            printf("\nInput dihentikan.\n");
            break;
        }

        bersihkan();

        // Validasi input angka
        if (input != 1)
        {
            printf("%5s Input harus berupa angka!\n", "[!]");
            pilihan = -1;
        }
        else
        {
            // Menjalankan fitur berdasarkan pilihan
            switch (pilihan)
            {
            case 1:
                // Panggil fitur input profil
                inputProfil(&mhs);
                profilSudahDiisi = 1;

                if (profilSudahDiisi == 1)
                {
                    tampilkanProfil(mhs);
                }
                break;

            case 2:
                // Cek apakah profil sudah diisi
                if (profilSudahDiisi == 0)
                {
                    printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                }
                else
                {
                    inputRencana(daftar, &jumlah);
                }
                break;

            case 3:
                // Cek apakah profil sudah diisi
                if (profilSudahDiisi == 0)
                {
                    printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                }
                else
                {
                    tampilkanRencana(daftar, jumlah);
                }
                break;

            case 4:
                // Cek apakah profil sudah diisi
                if (profilSudahDiisi == 0)
                {
                    printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                }
                else
                {
                    hitungTarget (mhs, daftar, jumlah);
                }
                break;

            case 5:
                // Cek apakah profil sudah diisi
                if (profilSudahDiisi == 0)
                {
                    printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                }
                else
                {
                    tampilkanTotalRekursif(daftar, jumlah);
                }
                break;

                case 6:
                // Cek apakah profil sudah diisi
                if (profilSudahDiisi == 0)
                {
                    printf("%5s Masukkan profil akademik terlebih dahulu!\n", "[!]");
                }
                else
                {
                    simpanDataAkademik(mhs, daftar, jumlah);
                }
                break;

            case 0:
                printf("%7s Terima kasih telah menggunakan Planner SKS!\n", "[^v^]");
                break;

            default:
                printf("%5s Pilihan tidak tersedia!\n", "[!]");
            }
        }

        if (pilihan >= 1 && pilihan <= 6)
            menu();

        printf("\n");

    } while (pilihan != 0);

    return 0;
}