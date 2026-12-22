# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>

<p align="center">Hanan Fahri Abiyyu - 109082500131</p>

## Dasar Teori

### A. Konsep Dasar Graph <br/> 

#### 1. Pengertian Graph 
Graph adalah struktur data berupa himpunan tidak kosong yang terdiri dari titik simpul (node atau vertex) dan garis penghubung (edge). Dalam contoh sederhana, dua tempat seperti kost dan Common Lab dapat dianggap sebagai node, sedangkan jalan yang menghubungkan keduanya merupakan 
edge.

#### 1. Jenis Graph 
Graph terbagi menjadi dua jenis, diantaranya:
<br/>
1. Graph Berarah: Setiap edge memiliki arah tertentu menuju node tujuan. Jika node A terhubung ke node B, belum tentu node B juga terhubung kembali ke node A.
<br>
2. Graph Tidak Berarah: Setiap edge menghubungkan dua node tanpa arah. Apabila node A terhubung ke node B, otomatis hubungan tersebut berlaku dua arah (dari A ke B dan dari B ke A).

### B. Representasi Graph
Representasi Graph dapat diwujudkan melalui dua cara, yaitu:
<br>
1. Array 2 Dimensi: Menyimpan keterhubungan dalam bentuk matriks yang biasanya berisi angka 1 jika dua node bertetangga dan 0 jika tidak bertetangga.
<br>
2. Multi Linked List: Menggunakan struktur list berkait secara dinamis, di mana node induk menyimpan data node beserta pointer ke node induk berikutnya dan ke list anak (firstEdge), sementara node anak (edge) menyimpan alamat node tujuan serta informasi tambahan seperti bobot. Metode ini dipilih pada praktikum karena sifat list yang dinamis sehingga lebih fleksibel dalam menangani perubahan jumlah data.

### C. Metode Penelusuran Graph
Terdapat dua metode penelusuran utama:
<br>
1. Breadth First Search (BFS): Menelusuri graph secara melebar per level (depth 0, 1, 2, dan seterusnya) dimulai dari kiri ke kanan pada tiap tingkatnya dengan bantuan struktur data queue (antrean).
<br>
2. Depth First Search (DFS): Menelusuri graph secara mendalam mulai dari simpul awal lalu terus masuk ke cabang/subtree-nya dengan bantuan struktur data stack (tumpukan).

### D. Topological Sort
Suatu metode yang digunakan untuk mengubah elemen dengan urutan parsial menjadi urutan linear.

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

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#define Nil NULL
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
    adrNode first;
}; 

void CreateGraph (Graph &G);
void InsertNode (Graph &G, infoGraph X);
void ConnectNode (adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);

// 2. Prosedur untuk menampilkan hasil DFS

void PrintDFS(Graph G, adrNode N);

// 3. Prosedur untuk menampilkan hasil BFS

void PrintBFS(Graph G, adrNode N);

#endif
```

#### graph.cpp
```C++
#include "graph.h"
#include <queue>
void CreateGraph (Graph &G) {
    G.first = NULL;
    
}

void InsertNode (Graph &G, infoGraph X) {
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = X;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    adrNode P = G.first;
    if (G.first == NULL) {
        G.first = nodeBaru;
    }else{
        while (P->Next != NULL) {
            P = P->Next;
        }
        P->Next = nodeBaru;
    }
}

