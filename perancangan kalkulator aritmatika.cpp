#include <iostream>
#include <cmath>
#include <cstdlib>
#include <windows.h> // efek tulisan dan warna
using namespace std;

// === untuk efek ketikan ===
void ketik(const string &text, int delay = 40) {
    for (char c : text) {
        cout << c << flush;
        Sleep(delay);
    }
    cout << endl;
}

// === untuk warna ===
void warna(int kode) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kode);
}

// === untuk mengecek apakah bilangan integer ===
bool isInteger(double x) {
    return floor(x) == x;
}

// === untuk menampilkan jenis bilangan ===
void jenisBilangan(double x) {
    warna(11);
    cout << "\n=== Jenis Bilangan ===\n";
    warna(7);

    if (isInteger(x)) {
        long long n = (long long)x;
        cout << "- Bilangan Bulat\n";
        if (n >= 0) cout << "- Bilangan Cacah\n";
        if (n > 0) cout << "- Bilangan Asli\n";
        if (n % 2 == 0) cout << "- Bilangan Genap\n";
        else cout << "- Bilangan Ganjil\n";
        cout << "- Bilangan Rasional\n";
    } else {
        cout << "- Bilangan Desimal\n";
        cout << "- Bilangan Pecahan\n";
        cout << "- Bilangan Rasional (Desimal terbatas)\n";
    }

    if (x > 0) cout << "- Bilangan Positif\n";
    else if (x < 0) cout << "- Bilangan Negatif\n";
    else cout << "- Nol\n";
}

// === tampilan awal / pembuka ===
void tampilanAwal() {
    system("cls");
    warna(10);
    cout << "======================================================\n";
    cout << "    SELAMAT DATANG DI APLIKASI KALKULATOR ARITMATIKA  \n";
    cout << "======================================================\n";
    warna(7);
    cout << "Program ini dibuat untuk membantu Anda\n";
    cout << "melakukan operasi aritmatika sederhana seperti:\n";
    cout << "Pertambahan, Pengurangan, Perkalian, Pembagian, Modulus,\n";
    cout << "dan menampilkan Jenis Bilangannya.\n";
    cout << "------------------------------------------------------\n";
    cout << "Tekan tombol apapun untuk melanjutkan...\n";
    system("pause");
    system("cls");
}

// === Program utama ===
int main() {
    int pilihan;
    double a, b, hasil;
    char ulang;

    while (true) { // agar bisa restart dari awal
        tampilanAwal();

        do {
            warna(11);
            cout << "=======================================\n";
            cout << "=== KALKULATOR ARITMATIKA SEDERHANA ===\n";
            cout << "=======================================\n";
            warna(7);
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
                        warna(12);
                        cout << "Error: Pembagian dengan nol tidak bisa!\n";
                        warna(7);
                        continue;
                    }
                    break;
                case 5:
                    if (isInteger(a) && isInteger(b) && b != 0) {
                        long long ai = (long long)a;
                        long long bi = (long long)b;
                        long long res = ai % bi;
                        cout << ai << " % " << bi << " = " << res << endl;
                        hasil = res;
                    } else if (b == 0) {
                        warna(12);
                        cout << "Error: Modulus dengan pembagi nol tidak bisa!\n";
                        warna(7);
                        continue;
                    } else {
                        warna(12);
                        cout << "Error: Modulus hanya untuk bilangan bulat!\n";
                        warna(7);
                        continue;
                    }
                    break;
                default:
                    warna(12);
                    cout << "Pilihan tidak tersedia!\n";
                    warna(7);
                    continue;
            }

            // Menampilkan hasil dan jenis bilangan
            cout << "\nHasil = ";
            if (isInteger(hasil))
                cout << (long long)hasil << endl;
            else
                cout << hasil << endl;

            jenisBilangan(hasil);

            // Tanya ulang
            cout << "\nApakah ingin menghitung lagi? (y/n): ";
            cin >> ulang;

            if (ulang == 'y' || ulang == 'Y') {
                system("cls");
            } else if (ulang == 'n' || ulang == 'N') {
                system("cls");
                warna(10);
                ketik("Terima kasih sudah menggunakan kalkulator ini...");
                ketik("Kembali ke menu utama...");
                warna(7);
                system("pause");
                break; // keluar dari loop kalkulator, tapi tidak keluar dari program
            }

        } while (ulang == 'y' || ulang == 'Y');
    }

    return 0;
}
