# <h1 align="center">Laporan Praktikum Modul 7 STACK    </h1>
<p align="center">Irfan Ali Wicaksono - 109082500133</p>

## Dasar Teori
Stack (tumpukan) adalah salah satu bentuk struktur data linier yang menerapkan prinsip operasi LIFO (Last In First Out), di mana elemen yang terakhir masuk akan menjadi elemen yang pertama kali keluar atau diakses. Berdasarkan prinsip tumpukan benda pada umumnya, pengambilan maupun penambahan elemen hanya dapat dilakukan pada satu posisi saja, yaitu pada bagian ujung atas tumpukan yang disebut TOP.

### A. Komponen & Representasi Stack  <br/>


#### 1. Komponen-Komponen dalam Stack
Komponen dalam stack pada dasarnya sama dengan komponen pada singly linked list, namun akses pada stack hanya bisa dilakukan pada awal stack saja yang disebut dengan TOP.


#### 2. Representasi Pointer dan Tabel (Array)
- Representasi Pointer: Menggunakan alokasi memori dinamis berupa node yang saling terkait dengan penunjuk utama Top.

- Representasi Tabel: Menggunakan struktur data statis berupa array berindeks dengan batas maksimum tertentu (Imax) serta variabel integer Top untuk mengontrol posisi elemen teratas tanpa memerlukan manajemen memori dinamis.


### B. Operasi-Operasi Dasar dalam Stack

- Push: Operasi penyisipan atau penambahan elemen baru ke dalam tumpukan data, di mana elemen baru tersebut akan selalu berada di posisi puncak (TOP).

- Pop: Operasi pengambilan atau penghapusan data dari posisi indeks TOP yang berada di dalam stack.   



## Guided 

### 1. stack.h

```C++
#ifndef STACK_H_INCLUDED 
#define STACK_H_INCLUDED 

#include <iostream>

using namespace std; 

struct infotype { 
    char nim[20]; 
    char nama[20]; 
}; 

struct Stack { 
    infotype info[10]; 
    int Top; 
}; 

// Deklarasi Fungsi dan Prosedur
int isEmpty(Stack S); 
void createStack(Stack &S); 
void push(Stack &S, infotype X); 
/* I.S. Stack mungkin kosong 
   F.S. menambahkan elemen pada stack dengan nilai X, TOP=TOP+1 */ 

/******** penghapusan elemen pada stack ********/ 
void pop(Stack &S, infotype &X); 
/* I.S. stack tidak kosong 
   F.S. nilai info pada indeks TOP disimpan pada X, kemudian TOP=TOP-1 */ 

/******** proses semua elemen stack *********/ 
void viewStack(Stack S); 
/* I.S. stack mungkin kosong 
   F.S. jika stack tidak kosong menampilkan semua info yang ada pada stack */ 

#endif // STACK_H_INCLUDED
```


### 2. stack.cpp

```C++
#include "stack.h"

// 1. Fungsi isEmpty (mengecek apakah stack kosong)
int isEmpty(Stack S) {
    if (S.Top == 0) {
        return 0; 
    } else {
        return 1; 
    }
}

// 2. Prosedur createStack (inisialisasi stack awal)
void createStack(Stack &S) {
    S.Top = 0;
}

// 3. Prosedur push (menambahkan data ke stack)
void push(Stack &S, infotype X) {
    if (S.Top < 10) {
        S.Top = S.Top + 1;
        S.info[S.Top - 1] = X;
    } else {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
    }
}

// 4. Prosedur pop (mengambil/menghapus data dari stack)
void pop(Stack &S, infotype &X) {
    if (isEmpty(S) != 0) {
        X = S.info[S.Top - 1];
        S.Top = S.Top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
}

// 5. Prosedur viewStack (menampilkan seluruh isi stack dari TOP)
void viewStack(Stack S) {
    if (isEmpty(S) == 0) {
        cout << "Stack kosong" << endl;
    } else {
        cout << "Isi stack (dari TOP):" << endl;
        for (int i = S.Top; i >= 1; i--) {
            cout << i << ". " << S.info[i - 1].nim << " - " << S.info[i - 1].nama << endl;
        }
    }
}
  
```

### 3. main.cpp

```C++
#include <iostream>
#include "stack.h"

using namespace std;

int main() {
    Stack S;
    infotype x1, x2, x3;

    createStack(S);
    cout << "Stack baru dibuat, Top = " << S.Top << endl;

    if (isEmpty(S)) {
        cout << "Stack kosong" << endl;
    } else {
        cout << "Stack tidak kosong" << endl;
    }

    cout << "\n--- Push 3 data ---" << endl;
    
    // Data 1
    cin >> x1.nim >> x1.nama; // Atau diisi langsung misal: strcpy(x1.nim, "123"); dll.
    push(S, x1);

    // Data 2
    cin >> x2.nim >> x2.nama;
    push(S, x2);

    // Data 3
    cin >> x3.nim >> x3.nama;
    push(S, x3);

    // INI YANG KURANG: Panggil viewStack untuk melihat hasilnya di layar!
    viewStack(S);

    return 0;
}


```
### Output guided 1 :

