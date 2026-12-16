#include "multilist.h"

bool ListEmpty(listinduk L) {
    return (L.first == Nil && L.last == Nil);
}

bool ListEmptyAnak(listanak L) {
    return (L.first == Nil && L.last == Nil);
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address elm = new elemen_list_induk;
    if (elm != Nil) {
        elm->info = P;
        CreateListAnak(elm->lanak);
        elm->next = Nil;
        elm->prev = Nil;
    }
    return elm;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak elm = new elemen_list_anak;
    if (elm != Nil) {
        elm->info = P;
        elm->next = Nil;
        elm->prev = Nil;
    }
    return elm;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address curr = L.first;
    while (curr != Nil) {
        if (curr->info == X) {
            return curr;
        }
        curr = curr->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        if (curr->info == X) {
            return curr;
        }
        curr = curr->next;
    }
    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address curr = L.first;
    while (curr != Nil) {
        if (curr == P) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        if (curr == P) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first || ListEmpty(L)) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeanak X, address_anak P) {
    if (P == Nil || P == Lanak.first || ListEmptyAnak(Lanak)) {
        return Nil;
    }
    address_anak curr = Lanak.first;
    while (curr != Nil && curr->next != P) {
        curr = curr->next;
    }
    if (curr != Nil && curr->next == P && curr->info == X) {
        return curr;
    }
    return (curr != Nil && curr->next == P) ? curr : Nil;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    while (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        delFirstAnak(P->lanak, tempAnak);
        dealokasiAnak(tempAnak);
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    while (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        delFirstAnak(P->lanak, tempAnak);
        dealokasiAnak(tempAnak);
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (ListEmpty(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    while (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        delFirstAnak(P->lanak, tempAnak);
        dealokasiAnak(tempAnak);
    }
    if (P == L.last) {
        L.last = Prec;
        Prec->next = Nil;
        P->prev = Nil;
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) {
        delFirst(L, P);
    } else if (P == L.last) {
        delLast(L, P);
    } else {
        address Prec = findBefore(L, P);
        delAfter(L, P, Prec);
    }
    if (P != Nil) {
        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (ListEmptyAnak(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    if (P == L.last) {
        L.last = Prec;
        Prec->next = Nil;
        P->prev = Nil;
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) {
        delFirstAnak(L, P);
    } else if (P == L.last) {
        delLastAnak(L, P);
    } else {
        address_anak Prec = P->prev;
        delAfterAnak(L, P, Prec);
    }
    if (P != Nil) {
        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong." << endl;
        return;
    }
    address curr = L.first;
    int idx = 1;
    while (curr != Nil) {
        cout << "Induk " << idx << " (Info: " << curr->info << ")" << endl;
        printInfoAnak(curr->lanak);
        curr = curr->next;
        idx++;
    }
}

int nbList(listinduk L) {
    int count = 0;
    address curr = L.first;
    while (curr != Nil) {
        count++;
        curr = curr->next;
    }
    return count;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "   -> Tidak ada elemen anak." << endl;
        return;
    }
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        cout << "   -> Anak Info: " << curr->info << endl;
        curr = curr->next;
    }
}

int nbListAnak(listanak Lanak) {
    int count = 0;
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        count++;
        curr = curr->next;
    }
    return count;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        if (P != Nil) {
            dealokasi(P);
        }
    }
}