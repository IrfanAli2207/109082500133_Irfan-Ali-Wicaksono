#include "soalgraph.h"
#include <queue>

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = NULL;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) {
        return;
    }

    adrNode P = AlokasiNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

static void AddDirectedEdge(adrNode from, adrNode to) {
    if (from == NULL || to == NULL || from == to) {
        return;
    }

    adrEdge E = from->firstEdge;
    while (E != NULL) {
        if (E->Node == to) {
            return;
        }
        E = E->Next;
    }

    adrEdge newEdge = AlokasiEdge(to);
    newEdge->Next = from->firstEdge;
    from->firstEdge = newEdge;
}

void ConnectNode(Graph &G, infoGraph N1, infoGraph N2) {
    adrNode node1 = FindNode(G, N1);
    adrNode node2 = FindNode(G, N2);

    if (node1 != NULL && node2 != NULL) {
        AddDirectedEdge(node1, node2);
        AddDirectedEdge(node2, node1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

void PrintDFS(Graph &G, adrNode N) {
    if (N == NULL) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            PrintDFS(G, E->Node);
        }
        E = E->Next;
    }
}

void PrintBFS(Graph &G, adrNode N) {
    if (N == NULL) {
        return;
    }

    queue<adrNode> q;
    N->visited = 1;
    q.push(N);

    while (!q.empty()) {
        adrNode curr = q.front();
        q.pop();
        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                q.push(E->Node);
            }
            E = E->Next;
        }
    }
}