##### Output 1
![Output Guided 1](output1-guided1-modul7.png)

penjelasan singkat guided 1
Program ini menampilkan hasil eksekusi tumpukan data mahasiswa yang berisi NIM dan nama yang dimasukkan melalui operasi push, lengkap dengan informasi kondisi awal stack yang baru dibuat serta rincian seluruh data yang tersimpan di dalam tumpukan dari posisi puncak (TOP) hingga elemen terbawah.

## Unguided 

### 1. tumpukan.h 

```C++
#ifndef TUMPUKAN_H
#define TUMPUKAN_H

#include <iostream>

using namespace std;

typedef int infotype;

struct Tumpukan {
    infotype info[20];
    int top;
};

void createStack(Tumpukan &S);
bool isEmpty(Tumpukan S);
bool isFull(Tumpukan S);
void push(Tumpukan &S, infotype x);
infotype pop(Tumpukan &S);
void printInfo(Tumpukan S);
void balikStack(Tumpukan &S);
void pushAscending(Tumpukan &S, infotype x);
void getInputStream(Tumpukan &S);

#endif
```

### 2. tumpukan.cpp

```C++
#include "tumpukan.h"

void createStack(Tumpukan &S) {
    S.top = -1;
}

bool isEmpty(Tumpukan S) {
    return S.top == -1;
}

bool isFull(Tumpukan S) {
    return S.top == 19;
}

void push(Tumpukan &S, infotype x) {
    if (!isFull(S)) {
        S.top++;
        S.info[S.top] = x;
    }
}

infotype pop(Tumpukan &S) {
    infotype x = -1;
    if (!isEmpty(S)) {
        x = S.info[S.top];
        S.top--;
    }
    return x;
}

void printInfo(Tumpukan S) {
    if (isEmpty(S)) {
        cout << "[TOP] (kosong)" << endl;
    } else {
        cout << "[TOP] ";
        for (int i = S.top; i >= 0; i--) {
            cout << S.info[i] << " ";
        }
        cout << endl;
    }
}

void balikStack(Tumpukan &S) {
    Tumpukan temp1, temp2;
    createStack(temp1);
    createStack(temp2);

    while (!isEmpty(S)) {
        push(temp1, pop(S));
    }
    while (!isEmpty(temp1)) {
        push(temp2, pop(temp1));
    }
    while (!isEmpty(temp2)) {
        push(S, pop(temp2));
    }
}

void pushAscending(Tumpukan &S, infotype x) {
    Tumpukan temp;
    createStack(temp);

    while (!isEmpty(S) && S.info[S.top] < x) {
        push(temp, pop(S));
    }
    push(S, x);
    while (!isEmpty(temp)) {
        push(S, pop(temp));
    }
}

void getInputStream(Tumpukan &S) {
    char c;
    cout << "Masukkan deretan angka (tekan Enter untuk selesai): ";
    while (cin.get(c) && c != '\n') {
        if (c >= '0' && c <= '9') {
            infotype x = c - '0';
            push(S, x);
        }
    }
}
```

### 3. main.cpp

```C++
#include "tumpukan.h"

int main() {
    cout << "Hello world!" << endl;
    
    Tumpukan S;
    createStack(S);
    
    pushAscending(S, 3);
    pushAscending(S, 4);
    pushAscending(S, 8);
    pushAscending(S, 2);
    pushAscending(S, 3);
    pushAscending(S, 9);
    
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Output Unguided 1](output1-unguided1-modul7.png)

penjelasan unguided 1 
Program ini menampilkan hasil eksekusi struktur data tumpukan dengan metode push ascending yang kemudian dibalik urutannya menggunakan prosedur balikStack.



## Kesimpulan
Pada praktikum Modul 7 ini, dapat disimpulkan bahwa Stack merupakan struktur data linier yang menerapkan prinsip LIFO (Last In First Out), di mana elemen yang terakhir masuk akan menjadi elemen pertama yang diakses melalui satu ujung posisi utama yaitu TOP. Kita dapat memahami implementasi Abstract Data Type (ADT) Stack baik menggunakan representasi pointer (linked list) maupun representasi tabel (array), beserta pengoperasian fungsi dasarnya secara efektif seperti inisialisasi tumpukan (createStack), pengecekan kosong (isEmpty), penambahan elemen (push), pengambilan data (pop), hingga pengurutan maupun pembalikan tumpukan (balikStack dan pushAscending).

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
