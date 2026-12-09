/*
    Dijkstra's Shortest Path Algorithm

    Dijkstra's algorithm finds the shortest distance from one starting vertex
    to every other vertex in a weighted graph. It repeatedly selects the
    unvisited vertex with the smallest known distance and relaxes its edges.

    Relaxation means checking whether travelling through the current vertex
    gives a shorter route to a neighbour.

    Example:
    If the current distance to vertex 2 is 10, but we can reach it through
    vertex 1 using a route of 4 + 3 = 7, the distance is changed to 7.

    Important: Dijkstra's algorithm does not work correctly with negative edge
    weights.

    Time complexity: O(V^2) in this simple adjacency-matrix version.
    Space complexity: O(V^2) for the matrix and O(V) for distance arrays.
*/
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, e, s;
    cin >> n >> e;

    vector<vector<int>> a(n, vector<int>(n));
    while (e--) {
        int u, v, w;
        cin >> u >> v >> w;
        a[u][v] = w;
    }

    cin >> s;

    vector<int> d(n, INT_MAX);
    vector<bool> used(n);
    d[s] = 0;

    for (int k = 0; k < n; k++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!used[i] && (u == -1 || d[i] < d[u]))
                u = i;

        if (u == -1 || d[u] == INT_MAX) break;

        used[u] = true;

        for (int v = 0; v < n; v++)
            if (a[u][v] && d[v] > d[u] + a[u][v])
                d[v] = d[u] + a[u][v];
    }

    for (int i = 0; i < n; i++)
        cout << i << " : " << d[i] << endl;
}