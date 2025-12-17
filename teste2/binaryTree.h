// -------------------------------------------------------------
// Algoritmos e Estruturas de Dados 2025/2026 - LEIC (FCUP/FEUP)
// http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2526/
// -------------------------------------------------------------
// Binary Tree
// Last update: 08/11/2025
// -------------------------------------------------------------

#ifndef BTREE_H
#define BTREE_H

#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include <queue>
#include <stack>
#include <stdexcept>

template <class T> class BTree {
private:
  struct Node {
    T value;            // The value stored on the node
    Node *left, *right; // Pointers to left and right child
  };

  // The tree 
  Node *root;           // Pointer to the root node
  
public:

  // Constructor: initially the tree is empty
  BTree() {
    root = nullptr;
  }

  // Destructor: delete all nodes (garbage collection) [see slide 33]
  ~BTree() {
    destroy(root);
  }

  // Recursively delete left and right subtrees and then current node
  void destroy(Node *n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
  }


  // ---------------------------------------------------------
  // Count the number of nodes (see slides 11 and 12)
  // ---------------------------------------------------------
  
  int numberNodes() {
    return numberNodes(root);
  }   
  
  int numberNodes(Node *n) {
    if (n == nullptr) return 0;
    return 1 + numberNodes(n->left) + numberNodes(n->right);
  }

  // ---------------------------------------------------------
  // Height of the tree (see slides 13 and 14)
  // ---------------------------------------------------------

  int height() {
    return height(root);
  }
  
  int height(Node *n) {
    if (n == nullptr) return -1;
    return 1 + std::max(height(n->left), height(n->right));
  }

  // ---------------------------------------------------------
  // Does the tree contain value 'val'? (see slides 15 and 16)
  // ---------------------------------------------------------
  
  bool contains(const T & val) {
    return contains(root, val);
  }

  bool contains(Node *n, const T & val) {
    if (n == nullptr) return false;
    if (n->value == val) return true;
    return contains(n->left, val) || contains(n->right, val);
  }  

  // ---------------------------------------------------------
  // Print tree in PreOrder (see slides 18 and 19)
  // ---------------------------------------------------------

  void printPreOrder() {
    std::cout << "PreOrder:";
    printPreOrder(root);
    std::cout << std::endl;
  }

  void printPreOrder(Node *n) {
    if (n == nullptr) return;
    std::cout << " " << n->value;
    printPreOrder(n->left);
    printPreOrder(n->right);
  }

  // ---------------------------------------------------------
  // Print tree in InOrder (see slides 20 and 21)
  // ---------------------------------------------------------
  
  void printInOrder() {
    std::cout << "InOrder:";
    printInOrder(root);
    std::cout << std::endl;
  }

  void printInOrder(Node *n) {
    if (n == nullptr) return;
    printInOrder(n->left);
    std::cout << " " << n->value;
    printInOrder(n->right);
  }

  // ---------------------------------------------------------
  // Print tree in PostOrder (see slides 20 and 22)
  // ---------------------------------------------------------
  
  void printPostOrder() {
    std::cout << "PostOrder:";
    printPostOrder(root);
    std::cout << std::endl;
  }

  void printPostOrder(Node *n) {
    if (n == nullptr) return;
    printPostOrder(n->left);
    printPostOrder(n->right);
    std::cout << " " << n->value;
  } 

  // ---------------------------------------------------------
  // Print tree in Breadt-First order using a queue
  // (see slides 23, 24 and 25)
  // ---------------------------------------------------------

  void printBFS() {
    std::cout << "BFS:";

    std::queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
      Node *cur = q.front();
      q.pop();
      if (cur != nullptr) {
        std::cout << " " << cur->value;
        q.push(cur->left);
        q.push(cur->right);
      }
    }
    
    std::cout << std::endl;
  }

  // ---------------------------------------------------------
  // Print tree in Depth-First order using a stack
  // (see slides 26 and 27)
  // ---------------------------------------------------------
  
  void printDFS() {
    std::cout << "DFS:";

    std::stack<Node *> s;
    s.push(root);
    while (!s.empty()) {
      Node *cur = s.top();
      s.pop();
      if (cur != nullptr) {
        std::cout << " " << cur->value;
        s.push(cur->left);
        s.push(cur->right);
      }
    }
    
    std::cout << std::endl;
  }

  // ---------------------------------------------------------
  // Read a tree in PreOrder from standard input
  // (see slides 28, 29 and 30)
  // ---------------------------------------------------------

  void read(std::string null) {
    root = readNode(null);
  }
  
  Node *readNode(std::string null) {
    std::string buffer;
    std::cin >> buffer;
    if (buffer == null) return nullptr;
    Node *n = new Node;
    std::istringstream ss(buffer);
    ss >> n->value;
    n->left = readNode(null);
    n->right = readNode(null);    
    return n;
  }

  // ---------------------------------------------------------
  // TODO: put the functions you need to implement below this
  // ---------------------------------------------------------

  int numberLeafs(){
    int res = 0;
    numberLeafsRec(root, res);
    return res;
  }

  void numberLeafsRec(Node* node, int &res){
    if (node == nullptr) return;
    else if (node->left == nullptr && node->right == nullptr) res++;
    else{
      numberLeafsRec(node->left, res);
      numberLeafsRec(node->right, res);
    }
  }

  bool strict(){
    bool res = true;
    strictRec(root, res);
    return res;
  }

  void strictRec(Node* node, bool &res){
    if(node == nullptr) return;
    if((node->left != nullptr) != (node->right != nullptr)) res = false;
    if (!res) return;
    strictRec(node->left, res);
    strictRec(node->right, res);
  }

  T & path(std::string s){
    if (s == "_") return root->value;
    return pathRec(root, s, 0);
  }

  T & pathRec(Node* node, const std::string &copy, size_t pos) {
    if (pos >= copy.size()) return node->value;
    char c = copy[pos];
    if (c == 'L') return pathRec(node->left, copy, pos + 1);
    return pathRec(node->right, copy, pos + 1);
  }

  int nodesLevel(int k){
    return nodesLevelRec(root, 0, k);
  }

  int nodesLevelRec(Node* node, int atual, int k){
    if (node == nullptr) return 0;
    if (atual == k) return 1;
    return nodesLevelRec(node->left, atual + 1, k) + nodesLevelRec(node->right, atual + 1, k);
  }

  int countEven(){
    int res = 0;
    countEvenRec(root, res);
    return res;
  }

  void countEvenRec(Node* node, int &res){
    if(node == nullptr) return;
    res += (node->value % 2 == 0);
    countEvenRec(node->left, res);
    countEvenRec(node->right, res);
  }

  std::vector<int> sumLevels() {
    std::vector<int> res = {};
    sumLevelsRec(root, 0, res);
    return res;
  }

  void sumLevelsRec(Node* node, int atual, std::vector<int>& res){
    if (node == nullptr) return;
    if ((int)res.size() <= atual) res.resize(atual+1, 0);
    res[atual] += node->value;
    sumLevelsRec(node->left, atual + 1, res);
    sumLevelsRec(node->right, atual + 1, res);
  }

  std::string maxSum(){
    std::pair<int, std::string> res = {0, ""};
    std::pair<int, std::string> atual = {0, ""};
    maxSumRec(root, res, atual);
    return res.second;
  }

  void maxSumRec(Node* node, std::pair<int, std::string>& res, std::pair<int, std::string> atual){
    atual.first += node->value;
    if(atual.first > res.first) res = atual;
    if (node->left != nullptr) maxSumRec(node->left, res, {atual.first, atual.second + "L"});
    if (node->right != nullptr) maxSumRec(node->right, res, {atual.first, atual.second + "R"});
  }

  // int countOddLevels(){
  //   std::vector<bool> res;
  //   for (int i = 0; i < height() + 1; i++){
  //     res.push_back(false);
  //   }
  //   countOddLevelsRec(root, 0, res);
  //   return std::count(res.begin(), res.end(), true);
  // }

  // void countOddLevelsRec(Node * node, int atual, std::vector<bool>& res){
  //   if(node == nullptr) return;
  //   if (node->value % 2 != 0) res[atual] = true;
  //   countOddLevelsRec(node->left, atual + 1, res);
  //   countOddLevelsRec(node->right, atual + 1, res);
  // }

  // int countSingleChild(){
  //   int res = 1;
  //   countSingleChildRec(root, res);
  //   return res;
  // }

  // void countSingleChildRec(Node * node, int& res){
  //   if(node == nullptr) return;
  //   if ((node->left != nullptr) != (node->right != nullptr)) res++;
  //   countSingleChildRec(node->left, res);
  //   countSingleChildRec(node->right, res);    
  // }
};


#endif

