// Disjoint Set Union (Union-Find)
#include <iostream>
#include <vector>
using namespace std;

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
    int n, q;
    cout << "Enter number of elements: ";
    cin >> n;

    parent.resize(n);
    rankSet.assign(n, 0);
    for (int i = 0; i < n; i++)
        parent[i] = i;

    cout << "Enter number of operations: ";
    cin >> q;
    cout << "Use 1 a b for Union, 2 a b to check if connected.\n";

    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;

        if (type == 1) {
            unionSets(a, b);
            cout << "Union completed.\n";
        } else if (type == 2) {
            if (findSet(a) == findSet(b))
                cout << "Connected\n";
            else
                cout << "Not connected\n";
        }
    }
    return 0;
}
