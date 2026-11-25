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