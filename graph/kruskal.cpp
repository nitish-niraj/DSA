/*
    Kruskal's Algorithm

    Kruskal's algorithm finds a Minimum Spanning Tree (MST) by considering
    edges from the smallest weight to the largest weight. It adds an edge only
    when that edge does not create a cycle.

    Example:
    For edges with weights 1, 3, and 5, the edge with weight 1 is checked
    first. If it connects two different groups of vertices, it is accepted.

    The Disjoint Set Union (DSU) class below is used to check whether two
    vertices already belong to the same group.

    Time complexity: O(E log E), mainly because the edges are sorted.
    Space complexity: O(V + E) for the DSU arrays and edge list.
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

int p[5] = {0,1,2,3,4}, r[5] = {};

int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
}

bool unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;

    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
    return true;
}

int main() {
    Edge e[] = {
        {0,1,2}, {0,3,6}, {1,2,3},
        {1,3,8}, {1,4,5}, {2,4,7}, {3,4,9}
    };

    int total = 0;

    sort(e, e + 7, [](Edge a, Edge b) {
        return a.w < b.w;
    });

    cout << "Kruskal MST:\n";

    for (auto x : e)
        if (unite(x.u, x.v)) {
            cout << x.u << " - " << x.v << " : " << x.w << '\n';
            total += x.w;
        }

    cout << "Total weight: " << total << endl;
}