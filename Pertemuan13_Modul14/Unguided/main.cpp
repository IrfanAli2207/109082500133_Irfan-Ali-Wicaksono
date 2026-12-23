#include "soalgraph.h"
#include <iostream>
using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'C');
    ConnectNode(G, 'B', 'D');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'C', 'G');
    ConnectNode(G, 'D', 'H');
    ConnectNode(G, 'E', 'H');
    ConnectNode(G, 'F', 'H');
    ConnectNode(G, 'G', 'H');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    adrNode start = FindNode(G, 'A');

    cout << "\n=== DFS TRAVERSAL (mulai A) ===" << endl;
    ResetVisited(G);
    PrintDFS(G, start);
    cout << endl;

    cout << "\n=== BFS TRAVERSAL (mulai A) ===" << endl;
    ResetVisited(G);
    PrintBFS(G, start);
    cout << endl;

    return 0;
}