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