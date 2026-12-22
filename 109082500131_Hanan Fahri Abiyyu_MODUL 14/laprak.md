# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>

<p align="center">Hanan Fahri Abiyyu - 109082500131</p>

## Dasar Teori

### A. Konsep Dasar Multi Linked List <br/>

Multi List atau Multi Linked list merupakan sekumpulan list yang berbeda, yang memiliki suatu keterhubungan satu sama lain. Tiap elemen dalam multi linked list dapat membentuk list sendiri. Pada MLL ini, dibagi menjadi dua bagian, yaitu parent list (induk) dan child list (anak) [1].

Struktur MLL node parent, umumnya memiliki data field, pointer ke node parent berikutnya, serta pointer yang mengarah ke sublist (child), sedangkan node child (subnode) menyimpan data turunan dan pointer ke elemen child berikutnya. Titik awal penelusuran ditandai oleh head yang bernilai NULL ketika kosong, dan node baru yang belum memiliki anak akan mengarahkan pointer sublistnya ke NULL [2]. 

### B. Operasi Pada Multi Linked List 
Operasi yang digunakan pada MLL, mirip dengan operasi yang digunkan pada Singly Linked list, dan Doubly Linked list.

#### 1. Insert
A. Insert Child: Penambahan suatu node berisi nilai dan pointer yang mengarah ke node lainnya pada sublist (list anak). Dalam penambahan elemen anak, harus diketahui terlebih dahulu elemen induknya.
<br>
B. Insert Parent: Penambahan suatu node berisi nilai dan pointer yang mengarah ke node lainnya pada List utama (list induk).

#### 2. Delete
A. Delete Child: Penghapusan node pada sublist (list anak). Sama dengan insert child, harus diketahui terlebih dahulu induknya, agar pengoperasian dapat dijalankan.
<br>
B. Delete Parent: Penghapusan node pada list utama (induk). Pada kondisi ini, jika suatu node induk dihapus, maka node child yang terhubung juga akan ikut terhapus semuanya.  

## Guided

### 1. Guided 

#### graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph startInfo);
void PrintDFS(Graph G, infoGraph startInfo);

#endif
```

#### graph.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    ElmEdge *edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return reinterpret_cast<adrEdge>(edgeBaru);
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;    
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(nodeBantu->firstEdge);
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ConnectNode(Graph &G, infoGraph data1, infoGraph data2)
{
    adrNode node1 = FindNode(G, data1);
    adrNode node2 = FindNode(G, data2);
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBaru = AlokasiEdge(node2);
        if (node1->firstEdge == NULL)
        {
            node1->firstEdge = reinterpret_cast<adrEdge>(edgeBaru);
        }
        else
        {
            ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(node1->firstEdge);
            while (edgeBantu->Next != NULL)
            {
                edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
            }
            edgeBantu->Next = reinterpret_cast<adrEdge>(edgeBaru);
        }
    }
}

void ResetVisited(Graph &G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        nodeBantu->visited = 0;
        nodeBantu = nodeBantu->Next;
    }
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(node1->firstEdge);
        ElmEdge *prevEdge = NULL;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node == node2)
            {
                if (prevEdge == NULL)
                {
                    node1->firstEdge = edgeBantu->Next;
                }
                else
                {
                    prevEdge->Next = edgeBantu->Next;
                }
                delete edgeBantu;
                break;
            }
            prevEdge = edgeBantu;
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
    }
}

void DeleteNode(Graph &G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    adrNode prevNode = NULL;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            if (prevNode == NULL)
            {
            G.First = nodeBantu->Next;
            }
            else
            {
            prevNode->Next = nodeBantu->Next;
            }
            adrNode nodeToDisconnect = G.First;
            while (nodeToDisconnect != NULL)
            {
            DisconnectNode(nodeToDisconnect, nodeBantu);
            nodeToDisconnect = nodeToDisconnect->Next;
            }
            delete nodeBantu;
            break;
        }
        prevNode = nodeBantu;
        nodeBantu = nodeBantu->Next;
    }
}

void PrintBFS(Graph G, infoGraph startData)
{
    adrNode startNode = FindNode(G, startData);
    if (startNode == NULL)
    {
        cout << "Node " << startData << " tidak ditemukan dalam graf." << endl;
        return;
    }

    ResetVisited(G);

    cout << "BFS Traversal mulai dari node " << startData << ": ";
    queue<adrNode> q;
    q.push(startNode);
    startNode->visited = 1;

    while (!q.empty())
    {
        adrNode currentNode = q.front();
        q.pop();
        cout << currentNode->info << " ";

        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(currentNode->firstEdge);
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                q.push(edgeBantu->Node);
            }
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph Startinfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, Startinfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;
    Stak.push(StartNode);
    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(nodeBantu->firstEdge);
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
            }
        }
    }
    cout << endl;
}

```

