/*
    Prim's Algorithm

    Prim's algorithm finds a Minimum Spanning Tree (MST) of a connected,
    undirected, weighted graph. An MST connects every vertex with the minimum
    possible total edge weight and does not contain a cycle.

    How it works:
    1. Start from vertex 0.
    2. Choose the smallest edge that connects the current tree to a new vertex.
    3. Add that vertex and repeat until every vertex is included.

    Example:
    If an edge (0, 1, 2) is cheaper than (0, 2, 5), Prim's algorithm selects
    the edge with weight 2 first, as long as it adds a new vertex.

    Time complexity: O(V^2) because this beginner version searches all
    vertices to find the next minimum key.
    Space complexity: O(V^2) for the adjacency matrix and O(V) extra arrays.
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Graph {
private:
    int vertices;
    vector<vector<int>> weight;

public:
    Graph(int v) : vertices(v), weight(v, vector<int>(v, 0)) {}

    void addEdge(int u, int v, int w) {
        weight[u][v] = w;
        weight[v][u] = w;
    }

    void findMST() {
        vector<int> key(vertices, INT_MAX);
        vector<int> parent(vertices, -1);
        vector<bool> included(vertices, false);

        key[0] = 0;

        for (int count = 0; count < vertices; count++) {
            int current = -1;
            int smallest = INT_MAX;

            // Find the not-yet-included vertex with the smallest key.
            for (int i = 0; i < vertices; i++) {
                if (!included[i] && key[i] < smallest) {
                    smallest = key[i];
                    current = i;
                }
            }

            if (current == -1) {
                cout << "The graph is disconnected.\n";
                return;
            }

            included[current] = true;

            // Update the best connecting edge for each neighbour.
            for (int neighbour = 0; neighbour < vertices; neighbour++) {
                if (weight[current][neighbour] != 0 &&
                    !included[neighbour] &&
                    weight[current][neighbour] < key[neighbour]) {
                    key[neighbour] = weight[current][neighbour];
                    parent[neighbour] = current;
                }
            }
        }

        int totalWeight = 0;
        cout << "Edges in Prim's MST:\n";
        for (int i = 1; i < vertices; i++) {
            cout << parent[i] << " - " << i
                 << "  weight: " << weight[i][parent[i]] << '\n';
            totalWeight += weight[i][parent[i]];
        }
        cout << "Total weight: " << totalWeight << '\n';
    }
};

int main() {
    int vertices, edges;
    cout << "Enter number of vertices and edges: ";
    cin >> vertices >> edges;

    Graph graph(vertices);
    cout << "Enter each edge as: source destination weight\n";
    for (int i = 0; i < edges; i++) {
        int source, destination, weight;
        cin >> source >> destination >> weight;
        graph.addEdge(source, destination, weight);
    }

    graph.findMST();
    return 0;
}