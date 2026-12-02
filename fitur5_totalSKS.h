int hitungRekursif(MataKuliah daftar[], int n) {
    if (n == 0) {
        return 0; // Basis rekursi: berhenti jika data habis
    }
    return daftar[n - 1].sks + hitungRekursif(daftar, n - 1);
}

/* 5. Tampilkan total SKS dari fungsi rekursif */
void tampilkanTotalRekursif(MataKuliah daftar[], int jumlah) {
    int total = hitungRekursif(daftar, jumlah);
    printf("\nTotal SKS Rencana : %d SKS\n", total);
}