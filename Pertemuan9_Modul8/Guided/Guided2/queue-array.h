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