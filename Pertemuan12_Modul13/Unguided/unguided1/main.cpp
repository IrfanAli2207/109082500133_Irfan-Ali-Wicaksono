#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);

    insertFirst(L, P1);
    insertLast(L, P2);
    insertAfter(L, P3, P1);

    insertFirstAnak(P1->lanak, alokasiAnak(101));
    insertLastAnak(P1->lanak, alokasiAnak(102));
    insertFirstAnak(P2->lanak, alokasiAnak(201));
    insertLastAnak(P3->lanak, alokasiAnak(301));

    cout << "=== Tampilan Awal Multilist ===" << endl;
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << ", Jumlah anak induk 10: " << nbListAnak(P1->lanak) << endl;

    cout << "\n=== Hapus Anak 101 & Induk 20 ===" << endl;
    delPAnak(P1->lanak, 101);
    delP(L, 20);
    printInfo(L);

    cout << "\n=== Hapus Semua ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}