void ConnectNode (adrNode &N1, adrNode &N2) {
    if (N1 != NULL && N2 != NULL) {
        adrEdge Edge1 = new ElmEdge;
        Edge1->Node = N2;
        Edge1->Next = N1->firstEdge;
        N1->firstEdge = Edge1;

        adrEdge Edge2 = new ElmEdge;
        Edge2->Node = N1;
        Edge2->Next = N2->firstEdge;
        N2->firstEdge = Edge2;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// 2. Prosedur untuk menampilkan hasil DFS

void PrintDFS(Graph G, adrNode N) {
    if (N != NULL && N->visited == 0) {
        N->visited = 1;
        cout << N->info << " ";
        adrEdge Edge = N->firstEdge;
        while (Edge != NULL) {
            PrintDFS(G, Edge->Node);
            Edge = Edge->Next;
        }
    }
}

// 3. Prosedur untuk menampilkan hasil BFS

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    queue<adrNode> Q;
    Q.push(N);
    while (!Q.empty()) {
        adrNode x = Q.front();
        Q.pop();
        if (x->visited == 0) {
            x->visited = 1;
            cout << x->info << " ";
            adrEdge Edge = x->firstEdge;
            while (Edge != NULL) {
                if (Edge->Node->visited == 0) {
                    Q.push(Edge->Node);
                }
                Edge = Edge->Next;
            }
        }
    }
}
```

#### main.cpp
```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode nodeA = G.first;
    adrNode nodeB = nodeA->Next;
    adrNode nodeC = nodeB->Next;
    adrNode nodeD = nodeC->Next;
    adrNode nodeE = nodeD->Next;
    adrNode nodeF = nodeE->Next;
    adrNode nodeG = nodeF->Next;
    adrNode nodeH = nodeG->Next;
    
    ConnectNode(nodeA, nodeB);
    ConnectNode(nodeA, nodeC);
    ConnectNode(nodeB, nodeD);
    ConnectNode(nodeB, nodeE);
    ConnectNode(nodeC, nodeF);
    ConnectNode(nodeC, nodeG);
    ConnectNode(nodeD, nodeH);
    ConnectNode(nodeE, nodeH);
    ConnectNode(nodeF, nodeH);
    ConnectNode(nodeG, nodeH);

    cout << "== HASIL SAMBUNGAN ANTAR NODE ==\n";
    PrintInfoGraph(G);

// 2. Prosedur untuk menampilkan hasil DFS

    ConnectNode(nodeG, nodeH);
    ConnectNode(nodeF, nodeH);
    ConnectNode(nodeE, nodeH);
    ConnectNode(nodeD, nodeH);
    ConnectNode(nodeC, nodeG);
    ConnectNode(nodeC, nodeF);
    ConnectNode(nodeB, nodeE);
    ConnectNode(nodeB, nodeD);
    ConnectNode(nodeA, nodeC);
    ConnectNode(nodeA, nodeB);

    cout << "\nDFS: ";
    PrintDFS(G, nodeA);

// 3. Prosedur untuk menampilkan hasil BFS

    for (adrNode P = G.first; P != NULL; P = P->Next) {
        P->visited = 0;
    }

    cout << "\nBFS: ";
    PrintBFS(G, nodeA);
    cout << endl;

    return 0;
}
```
### Output Unguided 1 :

##### Output 1 

![Screenshot Output Unguided 1_1](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2014/Output%20Un/Output(1).png)

##### Output 2 

[Screenshot Output Unguided 1_2](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2014/Output%20Un/Output(2).png)

##### Output 3 

[Screenshot Output Unguided 1_3](https://github.com/hananfahri78/Praktikum/blob/main/109082500131_Hanan%20Fahri%20Abiyyu_MODUL%2014/Output%20Un/Output(3).png)

Penjelasan unguided 1 :
Program pada latihan ini membuat graf tidak berarah (undirected graph) berisi data karakter, dengan node dan sambungannya disusun memakai pointer. Tipe data dan prototipe fungsi ada di graph.h, isinya di graph.cpp, dan pengujiannya di main.cpp. Graph hanya menyimpan pointer first ke node pertama. Tiap ElmNode berisi karakter info, penanda visited, pointer Next ke node berikutnya, dan firstEdge ke daftar sambungannya. Daftar itu tersusun dari ElmEdge, yang menyimpan alamat node tetangga di Node dan edge berikutnya di Next.

CreateGraph lebih dulu mengosongkan first, lalu InsertNode menambahkan node baru di akhir daftar. ConnectNode membuat dua edge secara insert first supaya sambungannya berlaku dua arah. Di main.cpp, kami memasukkan delapan node (A sampai H), menghubungkannya dengan sepuluh pasang edge, lalu menampilkan tetangga tiap node lewat PrintInfoGraph. Setelah itu, PrintDFS menelusuri graf secara rekursif mulai dari nodeA, masuk ke cabang yang belum dikunjungi. Sebelum menjalankan PrintBFS dari node yang sama, kami mengembalikan semua nilai visited ke 0 dengan perulangan for. PrintBFS memakai queue, sehingga kunjungannya menyebar tingkat demi tingkat.

## Kesimpulan
Melalui praktikum di Modul 14 ini, saya belajar tentang membuat graf tidak berarah dengan multi linked list dan pointer. Karena sambungannya berlaku dua arah, setiap kali menghubungkan dua node kami perlu membuat dua edge, satu di daftar milik masing-masing node. Dari modul serta pada saat praktik juga sempat mencoba dua cara penelusuran. DFS menelusuri satu jalur hingga tidak ada lagi node yang dapat dikunjungi, kemudian kembali ke node sebelumnya, sedangkan BFS mengunjungi node terdekat terlebih dahulu.

## Referensi

<br>
[1] Fakultas Informatika, Telkom University, “Modul 14: Graph,” dalam Modul Praktikum Struktur Data, Bandung, Indonesia: Telkom University, 2026, hlm. 102–111.
