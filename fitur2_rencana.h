void inputRencana(struct mataKuliah daftar[], int *jumlah) {
    int banyak;

    printf("\n--- TAMBAH RENCANA MATA KULIAH ---\n");
    printf("Jumlah mata kuliah yang diambil: ");
    scanf("%d", &banyak);

    // Validasi biar tidak melebihi batas MAX_MK (20)
    if (banyak <= 0 || (*jumlah + banyak) > MAX_MK) {
        printf("Jumlah tidak valid atau melebihi batas maksimal (%d MK)!\n", MAX_MK);
        return;
    }

    // Perulangan input nama dan SKS mata kuliah
    for (int i = 0; i < banyak; i++) {
        int idx = *jumlah + i;
        printf("\nMata Kuliah ke-%d\n", idx + 1);
        
        printf("Nama Mata Kuliah : ");
        scanf(" %[^\n]", daftar[idx].nama);

        printf("Jumlah SKS       : ");
        scanf("%d", &daftar[idx].sks);
    }

    *jumlah += banyak; // Update jumlah total MK menggunakan pointer
    printf("\nBerhasil menyimpan %d mata kuliah!\n", banyak);
}