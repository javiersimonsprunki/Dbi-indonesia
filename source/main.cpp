#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>

// Fungsi untuk menggambar antarmuka menu utama dalam Bahasa Indonesia
void tampilkanMenu() {
    consoleClear();
    printf("==================================================\n");
    printf("          NINTENDO SWITCH PUSAT UNDUHAN           \n");
    printf("==================================================\n");
    printf("[A] - Muat Daftar Game dari Server\n");
    printf("[X] - Unduh File Game Terpilih\n");
    printf("[Y] - Cek Ruang Kosong SD Card\n");
    printf("[+] - Keluar dari Aplikasi\n");
    printf("--------------------------------------------------\n");
    printf("Status: Menunggu perintah...\n");
}

int main(int argc, char **argv) {
    // Inisialisasi konsol teks libnx
    consoleInit(NULL);

    // Inisialisasi sistem input controller (libnx modern)
    PadState pad;
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);

    // Inisialisasi modul jaringan
    socketInitializeDefault();

    tampilkanMenu();

    // Loop utama aplikasi
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 tombolTekan = padGetButtonsDown(&pad);

        // Tombol Plus (+) untuk keluar aplikasi kembali ke Homebrew Launcher
        if (tombolTekan & HidNpadButton_Plus) break;

        // Jika tombol A ditekan (Mengambil daftar)
        if (tombolTekan & HidNpadButton_A) {
            consoleClear();
            printf("[Proses] Menghubungkan ke server...\n");
            consoleUpdate(NULL);
            svcSleepThread(1000000000ULL); // Jeda 1 detik
            printf("[Sukses] Daftar game berhasil dimuat!\n");
            printf("\nTekan (B) untuk kembali ke menu utama.\n");
        }

        // Jika tombol X ditekan (Simulasi unduh game)
        if (tombolTekan & HidNpadButton_X) {
            consoleClear();
            printf("[Proses] Memulai pengunduhan game...\n\n");

            // Simulasi proses unduh menggunakan persentase
            for (int i = 0; i <= 100; i += 25) {
                printf("Mengunduh... %d%%\n", i);
                consoleUpdate(NULL); // Agar teks persentase langsung muncul per tahap
                svcSleepThread(500000000ULL); // Jeda setengah detik
            }

            printf("\n[Selesai] Game berhasil diunduh!\n");
            printf("\nTekan (B) untuk kembali ke menu utama.\n");
        }

        // Jika tombol Y ditekan (Cek memori)
        if (tombolTekan & HidNpadButton_Y) {
            consoleClear();
            printf("[Informasi Sistem]\n");
            printf("Penyimpanan Kartu SD: Terbaca aman\n");
            printf("Format direktori: sdmc:/switch/\n");
            printf("\nTekan (B) untuk kembali ke menu utama.\n");
        }

        // Tombol B untuk kembali ke menu utama
        if (tombolTekan & HidNpadButton_B) {
            tampilkanMenu();
        }

        consoleUpdate(NULL);
    }

    // Tutup jaringan dan matikan konsol sebelum keluar
    socketExit();
    consoleExit(NULL);
    return 0;
}
