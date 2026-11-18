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