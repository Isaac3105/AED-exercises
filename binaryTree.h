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
    return numberLeafs(root);
  }

  int numberLeafs(Node* leaf){
    if (leaf == nullptr)  return 0;
    Node* left = leaf->left;
    Node* right = leaf->right;
    if (right == nullptr && left == nullptr) return 1;
    return numberLeafs(left) + numberLeafs(right);
  }

  bool strict(){
    return strict(root);
  }

  bool strict(Node* leaf){
    Node* left = leaf->left;
    Node* right = leaf->right;
    if (right == nullptr && left == nullptr) return 1;
    else if(right != nullptr && left != nullptr) return strict(right) && strict(left);
    else return 0;
  }

  T& path(std::string s){
    return path(s, root);
  }

  T& path(std::string s, Node* leaf){
    if (s[0] == '_') return leaf->value;
    if (s.size() == 0) return leaf->value;
    if (s[0] == 'R') return path(s.substr(1), leaf->right);
    return path(s.substr(1), leaf->left);
  }

  int nodesLevel(int k){
    return nodesLevel(0, k, root);
  }

  int nodesLevel(int index, int k, Node* leaf){
    if(leaf == nullptr) return 0;
    if(index == k) return 1;
    return nodesLevel(index + 1, k, leaf->left) + nodesLevel(index + 1, k, leaf->right);
  }


  int countEven(){
    return countEven(root);
  }

  int countEven(Node* leaf){
    if (leaf == nullptr) return 0;
    return (leaf->value % 2 == 0) + countEven(leaf->left) + countEven(leaf->right);
  }

  int nodesLevelSum(int k){
    return nodesLevelSum(0, k, root);
  }

  int nodesLevelSum(int index, int k, Node* leaf){
    if(leaf == nullptr) return 0;
    if(index == k) return leaf->value;
    return nodesLevelSum(index + 1, k, leaf->left) + nodesLevelSum(index + 1, k, leaf->right);
  }

  std::vector<int> sumLevels(){
    std::vector<int> res = {};
    sumLevels(root, 0, res);
    return res;
  }

  void sumLevels(Node* leaf, int index, std::vector<int> &levs){
    if(leaf == nullptr) return;
    if(index >= levs.size()) levs.push_back(leaf->value);
    else levs[index] += leaf->value;
    index++;
    sumLevels(leaf->left, index, levs);
    sumLevels(leaf->right, index, levs);
  }

  std::string maxSum(){
    return maxSum(root, root->value, "").second;
  }

  std::pair<int, std::string> maxSum(Node* leaf, int max, std::string path){
    if(leaf == nullptr) return {max, path.substr(0, path.length() - 1)};
    
    std::pair<int,std::string> max1 = maxSum(leaf->left, max + leaf->value, path + "L"); 
    std::pair<int,std::string> max2 = maxSum(leaf->right, max + leaf->value, path + "R"); 
    return max1.first > max2.first ?  max1 : max2;

  }

};


/* 
int res = 0;
    if (leaf == nullptr)  return 0;
    else res++;
    left = leaf->left;
    res += numberLeafs(left);
    right = leaf->right;
    res += numberLeafs(right);
    return res; */


#endif