#### main.cpp
```C++
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus: " << endl;
    }
    else
    {
        cout << "Node E tidak berhasil dihapus: " << endl;
    }
    cout << endl;

    cout << "=== REEPRESENTASI ADJAENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

Kode ini membuat graf berarah (directed graph) dengan adjacency list untuk menyimpan data bertipe char. Pointer First pada struct Graph menunjuk ke awal daftar node. Setiap ElmNode berisi info, penanda visited, pointer Next ke node berikutnya, dan firstEdge ke daftar edge miliknya. Pada ElmEdge, ada pointer Node ke node tujuan dan Next ke edge berikutnya. Programnya terdiri atas tiga file: graph.h untuk struktur dan deklarasi fungsi, graph.cpp untuk isi fungsi, dan main_3.cpp untuk pengujian.

Di graph.cpp, fungsi CreateGraph, AlokasiNode, AlokasiEdge, InsertNode, FindNode, dan ConnectNode dipakai untuk membentuk node dan arah koneksinya, sedangkan PrintInfoGraph menampilkan daftar koneksi tiap node. Saat sebuah node dihapus, DeleteNode melepasnya dari daftar utama, lalu memanggil DisconnectNode untuk memutus semua edge dari node lain yang menuju ke sana sebelum memorinya dibebaskan. Untuk penelusuran, PrintBFS memakai queue dan PrintDFS memakai stack. Keduanya lebih dulu memanggil ResetVisited supaya nilai visited semua node kembali 0. Pengujian di main_3.cpp dimulai dengan menambahkan enam node (A sampai F) dan delapan edge. Program kemudian menampilkan adjacency list serta hasil BFS dan DFS dari node A. Berikutnya, node E dihapus dan dicek dengan FindNode untuk memastikan penghapusannya. Terakhir, struktur graf dan hasil kedua traversal ditampilkan lagi.

## Unguided

### 1. Latihan 

#### circularlist.h

```C++
#ifndef CLL_H
#define CLL_H
#include "string"
#include <iostream>

#define Nil NULL
using namespace std;

struct mahasiswa
{
    string Nama;
    string Nim;
    char Jenis_kelamin;
    float IPK;
};

typedef mahasiswa infotype;


typedef struct ElmList *address;
struct ElmList 
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);


#endif
```

#### circularlist.cpp
```C++
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;

}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    }else{
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec != Nil) {
        P->next = Prec->next;
        Prec->next = P;
    }else{
        cout << "Node sebelumnya tidak valid\n";
    }
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        cout << "List kosong!\n";
    }else{
        P = L.First;
        if (P->next == P) {
            L.First = Nil;
        }else{
            address nodeBantu = L.First;
            while (nodeBantu->next != L.First) {
                nodeBantu = nodeBantu->next;
            }
            L.First = P->next;
            nodeBantu->next = L.First;
        }
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil) {
        P = Nil;
    }else{
        P = Prec->next;
        if (P == Prec) {
            L.First = Nil;
        }else{
            if (P == L.First) {
                L.First = P->next;
            }
            Prec->next = P->next;
        }
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    }else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    }else{
        address nodeBantu = L.First;
        while (nodeBantu->next->next != L.First) {
            nodeBantu = nodeBantu->next;
        }
        P = nodeBantu->next;
        nodeBantu->next = L.First;
        P->next = Nil;
    }
    
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address nodeBantu = L.First;
    do {
        if (nodeBantu->info.Nim == x.Nim) {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->next;
    } while(nodeBantu != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong!\n";
    }else{
        address P = L.First;
        do{
            cout << "Nama   : " << P->info.Nama << endl;
            cout << "NIM    : " << P->info.Nim << endl;
            cout << "L/P    : " << P->info.Jenis_kelamin << endl;
            cout << "IPK    : " << P->info.IPK << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

#### main.cpp
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    /**
    * PR : mengalokasikan sebuah elemen list dengan info dengan info sesuai input
    * FS : address P menunjuk elemen dengan info sesuai input
    */
    infotype x;
    address P;
    x.Nama = nama;
    x.Nim = nim;
    x.Jenis_kelamin = jenis_kelamin;
    x.IPK = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);
    
    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);
    
    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.Nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.Nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);
    
    x.Nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1 

![Screenshot Output Unguided 1_1](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2013/Output%20Un/CircularList.png)

Penjelasan unguided 1 :
Program ini membuat circular linked list untuk menyimpan data mahasiswa, yaitu Nama, Nim, Jenis_kelamin, dan IPK. Node terakhir menunjuk kembali ke elemen First. Program dibagi ke dalam circularlist.h untuk deklarasi struct mahasiswa, ElmList, dan List beserta prototipe fungsi, circularlist.cpp untuk implementasi operasi, serta main.cpp untuk pengujian fungsi lewat bantuan createData.

Operasi yang tersedia meliputi pembuatan list kosong (createList), alokasi dan dealokasi memori, penyisipan (insertFirst, insertAfter, insertLast), penghapusan (deleteFirst, deleteAfter, deleteLast), pencarian berdasarkan Nim (findElm), serta pencetakan seluruh data (printInfo). Pada main.cpp, program menambahkan beberapa data mahasiswa di awal, di akhir, dan setelah simpul tertentu yang dicari melalui findElm, lalu mencetak hasilnya dengan printInfo.

## Kesimpulan
Pada praktikum Modul 13 ini, Multi Linked List digunakan untuk menghubungkan list induk dan list anak melalui pointer, agar data yang saling terkait dapat diatur dalam satu struktur. Mengelola data anak perlu mengetahui induknya berada di mana, dan saat node induk dihapus, semua anaknya yang terhubung dengan node induk tersebut juga ikut dihapus dan didealokasikan agar tidak menyisakan memori yang terpakai.

## Referensi

<br>
[1] Fakultas Informatika, Telkom University, “Modul 13: Multi Linked List,” dalam Modul Praktikum Struktur Data, Bandung, Indonesia: Telkom University, 2026, hlm. 92–101.
<br>
[2] Đ. Stojisavljević, E. Brtka, V. Brtka, and I. Berković, "Multi linked lists: An object-oriented approach," in Proc. 5th Int. Conf. Inf. Soc. Technol. (ICIST), Kopaonik, Serbia, 2015, pp. 391–396.