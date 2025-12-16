// -------------------------------------------------------------
// Algorithms and Data Structures 2025/2026 - LEIC (FCUP/FEUP)
// http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2526/
// -------------------------------------------------------------
// A simple lightweight graph class
// Last update: 24/11/2024
// -------------------------------------------------------------

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>

class Graph {
  struct Edge {
    int dest;   // Destination node 
    int weight; // An integer weight
  };
	
  struct Node {
    std::list<Edge> adj; // The list of outgoing edges (to adjacent nodes)
    bool visited;        // Has the node been visited in a graph traversal?
    int distance;
  };
	
  int n;                   // Graph size (vertices are numbered from 1 to n)
  bool hasDir;             // false: undirected; true: directed
  std::vector<Node> nodes; // The list of nodes being represented
	
public:  
  // Constructor: nr nodes and direction (default: undirected)
  Graph(int num, bool dir = false) : n(num), hasDir(dir), nodes(num+1) {}
  
  // Add edge from source to destination with a certain weight
  void addEdge(int src, int dest, int weight = 1) {
    if (src<1 || src>n || dest<1 || dest>n) return;
    nodes[src].adj.push_back({dest, weight});
    if (!hasDir) nodes[dest].adj.push_back({src, weight});
  }
  
  // --------------------------------------------------------------
  
  // Read a graph in the format:
  // nr_nodes directed/undirected weighted/unweighted
  // nr_edges
  // src_1 dest_1 <weight_1>
  // src_2 dest_2 <weight_2>
  // ...
  // src_n dest_n <weight_n>
  static Graph *readGraph() {
    int n;
    std::string sdirection, sweight;
    std::cin >> n >> sdirection >> sweight;  
    bool directed = (sdirection == "directed")?true:false;
    bool weighted = (sweight == "weighted")?true:false;
  
    Graph *g = new Graph(n, directed);
    int e;
    std::cin >> e;
    for (int i=0; i<e; i++) {
      int u, v, w = 1;
      std::cin >> u >> v;
      if (weighted) std::cin >> w;
      g->addEdge(u, v, w);
    }
    return g;
  }

  // --------------------------------------------------------------
  // Depth-First Search (DFS): example implementation
  // --------------------------------------------------------------
  void dfs(int v) {
    std::cout << v << " "; // show node order
    nodes[v].visited = true;
    for (auto e : nodes[v].adj) {
      int w = e.dest;
      if (!nodes[w].visited)
        dfs(w);
    }
  }
  
  // --------------------------------------------------------------
  // Breadth-First Search (BFS): example implementation
  // --------------------------------------------------------------
  void bfs(int v) {
    for (int i=1; i<=n; i++) nodes[i].visited = false;
    std::queue<int> q; // queue of unvisited nodes
    q.push(v);
    nodes[v].visited = true;
    while (!q.empty()) { // while there are still unvisited nodes
      int u = q.front(); q.pop();      
      std::cout << u << " ";  // show node order
      for (auto e : nodes[u].adj) {
        int w = e.dest;
        if (!nodes[w].visited) {
          q.push(w);
          nodes[w].visited = true;
        }
      }
    }
  }
  
  
  // --------------------------------------------------------------

  // ---------------------------------------------------------
  // TODO: put the functions you need to implement below this
  // ---------------------------------------------------------

  void tarjanDFS(int v, int &time, std::vector<int> &disc, std::vector<int> &low, std::vector<bool> &inStack, std::vector<int> &st, int &sccCount) {
    disc[v] = low[v] = ++time;
    st.push_back(v);
    inStack[v] = true;

    for (auto e : nodes[v].adj) {
      int w = e.dest;
      if (disc[w] == 0) {
        tarjanDFS(w, time, disc, low, inStack, st, sccCount);
        if (low[w] < low[v]) low[v] = low[w];
      } else if (inStack[w]) {
        if (disc[w] < low[v]) low[v] = disc[w];
      }
    }

    if (low[v] == disc[v]) {
      while (!st.empty()) {
        int u = st.back(); st.pop_back();
        inStack[u] = false;
        if (u == v) break;
      }
      sccCount++;
    }
  }

  int countSCCs() {
    std::vector<int> disc(n+1, 0), low(n+1, 0);
    std::vector<bool> inStack(n+1, false);
    std::vector<int> st; st.reserve(n);
    int time = 0, sccCount = 0;
    for (int v = 1; v <= n; ++v)
      if (disc[v] == 0) tarjanDFS(v, time, disc, low, inStack, st, sccCount);
    return sccCount;
  }

  int min_distance(int a, int b){
    nodes[a].distance = 0;
    for (int i=1; i<=n; i++) nodes[i].visited = false;
    std::queue<int> q;
    q.push(a);
    nodes[a].visited = true;
    while (!q.empty()) {
      int u = q.front(); 
      q.pop();
      if (u == b) return nodes[u].distance;
      for (auto e : nodes[u].adj) {
        int w = e.dest;
        if (!nodes[w].visited) {
          nodes[w].distance = nodes[u].distance + 1;
          q.push(w);
          nodes[w].visited = true; 
        }
      }
    }
    return -1;
  }

  int max_distance(int a){
    nodes[a].distance = 0;
    for (int i=1; i<=n; i++) nodes[i].visited = false;
    std::queue<int> q;
    q.push(a);
    nodes[a].visited = true;
    while (!q.empty()) {
      int u = q.front(); 
      q.pop();
      for (auto e : nodes[u].adj) {
        int w = e.dest;
        if (!nodes[w].visited) {
          nodes[w].distance = nodes[u].distance + 1;
          q.push(w);
          nodes[w].visited = true; 
        }
      }
    }
    return -1;
  }

  int distance(int a, int b){
    return min_distance(a, b);
  }

  int diameter(){
    int max = 0;
    for (int i = 1; i <= n; i++){
      max_distance(i);
      for (int j = 1; j <= n; j++){
        max = std::max(max, nodes[j].distance);
      }
      
      for (int k = 1; k <= n; k++){
        if(!nodes[k].visited) return -1;
      }
    }
    return max;  
  }

  
};

#endif
