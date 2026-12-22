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