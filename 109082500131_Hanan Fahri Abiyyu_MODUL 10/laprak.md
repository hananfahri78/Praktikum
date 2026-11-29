# <h1 align="center">Laporan Praktikum Modul 10 - TREE </h1>

<p align="center">Hanan Fahri Abiyyu - 109082500131</p>

## Dasar Teori

### A. Tree (Pohon) <br/>

Tree digambarkan sebagai suatu graph tak berarah terhubung dan tidak terhubung dan tidak mengandung sirkuit [1].

Jenis-jenis Tree:

#### 1. Ordered Tree
Pohon yang urutan anak-anaknya penting.

#### 2. Binary Tree
Terdapat beberapa Binary Tree, antara lain:

##### A. Complete Binary Tree
Suatu binary tree dapat dikatakan lengkap (complete), jika pada setiap level yang mempunyai jumlah maksimum dari kemungkinan node yang dapat dipunyai, dengan pengecualian node terakhir [1].

##### B. Extended Binary Tree
Suatu binary tree yang terdiri atas tree T yang masing-masing node-nya terdiri dari tepat 0 atau 2 children [1].

##### C. Binary Search Tree
BST merupakan struktur data non-linier dengan himpunan node berhingga yang bisa berupa himpunan kosong atau terdiri dari satu root beserta 2 subtree, kanan dan kiri [2].

##### D. AVL Tree
Binary search tree yang mempunyai ketentuan bahwa maximum perbedaan height antara subtree kiri dan subtree kanan adalah 1 [1].

##### E. Heap Tree
Heap terdiri dari dua jumlah, yaitu Minimum dan Maksimum Heap.
<br>
1. Minimum Heap: jika parent-nya selalu lebih kecil daripada kedua children-nya.
<br>
2. Maksimum Heap: jika parent-nya selalu lebih besar daripada kedua children-nya.

## Guided

### 1. Guided 

#### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST {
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

#### bst.cpp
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

#### main.cpp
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

Membuat program Binary Search Tree untuk menyimpan bilangan bulat. Setiap node menyimpan satu angka dan dua pointer, yaitu left dan right. Angka yang lebih kecil masuk ke subtree kiri, dan angka yang lebih besar masuk ke subtree kanan. Program dibagi menjadi bst.h untuk struktur dan deklarasi fungsi, bst.cpp untuk isi fungsi, dan main.cpp untuk menu.

Fungsi yang dibuat mencakup insertNode, searchByData, deleteNode, tiga traversal (preOrder, inOrder, postOrder), mostLeft, mostRight, size, height, dan deleteTree. Sebagian besar fungsi berjalan secara rekursif, dan searchByData menggunakan perulangan while untuk menampilkan parent, sibling, dan anak dari node yang dicari. Fungsi deleteNode menangani node daun, node dengan satu anak, dan node dengan dua anak yang digantikan oleh node paling kiri di subtree kanan. Menu di main.cpp memanggil semua fungsi tersebut dan mengecek lebih dulu apakah tree kosong.


## Unguided

### 1. Latihan 

#### bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL
#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInOrder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreOrder(address root);
void printPostOrder(address root);

#endif
```

#### bst.cpp
```C++
#include "bst.h"

address alokasi(infotype x) {
    address B = new Node;
    B->info = x;
    B->left = Nil;
    B->right = Nil;
    return B;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    }else if (x < root->info) {
        insertNode(root->left, x);
    }else if (x > root->info) {
        insertNode(root->right, x);
    }
    
}

address findNode(infotype x, address root) {

    if (root == Nil) {
        return Nil;
    }else if (x == root->info) {
        return root;
    }else if (x > root->info) {
        return findNode(x, root->right);
    }else{
        return findNode(x, root->left);
    }
}

void printInOrder(address root) {
    if (root == Nil) {
        return;
    }else{
        printInOrder(root->left);
        cout << root->info << " - ";
        printInOrder(root->right);
    }
}


int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return 0;
    }
    return root->info + hitungTotalInfo(root->left, start) + hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    if (kiri > kanan) {
        return kiri;
    }else{
        return kanan;
    }
}


void printPreOrder(address root){
    if (root == Nil) {
        return;
    }else{
        cout << root->info << " - ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(address root){
    if (root == Nil) {
        return;
    }else{
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << root->info << " - ";
    }
}
```

#### main.cpp
```C++
#include "bst.h"

int main() {

    address root = Nil;
    
    // No 1
    cout << "Hello World!" << endl;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInOrder(root);
    
    // No 2
    cout << "\n";
    cout << "Kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "Jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl; 

    // No 3
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);
    cout << "Preorder: ";
    printPreOrder(root); cout << endl;
    cout << "Post Order: ";
    printPostOrder(root);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1 Balik Stack

![Screenshot Output Unguided 1_1](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2010/Output%20Un/Output1.png)

##### Output 2 Ascending

![Screenshot Output Unguided 1_2](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2010/Output%20Un/Output2.png)

##### Output 3 Get Input 

![Screenshot Output Unguided 1_3](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2010/Output%20Un/Output3.png)

Penjelasan unguided 1 :
Pada latihan ini, program dibuat dengan memanfaatkan Binary Search Tree untuk menyimpan bilangan bulat, dan terdiri dari tiga soal yang dijalankan pada main. Soal pertama membuat ADT Binary Search Tree dengan fungsi alokasi, insertNode, findNode, dan printInOrder. Soal kedua menghitung jumlah node, total semua angka, dan kedalaman tree. Soal ketiga menampilkan tree dengan urutan preorder dan postorder. Setiap node berisi satu angka dan dua pointer, yaitu left dan right. Angka yang lebih kecil diletakkan di kiri, angka yang lebih besar di kanan, dan angka yang sama dengan node yang sudah ada diabaikan. Kode dibagi menjadi tiga file: bst.h untuk deklarasi, bst.cpp untuk isi fungsi, dan main.cpp untuk menjalankan ketiga soal.

## Kesimpulan
## Kesimpulan
Dari praktikum Modul 10 tentang Tree, saya belajar bahwa data tidak harus disimpan berurutan seperti pada list, stack, atau queue. Pada tree, data tersusun bercabang dari satu root, dan Binary Search Tree memanfaatkan aturan kiri lebih kecil, kanan lebih besar agar setiap pencarian dan penyisipan hanya mengikuti satu jalur. Saya juga menyadari bahwa rekursif cocok untuk struktur ini, karena setiap subtree bentuknya sama dengan tree utama. Fungsi insert, find, hitung jumlah node, total angka, dan kedalaman cukup ditulis dengan kondisi berhenti saat node Nil, lalu memanggil dirinya sendiri ke anak kiri dan kanan. Untuk traversal, inorder menampilkan data terurut naik, sedangkan preorder dan postorder berbeda hanya pada letak perintah cetak.

## Referensi

<br>
[1] Fakultas Informatika, Telkom University, “Modul 10: Tree,” dalam Modul Praktikum Struktur Data, Bandung, Indonesia: Telkom University, 2026, hlm. 77–89.
<br>
[2] C. S. Khese and A. Priyadarshi, "Binary Search Tree and Its Applications: A Survey," International Journal on Recent and Innovation Trends in Computing and Communication, vol. 3, no. 11, pp. 6200-6203, Nov. 2015.