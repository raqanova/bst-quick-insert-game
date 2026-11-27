#ifndef BST_H
#define BST_H

struct Node {
  int value;
  struct Node *parent;
  struct Node *left;
  struct Node *right;
};

class BST {
  Node *root;
public:
  BST(){root = nullptr;} 
  Node *newNode(int v);
  Node *insert(Node *, int v);
  bool contains(int v);
  int height(Node *);
  Node *findRoot(Node *);
  void print(Node *);
  void clear(Node *);
  ~BST();
};

#endif