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