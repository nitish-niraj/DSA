#include<bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    cout << "enter number of vertices and ";

    cin>> n >> m;

    vector<vector<pair<int, int>>> graph(n);

    for(int i =0; i<m; i++){
        int u,v,w;;
        cin >> u >>v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int source;
    cout <<"Enter the source vertix:";
    cin >> source;

    vector<int> dist

}