#include "bst.h"
#include <cassert>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
  #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // консолыг UTF-8 горимд оруулна
  #endif
  // 1. Хоосон мод
  BST empty;
  assert(empty.height(NULL) == -1);
  assert(empty.contains(5) == false);

  /* 2. Мод үүсгэх:
            50
          /    \
        30      70
       /  \    /  \
     20   40  60   80
  */
  BST t;
  Node *root = NULL;
  int values[] = {50, 30, 70, 20, 40, 60, 80};
  for (int v : values) {
    root = t.insert(root, v);
  }

  // 3. Бүтэц зөв эсэх (бага нь зүүн, их нь баруун)
  assert(root->value == 50);
  assert(root->left->value == 30);
  assert(root->right->value == 70);
  assert(root->left->left->value == 20);
  assert(root->left->right->value == 40);
  assert(root->right->left->value == 60);
  assert(root->right->right->value == 80);

  // 4. parent заагч зөв эсэх
  assert(root->parent == NULL);
  assert(root->left->parent == root);
  assert(root->right->right->parent == root->right);

  // 5. Өндөр
  assert(t.height(root) == 2);
  assert(t.height(root->left) == 1);
  assert(t.height(root->left->left) == 0);

  // 6. contains
  assert(t.contains(50));
  assert(t.contains(20));
  assert(t.contains(80));
  assert(!t.contains(55));
  assert(!t.contains(100));

  // 7. findRoot
  assert(t.findRoot(root->left->right) == root);
  assert(t.findRoot(root) == root);

  // 8. Тэнцвэргүй мод
  BST line;
  Node *lroot = NULL;
  for (int v = 1; v <= 5; v++) {
    lroot = line.insert(lroot, v);
  }
  assert(line.height(lroot) == 4);

  // 9. Хэвлэх
  t.print(root->left->right);

  std::cout << "\nAll tests paased succesfully!\n";
  return 0;
}