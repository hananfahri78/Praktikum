# <h1 align="center">Laporan Praktikum Modul 10 - TREE </h1>

<p align="center">Hanan Fahri Abiyyu - 109082500131</p>

## Dasar Teori

### A. Tree (Pohon) <br/>

Queue atau antrean adalah salah satu jenis struktur data linear yang menerapkan prinsip FIFO (First In First Out), yaitu elemen yang pertama masuk akan menjadi elemen yang pertama keluar. Konsep tersebut dapat ditemukan dalam kehidupan nyata, seperti antrean pada loket layanan publik, antrean kasir, dan antrean data dalam transmisi jaringan komputer [2].

#### Operasi-Operasi dalam Queue
Dalam queue terdapat dua operasi utama, yaitu Enqueue (penyisipan) dan Dequeue (pengambilan/penghapusan) [1]. Enqueue adalah operasi untuk menambahkan elemen ke bagian belakang antrean, sementara Dequeue adalah operasi untuk menghapus elemen dari bagian depan [2].

#### Struktur Queue 
Struktur queue terdiri dari dua pointer utama, yaitu front dan rear. Pointer front menunjukkan elemen pertama dalam antrean, sedangkan rear menunjukkan elemen terakhir yang ditambahkan. Elemen-elemen yang berada di antara front dan rear merupakan elemen aktif dalam antrian. Saat operasi dequeue dilakukan, elemen di posisi front akan dihapus dan pointer front bergerak maju. Sebaliknya, saat enqueue dilakukan, pointer rear akan berpindah ke posisi berikutnya [2]. 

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

Program di atas merupakan implementasi struktur data Queue menggunakan konsep Linked list yang berprinsip FIFO (First In First Out). Dalam implementasinya, program dibagi menjadi 3 file, meliputi queue.h (head), queue.cpp (logic), main.cpp (Execution). Struktur antreannya menggunakan node berisi data nama dan pointer penghubung yang diatur melalui penunjuk bagian depan serta belakang (head and tail), lengkap dengan pengecekan kondisi kosong maupun full.

Operasi utamanya mencakup inisialisasi antrean kosong, penambahan data di belakang, penghapusan data dari head, penampilan seluruh elemen, serta pembersihan antrean. Seluruh fitur tersebut dijalankan di main.cpp melalui skenario pengisian data nama, pemeriksaan isi antrean, penghapusan beberapa elemen, dan pengosongan antrean di akhir program.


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
Program latihan ini mengimplementasikan struktur data Queue berbasis array dengan kapasitas maksimalnya 5. Terdapat pengecekan antrean kosong menggunakan isEmptyQueue, antrean penuh menggunakan isFullQueue, melalui createQueue, serta pencetakan posisi indeks dan isi antrean menggunakan printInfo yang disusun secara modular pada file queue.h, queue.cpp, dan main.cpp.

Pada pengerjaan latihan soal ini, dibagi berdasarkan 3 alternatif seperti yang tertera pada modul, yaitu alternatif 1, alternatif 2, dan alternatif 3. 

Alternatif 1 (head tetap di 0 saat terisi), isFullQueue memeriksa Q.tail == MAX - 1, enqueue memajukan Q.tail, sedangkan dequeue mengambil elemen terdepan lalu menggeser elemen berikutnya ke kiri dan menurunkan Q.tail (atau mereset ke -1 jika elemen terakhir dihapus). Selanjutnya Alternatif 2 (head dan tail bergerak), dequeue hanya memajukan Q.head tanpa pergeseran elemen, sementara enqueue menangani kondisi penuh absolut (Q.head == 0 && Q.tail == MAX - 1) serta kondisi "penuh semu" dengan menggeser sisa elemen ke indeks awal agar ruang kosong di depan dapat dimanfaatkan kembali. Terakhir Alternatif 3 (circular queue), indeks head dan tail bergerak melingkar menggunakan operasi modulo % MAX, dengan pengecekan penuh ((Q.tail + 1) % MAX == Q.head) serta penelusuran cetak yang mengikuti alur melingkar hingga Q.tail. 

Semua mekanisme tersebut diuji pada file main.cpp melalui rangkaian operasi enqueue, dequeue, dan printInfo untuk mengamati perubahan posisi head dan tail beserta isi antrean pada tiap langkah.

## Kesimpulan
Melalui praktikum Modul 8 mengenai Queue (antrean), saya memahami bagaimana cara kerja penyimpanan data dengan prinsip FIFO (First In, First Out). Pada materi ini, pengimplementasiannya dapat dilakukan menggunakan array dengan pengelolaan indeks head dan tail (mulai dari pergeseran elemen, pergerakan indeks dengan penanganan kondisi penuh semu, hingga circular queue) maupun menggunakan linked list dengan penanda head dan tail untuk operasi enqueue dan dequeue.

## Referensi

<br>
[1] Fakultas Informatika, Telkom University, “Modul 8: Queue,” dalam Modul Praktikum Struktur Data, Bandung, Indonesia: Telkom University, 2026, hlm. 59–65.
<br>
[2] A. Trijayanti, I. Aulia, N. Khairunisa, F. A. H. Purba, and I. Gunawan, "Implementasi Struktur Data Antrian Queue dalam Sistem Penjadwalan Proses pada Sistem Operasi," Jurnal Publikasi Teknik Informatika, vol. 4, no. 2, pp. 48–53, May 2025.