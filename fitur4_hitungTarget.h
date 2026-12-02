void hitungTarget(Mahasiswa mhs, MataKuliah daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\nTambahkan rencana mata kuliah terlebih dahulu!\n");
        return;
    }

    int sksBaru = 0;
    float mutuBaru = 0;

    for (int i = 0; i < jumlah; i++) {
        sksBaru += daftar[i].sks;
        mutuBaru += daftar[i].sks * daftar[i].targetNilai;
    }

    float mutuLama = mhs.totalSKS * mhs.ipk;
    int totalSKS = mhs.totalSKS + sksBaru;

    float ips = mutuBaru / sksBaru;
    float ipkAkhir = (mutuLama + mutuBaru) / totalSKS;

    printf("\n--- Hasil Simulasi IPK ---\n");
    printf("Total SKS Rencana : %d SKS\n", sksBaru);
    printf("Prediksi IPS      : %.2f\n", ips);
    printf("Prediksi IPK Akhir: %.2f\n", ipkAkhir);
}