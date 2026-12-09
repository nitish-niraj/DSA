ADA CA2 - Simple C++ Programs

Files:
1. 01_Prims_Algorithm.cpp
2. 02_Disjoint_Set_Union_Find.cpp
3. 03_Kruskals_Algorithm.cpp
4. 04_Dijkstras_Algorithm.cpp

Notes:
- Vertices are numbered from 0 to n-1.
- Prim's Algorithm uses an adjacency matrix; enter 0 where there is no edge.
- Kruskal's and Dijkstra's use edge lists.
- The Disjoint Set program uses operation 1 a b for Union and 2 a b to check connectivity.
- Dijkstra's Algorithm expects non-negative edge weights.
- Compile each file separately, for example:
  g++ 01_Prims_Algorithm.cpp -o prim
