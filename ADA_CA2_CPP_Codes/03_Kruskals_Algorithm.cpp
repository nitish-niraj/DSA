// Kruskal's Algorithm - Minimum Spanning Tree
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

vector<int> parent, rankSet;

int findSet(int x) {
    if (parent[x] != x)
        parent[x] = findSet(parent[x]);
    return parent[x];
}

void unionSets(int a, int b) {
    a = findSet(a);
    b = findSet(b);

    if (a == b) return;

    if (rankSet[a] < rankSet[b])
        parent[a] = b;
    else if (rankSet[a] > rankSet[b])
        parent[b] = a;
    else {
        parent[b] = a;
        rankSet[a]++;
    }
}

int main() {
    int n, m;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;

    vector<Edge> edges(m);
    cout << "Enter each edge as: source destination weight\n";
    for (int i = 0; i < m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    sort(edges.begin(), edges.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });

    parent.resize(n);
    rankSet.assign(n, 0);
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int totalWeight = 0, usedEdges = 0;
    cout << "\nEdges in Minimum Spanning Tree:\n";

    for (Edge e : edges) {
        if (findSet(e.u) != findSet(e.v)) {
            unionSets(e.u, e.v);
            cout << e.u << " - " << e.v << " : " << e.weight << '\n';
            totalWeight += e.weight;
            usedEdges++;
        }
    }

    if (usedEdges != n - 1)
        cout << "Graph is disconnected; MST does not exist.\n";
    else
        cout << "Total weight: " << totalWeight << '\n';

    return 0;
}
