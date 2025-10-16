#include <iostream>
#include <cmath>
#include <cstdlib>
#include <windows.h> // efek tulisan dan warna
#include <sstream>
using namespace std;

// === efek ketikan ===
void ketik(const string &text, int delay = 20) {
    for (char c : text) {
        cout << c << flush;
        Sleep(delay);
    }
    cout << endl;
}

// === pause ===
void tekanenter() {
    cout << "Tekan Enter untuk melanjutkan... ";
    cin.ignore();
    cin.get();
}

// === warna ===
void warna(int kode) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kode);
}

// === cek bilangan bulat ===
bool isInteger(double x) {
    return floor(x) == x;
}

// === parsing input pecahan (misal "3/4") ===
double parseInput(string input) {
    if (input.find('/') != string::npos) {
        double pembilang, penyebut;
        char slash;
        stringstream ss(input);
        ss >> pembilang >> slash >> penyebut;
        if (penyebut == 0) {
            warna(12);
            cout << "Error: Penyebut tidak boleh 0!\n";
            warna(7);
            return NAN;
        }
        return pembilang / penyebut;
    } else {
        return stod(input);
    }
}

// === batas nilai ===
bool inLimit(double x, double limit = 1e6) {
    return fabs(x) <= limit;
}

// === tampilkan jenis bilangan ===
void jenisBilangan(double x) {
    warna(11);
    cout << "\n=== Jenis Bilangan ===\n";
    warna(7);

    string jenis = "";

    if (isInteger(x)) {
        long long n = (long long)x;
        jenis += "Bilangan Bulat, ";
        if (n >= 0) jenis += "Bilangan Cacah, ";
        if (n > 0) jenis += "Bilangan Asli, ";
        if (n % 2 == 0) jenis += "Bilangan Genap, ";
        else jenis += "Bilangan Ganjil, ";
        jenis += "Bilangan Rasional, ";
    } else {
        jenis += "Bilangan Desimal, Bilangan Pecahan, Bilangan Rasional (Desimal terbatas), ";
    }

    if (x > 0) jenis += "Bilangan Positif";
    else if (x < 0) jenis += "Bilangan Negatif";
    else jenis += "Nol";

    cout << jenis << endl;
}

// === tampilan awal / pembuka ===
void tampilanAwal() {
    system("cls");
    warna (3);
    cout << "======================================================\n";
    cout << "    SELAMAT DATANG DI APLIKASI KALKULATOR ARITMATIKA  \n";
    cout << "======================================================\n";
    cout << "Program ini dibuat untuk membantu Anda\n";
    cout << "melakukan operasi aritmatika sederhana seperti:\n";
    cout << "Pertambahan, Pengurangan, Perkalian, Pembagian, Modulus,\n";
    cout << "dan menampilkan Jenis Bilangannya.\n";
    cout << "------------------------------------------------------\n";
    cout << "Tekan tombol apapun untuk melanjutkan...\n";
    system("pause");
    system("cls");
}

// === halaman keluar (baru) ===
void halamanKeluar() {
    system("cls");
    warna(10);
    ketik("\nTerima kasih sudah menggunakan Kalkulator Kelompok 8 ><");
    ketik("Semoga harimu menyenangkan dan penuh semangat!");
    warna(11);
    cout << "\n----------------------------------------------\n";
    warna(7);
    tekanenter();
    exit(0);
}

// === program utama ===
int main() {
    int pilihan;
    double a, b, hasil;
    string sa, sb;
    const double LIMIT = 1e12;
    char ulang;

    while (true) { // agar bisa restart dari awal
        tampilanAwal();

        do {
            warna(11);
            cout << "=======================================\n";
            cout << "=== KALKULATOR ARITMATIKA SEDERHANA ===\n";
            cout << "=======================================\n";
            warna(7);
            cout << "0. Keluar\n";
            cout << "1. Pertambahan\n";
            cout << "2. Pengurangan\n";
            cout << "3. Perkalian\n";
            cout << "4. Pembagian\n";
            cout << "5. Modulus\n";
            cout << "Pilih menu (0-5): ";
            cin >> pilihan;

            if (pilihan == 0) halamanKeluar();

            cout << "Masukkan bilangan pertama: ";
            cin >> sa;
            cout << "Masukkan bilangan kedua: ";
            cin >> sb;

            a = parseInput(sa);
            b = parseInput(sb);

            if (isnan(a) || isnan(b)) continue;

            if (!inLimit(a, LIMIT) || !inLimit(b, LIMIT)) {
                warna(12);
                cout << "Error: Nilai melebihi batas ±" << LIMIT << "!\n";
                warna(7);
                tekanenter();
                system("cls");
                continue;
            }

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

            cout << "\nHasil = ";
            if (isInteger(hasil))
                cout << (long long)hasil << endl;
            else
                cout << hasil << endl;

            jenisBilangan(hasil);

            // tampilkan limit
            warna(11);
            cout << "\n(Batas nilai maksimum: ±" << LIMIT << ")\n";
            warna(7);

            // menu akhir
            cout << "\nApa yang ingin Anda lakukan selanjutnya?\n";
            cout << "1. Hitung lagi\n";
            cout << "2. Kembali ke menu utama\n";
            cout << "3. Keluar dari program\n";
            cout << "Pilih (1-3): ";
            int lanjut;
            cin >> lanjut;

            if (lanjut == 1) {
                system("cls");
                continue;
            } else if (lanjut == 2) {
                system("cls");
                break;
            } else if (lanjut == 3) {
                halamanKeluar();
            } else {
                warna(12);
                cout << "Pilihan tidak dikenal, kembali ke menu utama.\n";
                warna(7);
                system("cls");
                break;
            }

        } while (true);
    }

    return 0;
}
