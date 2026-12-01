#include <stdio.h>

struct mahasiswa {
    int totalSKS;
    float ipk;
};

void inputProfil(struct mahasiswa *mhs) {
    printf("\n=== INPUT PROFIL AKADEMIK ===\n");

    printf("Masukkan total SKS yang telah ditempuh: ");
    scanf("%d", &mhs->totalSKS);

    printf("Masukkan IPK saat ini: ");
    scanf("%f", &mhs->ipk);

    if (mhs->totalSKS < 0 || mhs->totalSKS > 24 || mhs->ipk < 0 || mhs->ipk > 4) {
        printf("Data tidak valid!\n");
        mhs->totalSKS = 0;
        mhs->ipk = 0;
    } else {
        printf("Profil akademik berhasil disimpan!\n");
    }
}