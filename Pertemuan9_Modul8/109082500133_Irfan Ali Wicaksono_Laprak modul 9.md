# <h1 align="center">Laporan Praktikum Modul 8 QUEUE    </h1>
<p align="center">Irfan Ali Wicaksono - 109082500133</p>

## Dasar Teori
Queue (antrean) adalah struktur data linier yang bekerja berdasarkan prinsip FIFO (First In, First Out), yaitu elemen yang pertama kali masuk akan diproses atau keluar terlebih dahulu. Dalam konsep antrean, penambahan elemen umumnya dilakukan pada bagian belakang (tail) dan pengambilan/penghapusan elemen dilakukan pada bagian depan (head).

### A.Komponen & Representasi Queue  <br/>


#### 1. Komponen-Komponen dalam Queue
- Representasi Pointer (Linked List): Menggunakan node yang memuat data (info) dan pointer ke elemen berikutnya (next),    serta dikontrol oleh pointer head (elemen terdepan) dan tail (elemen terakhir). Queue kosong ditandai dengan head dan tail bernilai Nil (NULL).

- Representasi Tabel (Array): Menggunakan array berindeks untuk menyimpan elemen dan variabel indeks integer head serta tail untuk melacak posisi elemen depan dan belakang.


#### 2. Perbedaan Representasi Tabel dan Pointer
- Representasi Tabel: Jumlah antrean terbatas (kapasitas tetap sesuai ukuran array) dan tidak memiliki manajemen memori dinamis per elemen.

- Representasi Pointer: Jumlah antrean relatif tidak terbatas (selama memori tersedia) dan memiliki manajemen memori melalui alokasi serta dealokasi node.


### B. Operasi-Operasi Dasar dalam Queue

- Insert / Enqueue: Operasi menambahkan elemen baru ke bagian akhir/belakang antrean (tail) sesuai aturan kondisi kosong, penuh, atau pergerakan indeks yang berlaku.

- Delete / Dequeue: Operasi mengambil dan menghapus elemen dari bagian awal/depan antrean (head) sesuai prinsip FIFO, lalu memperbarui posisi head/tail atau mengosongkan antrean jika elemen sudah habis.

- Operasi Pendukung (ADT): Meliputi pengecekan kondisi kosong (isEmpty) dan penuh (isFull), pembuatan antrean kosong (CreateQueue), pencarian/penghitungan elemen, serta penampilan isi antrean (printInfo / viewQueue).



## Guided 1

### 1. queue.h

```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif
    
```


### 2. queue.cpp

```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}

  
```

### 3. main.cpp

```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}



```
### Output guided 1 :

##### Output 1
![Output Guided 1](output1-guided1-modul9.png)

penjelasan singkat guided 1
Program ini mendemonstrasikan struktur data queue (FIFO) dengan operasi dasar seperti cek kosong (isEmpty), tambah elemen (insert), hitung jumlah elemen (nbList), cari elemen (findElm/fFindElm), hapus elemen terdepan (deleteQueue), hingga mengosongkan seluruh antrean (delAll).


## Guided 2

### 1. queue-array.h

```C++
#ifndef QUEUE_ARRAY_H
#define QUEUE_ARRAY_H

#include <string>

const int MAKSIMAL = 5;

struct queue {
    std::string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isEmpty(queue Q);
void CreateQueue(queue &Q);

// Implementasi 1: Head diam di 0, geser saat deQueue
bool Impl1_isFull(queue Q);
void Impl1_enQueue(queue &Q, std::string nama);
void Impl1_deQueue(queue &Q);
void Impl1_viewQueue(queue Q);

// Implementasi 2: Head & tail bergerak, geser saat penuh semu di enQueue
bool Impl2_isFull(queue Q);
void Impl2_enQueue(queue &Q, std::string nama);
void Impl2_deQueue(queue &Q);
void Impl2_viewQueue(queue Q);

// Implementasi 3: Circular queue (modulo MAKSIMAL)
bool Impl3_isFull(queue Q);
void Impl3_enQueue(queue &Q, std::string nama);
void Impl3_deQueue(queue &Q);
void Impl3_viewQueue(queue Q);

#endif
    
```

### 2. queue-array.cpp

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

