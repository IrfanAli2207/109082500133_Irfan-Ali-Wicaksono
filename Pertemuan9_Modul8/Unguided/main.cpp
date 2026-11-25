#include "antrean.h"
#include <iostream>

using namespace std;

void ujiAlternatif(int mode) {
    Antrean A;
    buatAntrean(A);

    cout << "\n=== ALTERNATIF " << mode << " ===" << endl;
    cout << "------------------------------------------" << endl;
    cout << " H - T \t| Queue info" << endl;
    cout << "------------------------------------------" << endl;

    auto tambah = [&](dataAngka x) {
        if (mode == 1) masukAlt1(A, x);
        else if (mode == 2) masukAlt2(A, x);
        else masukAlt3(A, x);
    };

    auto ambil = [&]() -> dataAngka {
        if (mode == 1) return keluarAlt1(A);
        else if (mode == 2) return keluarAlt2(A);
        else return keluarAlt3(A);
    };

    tampilInfo(A);
    tambah(5); tampilInfo(A);
    tambah(2); tampilInfo(A);
    tambah(7); tampilInfo(A);
    ambil();   tampilInfo(A);
    tambah(4); tampilInfo(A);
    ambil();   tampilInfo(A);
    ambil();   tampilInfo(A);
    ambil();   tampilInfo(A);
}

int main() {
    cout << "Hello World" << endl;
    ujiAlternatif(1);
    ujiAlternatif(2);
    ujiAlternatif(3);
    return 0;
}