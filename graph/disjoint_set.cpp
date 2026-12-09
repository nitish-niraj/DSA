/*
    Disjoint Set Union (DSU), also called Union-Find

    A disjoint set stores separate groups of elements. It supports two main
    operations:
    1. find(x): returns the representative of the group containing x.
    2. unite(a, b): joins the groups containing a and b.

    Example:
    Initially, {0}, {1}, and {2} are three groups. After unite(0, 1), the
    groups become {0, 1} and {2}. Calling find(0) and find(1) gives the same
    representative, so we know they are connected.

    Path compression and union by rank keep the trees short.
    Time complexity: almost O(1) per operation, more exactly O(alpha(V))
    amortized, where alpha is the inverse Ackermann function.
    Space complexity: O(V).
*/

#include <iostream>
using namespace std;

int p[5] = {0,1,2,3,4}, r[5] = {};

int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
}

void unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return;

    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
}

int main() {
    unite(0,1);
    unite(1,2);
    unite(3,4);

    cout << "0 and 2: " << (find(0)==find(2) ? "Connected" : "Not Connected") << endl;
    cout << "0 and 4: " << (find(0)==find(4) ? "Connected" : "Not Connected") << endl;
}