bool isEmpty(queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

void CreateQueue(queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

// ================= IMPLEMENTASI 1 =================
bool Impl1_isFull(queue Q) {
    return (Q.tail == MAKSIMAL - 1);
}

void Impl1_enQueue(queue &Q, string nama) {
    if (Impl1_isFull(Q)) {
        cout << "Queue sudah penuh!" << endl;
    } else {
        if (isEmpty(Q)) {
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "Nama " << nama << " berhasil ditambahkan ke dalam queue!" << endl;
    }
}

void Impl1_deQueue(queue &Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        for (int i = 0; i < Q.tail; i++) {
            Q.nama[i] = Q.nama[i + 1];
        }
        Q.tail--;
        if (Q.tail < 0) {
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

void Impl1_viewQueue(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << (i - Q.head + 1) << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// ================= IMPLEMENTASI 2 =================
bool Impl2_isFull(queue Q) {
    return (Q.head == 0 && Q.tail == MAKSIMAL - 1);
}

void Impl2_enQueue(queue &Q, string nama) {
    if (Impl2_isFull(Q)) {
        cout << "Queue sudah penuh!" << endl;
    } else {
        if (isEmpty(Q)) {
            Q.head = Q.tail = 0;
        } else {
            if (Q.tail == MAKSIMAL - 1) {
                int selisih = Q.head;
                for (int i = Q.head; i <= Q.tail; i++) {
                    Q.nama[i - selisih] = Q.nama[i];
                }
                Q.tail = Q.tail - selisih;
                Q.head = 0;
            }
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "Nama " << nama << " berhasil ditambahkan ke dalam queue!" << endl;
    }
}

void Impl2_deQueue(queue &Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        Q.head++;
        if (Q.head > Q.tail) {
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

void Impl2_viewQueue(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << (i - Q.head + 1) << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// ================= IMPLEMENTASI 3 =================
bool Impl3_isFull(queue Q) {
    return ((Q.tail + 1) % MAKSIMAL == Q.head);
}

void Impl3_enQueue(queue &Q, string nama) {
    if (Impl3_isFull(Q)) {
        cout << "Queue sudah penuh!" << endl;
    } else {
        if (isEmpty(Q)) {
            Q.head = Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAKSIMAL;
        }
        Q.nama[Q.tail] = nama;
        cout << "Nama " << nama << " berhasil ditambahkan ke dalam queue!" << endl;
    }
}

void Impl3_deQueue(queue &Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        if (Q.head == Q.tail) {
            Q.head = -1;
            Q.tail = -1;
        } else {
            Q.head = (Q.head + 1) % MAKSIMAL;
        }
    }
}

void Impl3_viewQueue(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong!" << endl;
    } else {
        int i = Q.head;
        int count = 1;
        while (true) {
            cout << count << ". " << Q.nama[i] << endl;
            if (i == Q.tail) {
                break;
            }
            i = (i + 1) % MAKSIMAL;
            count++;
        }
    }
    cout << endl;
}
  
```

### 3. main.cpp

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

int main() {
    queue Q;

    CreateQueue(Q);
    Impl3_enQueue(Q, "Dimas");
    Impl3_enQueue(Q, "Arvin");
    Impl3_enQueue(Q, "Rizal");
    Impl3_enQueue(Q, "Hafizh");
    Impl3_enQueue(Q, "Fathur");
    Impl3_enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    Impl3_viewQueue(Q);
    cout << endl;

    Impl3_deQueue(Q);
    Impl3_deQueue(Q);
    Impl3_deQueue(Q);
    Impl3_deQueue(Q);
    // Impl3_deQueue(Q);
    // Impl3_deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    Impl3_viewQueue(Q);

    return 0;
}

```

##### Output 1
![Output Guided 2](output1-guided2-modul9.png)

penjelasan singkat guided 1
Program ini mendemonstrasikan struktur data queue berbasis array dengan prinsip FIFO (First In, First Out) melalui operasi penambahan data (enQueue), pengecekan kapasitas penuh (isFull), penampilan isi antrean (viewQueue), dan penghapusan elemen terdepan (deQueue).

## Unguided 

### 1. antrean.h 

```C++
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
```

### 2. antrean.cpp

```C++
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
```

### 3. main.cpp

```C++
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
```
### Output Unguided 1 :

##### Output 1
![Output Unguided 1](output1-unguided1-modul9.png)

penjelasan unguided 1 
Program ini mendemonstrasikan tiga alternatif implementasi struktur data queue berbasis array (head diam, head dan tail bergerak, serta circular queue) beserta pelacakan perubahan indeks head (H), tail (T), dan isi antrean pada setiap operasi penambahan (enqueue) maupun penghapusan (dequeue) data.



## Kesimpulan
Pada praktikum Modul 8 ini, dapat disimpulkan bahwa Queue merupakan struktur data linier yang menerapkan prinsip FIFO (First In First Out), di mana elemen yang pertama kali masuk akan menjadi elemen pertama yang diproses atau dikeluarkan melalui bagian depan (head), sedangkan penambahan elemen dilakukan pada bagian belakang (tail). Kita dapat memahami implementasi Abstract Data Type (ADT) Queue baik menggunakan representasi pointer (linked list) maupun representasi tabel (array) dengan tiga mekanisme pergerakan indeks (head diam dengan pergeseran elemen, head dan tail bergerak dengan penanganan kondisi penuh semu, serta circular queue berputar), beserta pengoperasian fungsi dasarnya secara efektif seperti inisialisasi antrean (CreateQueue / createQueue), pengecekan kosong dan penuh (isEmpty / isFull), penambahan data (insert / enqueue), pengambilan data (delete / dequeue), pencarian maupun penghitungan elemen (findElm / nbList), hingga penampilan dan penghapusan seluruh isi antrean (printInfo / viewQueue / delAll).

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
