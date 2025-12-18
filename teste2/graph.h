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
    int state;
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

  int nrConnectedComponents(){
    int res = 0;
    for (int i = 1; i < nodes.size(); i++){
      if (!nodes[i].visited) res++;
      visitAllAdj(nodes[i]);
    }
    return res;
  }

  void visitAllAdj(Node &node){
    node.visited = true;

    for (Edge i : node.adj){
      if (!nodes[i.dest].visited) visitAllAdj(nodes[i.dest]);
    }
  }


  int nEvenComponents() {
    int res = 0;
    for (int i = 1; i < nodes.size(); i++){
      bool temp = false;
      if(!nodes[i].visited) res++;
      visitAllAdj2(i, temp);
    }
    return res;
  }

  void visitAllAdj2 (int node, bool& temp) {
    nodes[node].visited = true;
    if(!temp && node % 2 == 0) temp = true;
    for (auto e : nodes[node].adj){
      if (!nodes[e.dest].visited) visitAllAdj2(e.dest, temp);
    }
  }

  int numExtroverted(int v, int t) {
    for (int i=1; i<=n; i++) nodes[i].visited = false;
    for (int i=1; i<=n; i++) nodes[i].distance = 0;
    std::queue<int> q;
    q.push(v);
    nodes[v].visited = true;
    nodes[v].distance = 0;
    while (!q.empty()) {
      int u = q.front(); q.pop();      
      if (nodes[u].adj.size() >= t) return nodes[u].distance;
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

  int largestComponent(){
    int res = 0;
    for (int i = 1; i < nodes.size(); i++){
      int size = 0;
      if(!nodes[i].visited) countAndVisit(i, size);
      res = res > size ? res : size;
    }
    return res;
  }

  void countAndVisit(int i, int& size){
    nodes[i].visited = true;
    size++;
    for (auto e : nodes[i].adj){
      if(!nodes[e.dest].visited) countAndVisit(e.dest, size);
    }
  }

  std::list<int> topologicalSorting(){
    std::list<int> res;
    for (size_t i = 1; i < nodes.size(); i++){
      if(!nodes[i].visited) visitAndAppend(i, res);
    }
    return res;
  }

  void visitAndAppend(int i, std::list<int>& res){
    nodes[i].visited = true;
    for (auto e : nodes[i].adj){
      if (!nodes[e.dest].visited) visitAndAppend(e.dest, res);
    }
    res.push_front(i);
  }

  bool hasCycle(){
    bool res = 0;
    for (size_t i = 1; i < nodes.size(); i++){
      if(nodes[i].state == 0) visitAndCycle(i, res);
      if(res) return res;
    }
    return res;
  }

  void visitAndCycle(int i, bool& res){
    nodes[i].state = 1;
    for (auto e : nodes[i].adj){
      if(nodes[e.dest].state == 1){
        res = 1;
        return;
      }
      visitAndCycle(e.dest, res);
    }
    nodes[i].state = 2;
  }

  int distance(int a, int b){
    for (int i = 1; i <= n; i++) {
      nodes[i].visited = false;
      nodes[i].distance = -1;
    }
    std::queue<int> q;
    q.push(a);
    nodes[a].visited = true;
    nodes[a].distance = 0;
    while (!q.empty()) {
      int u = q.front(); q.pop();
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

  int diameter(){
    for (int i = 1; i <= n; ++i) nodes[i].visited = false;
    int comps = 0;
    for (int i = 1; i <= n; ++i) {
      if (!nodes[i].visited) {
        ++comps;
        visitAllAdj(nodes[i]);
      }
    }
    if (comps > 1) return -1;
    int res = 0;
    for (int i = 1; i <= n; ++i) {
      for (int j = i+1; j <= n; ++j) {
        int d = distance(i, j);
        if (d > res) res = d;
      }
    }
    return res;
  }
};

#endif
