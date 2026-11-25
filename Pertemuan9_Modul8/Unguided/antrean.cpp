#include "antrean.h"
#include <iostream>

using namespace std;

void buatAntrean(Antrean &A) {
    A.depan = -1;
    A.belakang = -1;
}

bool antreanKosong(Antrean A) {
    return (A.depan == -1 && A.belakang == -1);
}

bool antreanPenuh(Antrean A) {
    return (((A.belakang + 1) % KAPASITAS_ANTREAN) == A.depan);
}

// ================= ALTERNATIF 1: depan diam, belakang bergerak =================
void masukAlt1(Antrean &A, dataAngka x) {
    if (A.belakang == KAPASITAS_ANTREAN - 1) {
        cout << "Antrean penuh!" << endl;
        return;
    }
    if (antreanKosong(A)) {
        A.depan = 0;
        A.belakang = 0;
    } else {
        A.belakang++;
    }
    A.isi[A.belakang] = x;
}

dataAngka keluarAlt1(Antrean &A) {
    if (antreanKosong(A)) {
        return -1;
    }
    dataAngka x = A.isi[A.depan];
    for (int i = 0; i < A.belakang; i++) {
        A.isi[i] = A.isi[i + 1];
    }
    A.belakang--;
    if (A.belakang < 0) {
        A.depan = -1;
        A.belakang = -1;
    }
    return x;
}

// ================= ALTERNATIF 2: depan bergerak, belakang bergerak =================
void masukAlt2(Antrean &A, dataAngka x) {
    if (A.depan == 0 && A.belakang == KAPASITAS_ANTREAN - 1) {
        cout << "Antrean penuh!" << endl;
        return;
    }
    if (antreanKosong(A)) {
        A.depan = 0;
        A.belakang = 0;
    } else {
        if (A.belakang == KAPASITAS_ANTREAN - 1) {
            int selisih = A.depan;
            for (int i = A.depan; i <= A.belakang; i++) {
                A.isi[i - selisih] = A.isi[i];
            }
            A.belakang = A.belakang - selisih;
            A.depan = 0;
        }
        A.belakang++;
    }
    A.isi[A.belakang] = x;
}

dataAngka keluarAlt2(Antrean &A) {
    if (antreanKosong(A)) {
        return -1;
    }
    dataAngka x = A.isi[A.depan];
    A.depan++;
    if (A.depan > A.belakang) {
        A.depan = -1;
        A.belakang = -1;
    }
    return x;
}

// ================= ALTERNATIF 3: depan dan belakang berputar =================
void masukAlt3(Antrean &A, dataAngka x) {
    if (antreanPenuh(A)) {
        cout << "Antrean penuh!" << endl;
        return;
    }
    if (antreanKosong(A)) {
        A.depan = 0;
        A.belakang = 0;
    } else {
        A.belakang = (A.belakang + 1) % KAPASITAS_ANTREAN;
    }
    A.isi[A.belakang] = x;
}

dataAngka keluarAlt3(Antrean &A) {
    if (antreanKosong(A)) {
        return -1;
    }
    dataAngka x = A.isi[A.depan];
    if (A.depan == A.belakang) {
        A.depan = -1;
        A.belakang = -1;
    } else {
        A.depan = (A.depan + 1) % KAPASITAS_ANTREAN;
    }
    return x;
}

// ================= TAMPIL INFO =================
void tampilInfo(Antrean A) {
    cout << A.depan << " - " << A.belakang << " \t| ";
    if (antreanKosong(A)) {
        cout << "empty queue" << endl;
        return;
    }
    int i = A.depan;
    while (true) {
        cout << A.isi[i] << " ";
        if (i == A.belakang) {
            break;
        }
        i = (i + 1) % KAPASITAS_ANTREAN;
    }
    cout << endl;
}