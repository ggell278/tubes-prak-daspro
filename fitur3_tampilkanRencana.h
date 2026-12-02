:void tampilkanRencana() {
    printf("\n===== DAFTAR RENCANA MATA KULIAH =====\n");

    if (jumlahMK == 0) {
        printf("Belum ada rencana mata kuliah!\n");
        return;
    }

    for (int i = 0; i < jumlahMK; i++) {
        printf("%d. %s - %d SKS\n",
               i + 1, namaMK[i], sksMK[i]);
    }

    printf("=======================================\n");
}
