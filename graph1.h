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
#include <algorithm>

class Graph {
  struct Edge {
    int dest;   // Destination node 
    int weight; // An integer weight
  };
	
  struct Node {
    std::list<Edge> adj; // The list of outgoing edges (to adjacent nodes)
    bool visited;        // Has the node been visited in a graph traversal?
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

  int sum(std::list<Edge> lista){
    int res = 0;
    for (Edge i : lista) res += i.weight;
    return res;
  }
  int outDegree(int v){
    return nodes[v].adj.size();
  }

  int weightedOutDegree(int v){
    return sum(nodes[v].adj);
  }



  void visitAllAdj(Node &node){
    node.visited = true;

    for (Edge i : node.adj){
      if (!nodes[i.dest].visited) visitAllAdj(nodes[i.dest]);
    }
  }

  int nrConnectedComponents(){
    int res = 0;

    for (int i = 1; i < (int) nodes.size(); i++){
      if(!nodes[i].visited) res++;
      visitAllAdj(nodes[i]);
    }
    return res;
  }

  void visitAllAdj(Node &node, int &size){
    node.visited = true;
    size++;

    for (Edge i : node.adj){
      if (!nodes[i.dest].visited) visitAllAdj(nodes[i.dest],size);
    }
  }

  
  int largestComponent(){
    std::vector<int> sizes = {};
    int size = 0;
    for (int i = 1; i < (int) nodes.size(); i++){
      if(!nodes[i].visited) {
        visitAllAdj(nodes[i], size);
        sizes.push_back(size);
        size = 0;
      }
    }
    std::sort(sizes.begin(), sizes.end());
    return sizes[sizes.size()-1];
  }


  void dfs_top(int v, std::list<int> &order) {
    nodes[v].visited = true;
    for (auto e : nodes[v].adj) {
      int w = e.dest;
      if (!nodes[w].visited)
        dfs_top(w, order);
    }
    order.push_back(v);
  }
  
  std::list<int> topologicalSorting(){
    std::list<int> res = {};

    for (int i = 1; i < (int) nodes.size(); i++) nodes[i].visited = false;

    for (int i = 1; i < (int) nodes.size(); i++){
      if(!nodes[i].visited) dfs_top(i, res);
    }
    std::reverse(res.begin(), res.end());
    return res;
  }

  bool hasCycle(){
    bool res = false;
    for (Node n : nodes){
      n.state = 0;
    }
    for (int i = 1; i <= n; i++){
      if (nodes[i].state == 0){
        dfs_cycle(nodes[i], res);
      }
    }
    return res;
  }

  void dfs_cycle(Node& n, bool &res){
    n.state = 1;
    for (Edge e : n.adj){
      if (nodes[e.dest].state == 1){
        res = true;
      } else if(nodes[e.dest].state == 0) dfs_cycle(nodes[e.dest], res);
    }
    n.state = 2;
  }

};

#endif
int numExtroverted(int v, int t) {
  //   for (int i=1; i<=n; i++) nodes[i].visited = false;
  //   for (int i=1; i<=n; i++) nodes[i].distance = 0;
  //   std::queue<int> q;
  //   q.push(v);
  //   nodes[v].visited = true;
  //   nodes[v].distance = 0;
  //   while (!q.empty()) {
  //     int u = q.front(); q.pop();      
  //     if (nodes[u].adj.size() >= t) return nodes[u].distance;
  //     for (auto e : nodes[u].adj) {
  //       int w = e.dest;
  //       if (!nodes[w].visited) {
  //         nodes[w].distance = nodes[u].distance + 1;
  //         q.push(w);
  //         nodes[w].visited = true;
  //       }
  //     }
  //   }
  //   return -1;
  // }