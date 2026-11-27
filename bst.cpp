#include "bst.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Node *BST::newNode(int value) {
  Node *t = new Node;
  t->value = value;
  t->parent = NULL;
  t->left = NULL;
  t->right = NULL;
  return t;
}

Node *BST::insert(Node *n, int value) {
  if (n == NULL){
    root = newNode(value);
    return root;
  }
  Node *node = newNode(value);
  Node *current = n;
  while(current != NULL){
    if (current->value < node->value){
      if (current->right == NULL){
        current->right = node;
        node->parent = current;
        break;
      }
      current = current->right;
    } else {
      if (current->left == NULL){
        current->left = node;
        node->parent = current;
        break;
      }
      current = current->left;
    }
  }
  return n;
}

int BST::height(Node *nd) {
  if (nd == NULL) return -1;
  int leftH = height(nd->left);
  int rightH = height(nd->right);
  return 1 + (leftH > rightH ? leftH : rightH);
}

Node *BST::findRoot(Node *nd) {
  if (nd == NULL) return NULL;
  Node *current = nd;
  while (current->parent != NULL){
    current = current->parent;
  }
  return current;
}

bool BST::contains(int v){
  Node *current = root;
  while (current != NULL){
    if (current->value == v) return true;
    current = (v < current->value) ? current->left : current->right;
  }
  return false;
}

static const int W = 4; // тоо хоорондын зай (нүдээр)

struct Pos { Node *node; int x; int depth; }; // зангилаа, багана, гүн

// Inorder дарааллаар зангилаа бүрийн байрлалыг тооцоолно
static void collect(Node *n, int depth, int &idx, vector<Pos> &out) {
  if (n == NULL) return;
  collect(n->left, depth + 1, idx, out);
  out.push_back({n, idx * W + 2, depth});
  idx++;
  collect(n->right, depth + 1, idx, out);
}

// Зангилааны баганыг жагсаалтаас хайж олно
static int xOf(Node *n, vector<Pos> &all) {
  for (Pos &p : all)
    if (p.node == n) return p.x;
  return 0;
}

void BST::print(Node *current) {
  if (root == NULL) return;
  vector<Pos> all; // бүх зангилааны байрлал
  int idx = 0;
  collect(root, 0, idx, all); // байрлалуудыг тооцоолох

  int rows = 2 * height(root) + 1;  // түвшин бүрт 2 мөр (тоо + зураас)
  int cols = idx * W + 4;
  vector<vector<string>> grid(rows, vector<string>(cols, " ")); // хоосон "цаас"

  for (Pos &p : all) {
    int r = 2 * p.depth; // тоо бичих мөр
    string label = to_string(p.node->value); // тоог текст болгох
    if (p.node == current) label = "[" + label + "]";  // одоогийн зангилааг тэмдэглэх
    int start = p.x - (int)label.size() / 2;  // голлуулж эхлэх багана
    for (int k = 0; k < (int)label.size(); k++) { // тэмдэгт бүрийг нүдэнд
      string cell(1, label[k]);
      if (p.node == current && k == 0) cell = "\033[92m" + cell;   // эхний нүд
      if (p.node == current && k == (int)label.size() - 1) cell = cell + "\033[97m";    // сүүлийн нүд
      grid[r][start + k] = cell;
    }

    Node *L = p.node->left, *R = p.node->right;
    if (L != NULL) { // зүүн хүүхэд рүү зураас
      int lx = xOf(L, all);
      grid[r + 1][lx] = "┌";
      for (int c = lx + 1; c < p.x; c++) grid[r + 1][c] = "─";
    }
    if (R != NULL) { // баруун хүүхэд рүү зураас
      int rx = xOf(R, all);
      grid[r + 1][rx] = "┐";
      for (int c = p.x + 1; c < rx; c++) grid[r + 1][c] = "─";
    }
    if (L != NULL && R != NULL) grid[r + 1][p.x] = "┴"; // хоёр хүүхэдтэй
    else if (L != NULL)         grid[r + 1][p.x] = "┘"; // зөвхөн зүүн
    else if (R != NULL)         grid[r + 1][p.x] = "└"; // зөвхөн баруун
  }

  for (auto &row : grid) { // мөр бүрийг хэвлэх
    string line;
    for (auto &cell : row) line += cell; // нүднүүдийг нэг мөр болгох
    cout << "\033[37m" << line << "\033[0m" << "\n";
  }
}

static void destroy(Node *n){
  if (n == NULL) return;
  destroy(n->left);
  destroy(n->right);
  delete n;
}

BST::~BST(){
  destroy(root);
}

void BST::clear(Node *n){
  if (n == NULL) return;
  root = findRoot(n);
  destroy(root);
  root = nullptr;
}