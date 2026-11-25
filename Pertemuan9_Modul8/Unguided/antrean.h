#ifndef ANTREAN_H
#define ANTREAN_H

typedef int dataAngka;
const int KAPASITAS_ANTREAN = 5;

struct Antrean {
    dataAngka isi[KAPASITAS_ANTREAN];
    int depan;
    int belakang;
};

void buatAntrean(Antrean &A);
bool antreanKosong(Antrean A);
bool antreanPenuh(Antrean A);
void tampilInfo(Antrean A);

// Alternatif 1: depan diam (0), belakang bergerak (geser saat keluar)
void masukAlt1(Antrean &A, dataAngka x);
dataAngka keluarAlt1(Antrean &A);

// Alternatif 2: depan bergerak, belakang bergerak (geser saat penuh semu)
void masukAlt2(Antrean &A, dataAngka x);
dataAngka keluarAlt2(Antrean &A);

// Alternatif 3: depan dan belakang berputar (circular modulo KAPASITAS_ANTREAN)
void masukAlt3(Antrean &A, dataAngka x);
dataAngka keluarAlt3(Antrean &A);

#endif