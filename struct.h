#ifndef STRUCT_H
#define STRUCT_H

#define MAX_MK 20

// Struktur data mahasiswa
typedef struct Mahasiswa {
    int totalSKS;
    float ipk;
} Mahasiswa;

// Struktur data mata kuliah
typedef struct {
    char nama[50];
    int sks;
    float targetNilai;
} MataKuliah;

#endif