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