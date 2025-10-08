#include <iostream>
#include <cmath>
#include <cstdlib>  // untuk system("cls") dan system("pause")
using namespace std;

int main() {
    int pilihan;
    double a, b, hasil;
    char ulang;

    // ===== TAMPILAN PEMBUKA =====
    system("cls"); // bersihkan layar
    cout << "======================================================\n";
    cout << "    SELAMAT DATANG DI APLIKASI KALKULATOR ARITMATIKA  \n";
    cout << "======================================================\n";
    cout << "Program ini dibuat untuk membantu Anda\n";
    cout << "melakukan operasi aritmatika sederhana seperti:\n";
    cout << "Pertambahan, Pengurangan, Perkalian, Pembagian, Modulus, dan Jenis Bilangannya.\n";
    cout << "---------------------------------------------\n";
    cout << "Tekan tombol apapun untuk melanjutkan...\n";
    system("pause"); // tunggu pengguna menekan tombol
    system("cls");   // bersihkan layar lagi sebelum masuk ke aplikasi

    // ===== BAGIAN UTAMA KALKULATOR =====
    do {
        cout << "===========================================";
        cout << "\n=== KALKULATOR ARITMATIKA SEDERHANA ===\n";
        cout << "=========================================='";
        cout << "1. Pertambahan\n";
        cout << "2. Pengurangan\n";
        cout << "3. Perkalian\n";
        cout << "4. Pembagian\n";
        cout << "5. Modulus\n";
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;

        cout << "Masukkan bilangan pertama: "; cin >> a;
        cout << "Masukkan bilangan kedua: ";  cin >> b;

        switch (pilihan) {
            case 1:
                hasil = a + b;
                cout << a << " + " << b << " = " << hasil << endl;
                break;
            case 2:
                hasil = a - b;
                cout << a << " - " << b << " = " << hasil << endl;
                break;
            case 3:
                hasil = a * b;
                cout << a << " * " << b << " = " << hasil << endl;
                break;
            case 4:
                if (b != 0) {
                    hasil = a / b;
                    cout << a << " / " << b << " = " << hasil << endl;
                } else {
                    cout << "Error: Pembagian dengan nol tidak bisa!\n";
                    continue;
                }
                break;
            case 5:
                if (floor(a) == a && floor(b) == b && b != 0) {
                    long long ai = (long long)a;
                    long long bi = (long long)b;
                    long long res = ai % bi;
                    cout << ai << " % " << bi << " = " << res << endl;
                    hasil = res;
                } else if (b == 0) {
                    cout << "Error: Modulus dengan pembagi nol tidak bisa!\n";
                    continue;
                } else {
                    cout << "Error: Modulus hanya untuk bilangan bulat!\n";
                    continue;
                }
                break;
            default:
                cout << "Pilihan tidak tersedia!\n";
                continue;
        }

        // Menampilkan hasil tanpa nol tambahan di belakang
        if (floor(hasil) == hasil)
            cout << "\nHasil = " << (long long)hasil << endl;
        else
            cout << "\nHasil = " << hasil << endl;

        cout << "\nApakah ingin menghitung lagi? (y/n): ";
        cin >> ulang;

        if (ulang == 'y' || ulang == 'Y') {
            system("cls"); // reset tampilan jika ingin menghitung lagi
        }

    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nTerima kasih sudah menggunakan kalkulator ini!\n";
    cout << "Semoga harimu menyenangkan!\n";
    return 0;
}
