// Prim's Algorithm - Minimum Spanning Tree
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    vector<vector<int>> graph(n, vector<int>(n));
    cout << "Enter adjacency matrix (0 means no edge):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    vector<int> key(n, INT_MAX), parent(n, -1);
    vector<bool> inMST(n, false);
    key[0] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!inMST[v] && (u == -1 || key[v] < key[u]))
                u = v;

        inMST[u] = true;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int totalWeight = 0;
    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (int i = 1; i < n; i++) {
        if (parent[i] == -1) {
            cout << "Graph is disconnected; MST does not exist.\n";
            return 0;
        }
        cout << parent[i] << " - " << i << " : " << graph[i][parent[i]] << '\n';
        totalWeight += graph[i][parent[i]];
    }
    cout << "Total weight: " << totalWeight << '\n';
    return 0;
}
