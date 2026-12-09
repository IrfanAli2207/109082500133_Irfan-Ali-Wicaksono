# <h1 align="center">Laporan Praktikum Modul 10 TREE (BAGIAN PERTAMA)     </h1>
<p align="center">Irfan Ali Wicaksono - 109082500133</p>

## Dasar Teori
Rekursif secara harfiah berarti suatu proses pengulangan dengan cara kesamaan-diri atau sub program (prosedur atau fungsi) yang memanggil dirinya sendiri selama kondisi pemanggilan masih terpenuhi. Sementara itu, Tree adalah struktur data non-linear yang digambarkan sebagai graf tak berarah yang terhubung dan tidak mengandung sirkuit, di mana elemen-elemennya tersusun secara hierarkis dengan satu simpul utama tanpa pendahulu yang disebut akar (root).
### A.Konsep Rekursif dan Struktur Dasar Tree  <br/>


#### 1. Kriteria dan Karakteristik Sub Program Rekursif
Sub program rekursif wajib memiliki dua hal, yaitu kondisi khusus (base case) sebagai syarat berhentinya pemanggilan diri sendiri, dan pemanggilan rekursif apabila kondisi khusus belum terpenuhi. Rekursif meningkatkan keterbacaan (readability), modularitas, dan penggunaan ulang kode (reusability), serta menyederhanakan solusi yang terpola. Namun, secara algoritmis rekursif membutuhkan alokasi memori dan waktu eksekusi lebih besar untuk menyimpan activation record serta variabel lokal setiap kali pemanggilan terjadi.

#### 2. Terminologi dalam Struktur Data Tree
Root adalah satu-satunya node tanpa pendahulu; parent adalah simpul yang memiliki cabang ke bawah, sedangkan child adalah simpul turunan langsung dari parent. Leaf (daun) adalah simpul yang berderajat nol (tidak memiliki anak), sedangkan internal nodes adalah simpul yang memiliki anak. Sibling adalah simpul-simpul dengan parent yang sama; path adalah lintasan antar simpul; degree (derajat) adalah jumlah anak pada suatu simpul; dan height (tinggi) atau depth (kedalaman) adalah jumlah maksimum node atau level pada cabang pohon tersebut.

#### 3. Jenis-Jenis Tree dan Binary Search Tree (BST)
Ordered tree merupakan pohon yang memperhatikan urutan anak-anaknya, sedangkan Binary Tree adalah pohon di mana setiap node maksimal memiliki 2 anak (left child dan right child), seperti Complete Binary Tree, Extended Binary Tree, AVL Tree, dan Heap Tree. Binary Search Tree (BST) merupakan binary tree yang terurut dengan aturan bahwa seluruh nilai pada left subtree harus lebih kecil dari parent-nya, dan seluruh nilai pada right subtree harus lebih besar dari parent-nya.


### B. Operasi-Operasi Dasar dan Traversal pada Binary Search Tree
- Operasi penyisipan (insert) membandingkan nilai baru dengan node saat ini: jika lebih kecil ditempatkan ke left subtree, dan jika lebih besar ke right subtree. Apabila dilakukan pembaruan (update) nilai yang melanggar aturan urutan BST, diperlukan proses regenerasi agar struktur tetap valid.

- Pencarian (search) dilakukan secara rekursif dengan menelusuri cabang kiri jika nilai yang dicari lebih kecil atau cabang kanan jika lebih besar hingga ditemukan atau bernilai Nil. Nilai terkecil pada BST berada pada node paling kiri (most-left), sedangkan nilai terbesar berada pada node paling kanan (most-right).

- Traversal adalah metode penelusuran seluruh node pada binary tree yang terdiri dari Pre-order (Root, Left, Right), In-order (Left, Root, Right, yang menghasilkan data terurut menaik pada BST), dan Post-order (Left, Right, Root).

## Guided 1

### 1. bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
    
```


### 2. bst.cpp

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}

  
```

### 3. main.cpp

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}



```
### Output guided 1 :

##### Output 1
![Output Guided 1](output1-guided1-modul10.png)

penjelasan singkat guided 1
Program berhasil menjalankan menu interaktif Binary Search Tree untuk menyisipkan node, menampilkan traversal (pre-order, inorder, post-order), serta memeriksa ukuran, tinggi tree (2), nilai ekstrem (mostright dan mostleft), pencarian, penghapusan node, hingga penghapusan seluruh tree.


## Unguided 1

### 1. bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H

#define Nil nullptr

typedef int infotype;
typedef struct Node* address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
    
```

### 2. bstree.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
  
```

### 3. main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    return 0;
}

```

##### Output 1
![Output Unguided 1](output1-unguided1-modul10.png)

penjelasan singkat unguided 1
Program berhasil menyisipkan seluruh angka unik ke dalam struktur Binary Search Tree dan menampilkannya secara terurut dari nilai terkecil hingga terbesar menggunakan penelusuran inorder.


## Unguided 2

### 1. tree_ops.h 

```C++
#ifndef TREE_OPS_H
#define TREE_OPS_H

#define Nil nullptr

typedef int infotype;
typedef struct Node* address;

struct Node {
    infotype info;
    address left;
    address right;
};

// Soal 1
address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Soal 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

// Soal 3
void printPreorder(address root);
void printPostorder(address root);

#endif
```

### 2. tree_ops.cpp

```C++
#include <iostream>
#include <algorithm>
#include "tree_ops.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

// Soal 2: Menghitung jumlah seluruh node
int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

// Soal 2: Menghitung total nilai info seluruh node
int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0) + start;
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

// Soal 2: Menghitung kedalaman maksimal tree
int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return max(kiri, kanan);
}

// Soal 3: Traversal Pre-order (Root -> Left -> Right)
void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

// Soal 3: Traversal Post-order (Left -> Right -> Root)
void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

### 3. main.cpp

```C++
#include <iostream>
#include "tree_ops.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    // Output Soal 2
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotal(root) << endl;

    // Output Soal 3
    cout << "\nPre-order  : ";
    printPreorder(root);
    cout << "\nPost-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Output Unguided 2](output1-unguided2-modul10.png)

penjelasan unguided 1 
Program berhasil menampilkan hasil traversal inorder dari BST, menghitung kedalaman maksimal (5), jumlah node unik (7), serta total nilai info (28), dan menampilkan hasil penelusuran pre-order serta post-order dari pohon yang terbentuk.


## Kesimpulan
Pada praktikum Modul 10 (Tree - Bagian Pertama) ini, dapat disimpulkan bahwa konsep rekursif merupakan teknik pemanggilan sub program terhadap dirinya sendiri dengan syarat memiliki kondisi berhenti (base case) dan pemanggilan rekursif, yang sangat memudahkan penyusunan algoritma terpola pada struktur data non-linear seperti tree meskipun memerlukan memori dan waktu tambahan untuk activation record. Kita dapat memahami serta mengimplementasikan Abstract Data Type (ADT) Binary Search Tree (BST) berbasis linked list dalam bahasa C++ (bst.h, bst.cpp, main.cpp, maupun tree_ops.h, tree_ops.cpp), mulai dari alokasi node (alokasi), penyisipan terurut sesuai aturan nilai lebih kecil ke left subtree dan lebih besar ke right subtree (insertNode), pencarian data (findNode), penghapusan node maupun seluruh tree (deleteNode / hapus tree), penelusuran pohon secara pre-order, inorder, dan post-order, hingga perhitungan jumlah node, total nilai info, kedalaman/tinggi tree, serta nilai ekstrem most-left dan most-right.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
