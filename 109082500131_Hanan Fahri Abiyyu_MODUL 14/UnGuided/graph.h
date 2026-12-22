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