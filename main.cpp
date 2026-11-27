#include "bst.h"
#include <iostream>
#include <string>
#include <cstdlib> // rand(), srand(): санамсаргүй тоо; system("cls"): дэлгэц цэвэрлэх
#include <ctime> // time(NULL)
#include <conio.h> // _kbhit(): товч дарагдсан эсэх, _getch(): Enter-гүйгээр товч унших
#include <windows.h> // SetConsoleOutputCP: UTF-8, GetTickCount: хугацаа хэмжих, Sleep: амраах, SetConsoleCursorPosition: курсорыг (0,0) руу, SetConsoleCursorInfo: курсор нуух
#include <cctype> // tolower(): A/a, D/d-г ижил болгож шалгах
using namespace std;

int val, lives = 3, score = 0;
BST tree;
Node* root, *cur;
string msg;
const int WIN = 12;

void draw(int bars){
  COORD pos = {0, 0};
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

  cout << "\033[96m" << "Шинэ тоо: " << "\033[0m" << "\033[97m" << val << "\033[0m" << "     \033[96mАмь: " << "\033[0m" << "\033[97m" << lives << "\033[0m" << "     \033[96mОноо: " << "\033[0m" << "\033[97m" << score << "/" << WIN << "\033[0m     \033[96mХугацаа: " << "\033[0m" << "\033[97m" << string(bars, '#') << string(10-bars, '-') << string(10, ' ') << "\033[0m"<< endl;
  cout << endl;
  tree.print(cur);
  cout << endl;
  cout << "\033[93m" << "Харьцуулах: " << val << " ? " << cur->value << string(10, ' ') << "\033[0m" << endl;
  cout << endl;
  cout << "\033[36m" << "A = зүүн   D = баруун" << "\033[0m" << endl;
  cout << endl;
  cout << msg << string(40, ' ') << endl;
}

int timeLimit(){
  int limit = 8000 - score*400;
  if (limit < 3000) return 3000;
  return limit;
}

void showMenu(){
  system("cls");
  cout << "\033[96m" << "====================================================================" << "\033[0m" << endl;
  cout << "\033[96m" << "                         ХУРДАН БАЙРШУУЛАЛТ" << "\033[0m" << endl;
  cout << "\033[96m" << "====================================================================" << "\033[0m" << endl;
  cout << endl;
  cout << "\033[97m" << "Шинээр ирсэн тоо бүрийг Binary Search Tree-гийн зөв байрлалд нь оруул." << endl;
  cout << "12 тоо зөв байршуулж чадвал та ялна." << endl;
  cout << "Гэхдээ тоо байршуулах нь хугацаатай гэдгийг анхаар!" << endl;
  cout << "Хугацаандаа амжихгүй бол -1 амь." << endl;
  cout << "Та 3 амьтай!" << endl;
  cout << "Зөв байршуулалт бүрт +1 оноо." << endl;
  cout << "Таны цуглуулсан оноо ихсэх тусам хугацаа богиносох болно." << "\033[0m"<< endl; 
  cout << "\033[92m" << "Зүүн бол A, баруун бол D товчийг дарахыг анхаарна уу!" << "\033[0m" << endl;
  cout << endl;
  cout << "\033[93m" << "SPACE - эхлэх" << "\033[0m" << endl;
  cout << "\033[91m" << "Q - тоглоомоос гарах" << "\033[0m" << endl;
}

bool playGame(){
  lives = 3;
  score = 0;
  msg = "";
  tree.clear(root);
  root = tree.insert(NULL, 0);

  while (lives > 0 && score < WIN){
    do {
      val = rand()%201 - 100;
    } while (tree.contains(val));
    cur = root;
    system("cls");
    DWORD start = GetTickCount(); // эерэг бүхэл тоон хувьсагч
    int lastBars = -1;
    
    while (true) {
      int interval = GetTickCount() - start;
      if (interval > timeLimit()){
        lives--;
        root = tree.insert(root, val);
        msg = "\033[91mХугацаа дууслаа! -1 амь\033[0m";
        break;
      }
      int bars = (timeLimit() - interval)*10/timeLimit();
      if (bars != lastBars){
        draw(bars);
        lastBars = bars;
      }
      if (_kbhit()){
        int key = _getch();
        char right_way = (val < cur->value) ? 'a' : 'd'; 
        if (tolower(key) == 'a' || tolower(key) == 'd'){
          if (right_way == tolower(key)){
            if (tolower(key) == 'a'){
              if (cur->left == NULL){
                root = tree.insert(root, val);
                score++;
                msg = "\033[92mЗөв! " + to_string(val) + " байрандаа орлоо!\033[0m";
                break;
              } else {
                cur = cur->left;
                lastBars = -1;
              }
            } else {
              if (cur->right == NULL){
                root = tree.insert(root, val);
                score++;
                msg = "\033[92mЗөв! " + to_string(val) + " байрандаа орлоо!\033[0m";
                break;
              }else {
                cur = cur->right;
                lastBars = -1;
              }
            }
          } else {
            lives--;
            root = tree.insert(root, val);
            msg = "\033[91mБуруу! " + to_string(val) + (val < cur->value ? " < " : " > ") + to_string(cur->value) + " байсан. -1 амь\033[0m";
            break;
          }
        } else if (tolower(key) == 'q'){
          return false;
        }else continue;
      } else {
        Sleep(30);
      }
    }
  }
  system("cls");
  if (score >= WIN) cout << "\033[92m*****Яллаа!*****\033[0m" << endl;
  else cout << "\033[91m*****Ялагдлаа!*****\033[0m" << endl;
  cout << endl;
  cout << "\033[97mОноо: " << score << "     " << "Модны өндөр: " << tree.height(root) << "\033[0m" << endl;
  cout << endl;
  tree.print(NULL);
  cout << endl;
  cout << "\033[36m" << "R - дахин тоглох    Q - гарах" << "\033[0m" << endl;
  return true;
}

int main() {
  #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
  #endif
  CONSOLE_CURSOR_INFO ci = {1, FALSE};
  SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);

  HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); // консолын цонхыг авах
  DWORD mode;
  GetConsoleMode(h, &mode);  // одоогийн тохиргоог унших
  SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); // ANSI өнгийн кодыг асаах

  showMenu();
  int menukey;
  do {
    menukey = _getch();
  } while((tolower(menukey) != ' ') && (tolower(menukey) != 'q'));
  if (tolower(menukey) == 'q') return 0;
  else if (tolower(menukey) == ' '){
    srand(time(NULL));
    while (true){
      if (!playGame()) return 0;
      int gamekey;
      do {
        gamekey = _getch();
      } while((tolower(gamekey) != 'r') && (tolower(gamekey) != 'q'));
      if (tolower(gamekey) == 'q') return 0;
    }    
  }
}