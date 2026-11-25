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