// Dijkstra's shortest path algorithm (undirected, weighted graph)
#include<bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> graph(n);

    cout << "Enter " << m << " edges as (u v weight):\n";
    for(int i =0; i<m; i++){
        int u,v,w;
        cin >> u >>v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int source;
    cout <<"Enter the source vertix:";
    cin >> source;

    vector<int> dist(n, INT_MAX);
    dist[source] = 0;

    // min-heap of (distance, vertex)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;   // stale entry

        for (size_t i = 0; i < graph[u].size(); i++) {
            int v = graph[u][i].first;
            int w = graph[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "\nShortest distance from source " << source << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "  vertex " << i << " : ";
        if (dist[i] == INT_MAX) cout << "unreachable";
        else cout << dist[i];
        cout << "\n";
    }

    return 0;
}
