// Dijkstra's Algorithm - Shortest Paths
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 5;  // Number of vertices

    // Hardcoded undirected weighted graph
    vector<vector<pair<int, int>>> graph(n);

    graph[0].push_back({1, 10});
    graph[1].push_back({0, 10});

    graph[0].push_back({2, 3});
    graph[2].push_back({0, 3});

    graph[1].push_back({2, 1});
    graph[2].push_back({1, 1});

    graph[1].push_back({3, 2});
    graph[3].push_back({1, 2});

    graph[2].push_back({3, 8});
    graph[3].push_back({2, 8});

    graph[2].push_back({4, 2});
    graph[4].push_back({2, 2});

    graph[3].push_back({4, 7});
    graph[4].push_back({3, 7});

    int source = 0;  // Starting vertex

    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);

    dist[source] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        visited[u] = true;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (!visited[v] &&
                dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
            }
        }
    }

    cout << "Shortest distances from vertex " << source << ":\n";

    for (int i = 0; i < n; i++) {
        cout << source << " to " << i << " = ";

        if (dist[i] == INT_MAX)
            cout << "Unreachable\n";
        else
            cout << dist[i] << '\n';
    }

    return 0;
}