// Convert a graph to an adjacency matrix.
#include <iostream>
#include <vector>

using namespace std;

int main() {
	int vertices, edges;
	cin >> vertices >> edges;

	vector<vector<int>> matrix(vertices, vector<int>(vertices, 0));

	for (int i = 0; i < edges; ++i) {
		int u, v;
		cin >> u >> v;

		if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
			matrix[u][v] = 1;
			matrix[v][u] = 1; // remove for directed graph
		}
	}

	for (int i = 0; i < vertices; ++i) {
		for (int j = 0; j < vertices; ++j) {
			cout << matrix[i][j] << ' ';
		}
		cout << '\n';
	}

	return 0;
}
