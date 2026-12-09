#include <bits/stdc++.h>
using namespace std;

void dfs(int node, int parent, vector<int> adj[]) {
    cout << node << " ";

    for (auto child : adj[node]) {
        if (child != parent) {
            dfs(child, node, adj);
        }
    }
}

void bfs(int root, int n, vector<int> tree[]) {
    vector<bool> vis(n + 1, false);
    queue<int> q;

    q.push(root);
    vis[root] = true;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (auto child : tree[node]) {
            if (!vis[child]) {
                q.push(child);
                vis[child] = true;
            }
        }
    }
}
 
int main() {

    int N;
    cin >> N;

    vector<int> adj[N + 1];

    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Print adjacency list
    for (int i = 1; i <= N; i++) {
        cout << i << ": ";
        for (auto x : adj[i])
            cout << x << " ";
        cout << "\n";
    }

    cout << "\nDFS: ";
    dfs(1, -1, adj);

    cout << "\nBFS: ";
    bfs(1, N, adj);

    return 0;
}