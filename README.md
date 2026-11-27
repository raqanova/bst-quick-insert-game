# BST Quick Insert · Хурдан байршуулалт

![Gameplay](screenshots/gameplay.gif)

A C++ console game built around a hand-written **Binary Search Tree**. A new number appears and you place it into the tree yourself: starting from the root, press **A** (go left, smaller) or **D** (go right, larger) at each node until you reach an empty spot, before the timer runs out. The tree grows with every number, so the path gets longer and the game gets harder.

*Made for the Data Structures course (ICSI202) at the National University of Mongolia.*

## Quick start (Windows)
```bash
g++ main.cpp bst.cpp -o game
./game
```
Requires a C++17 compiler (g++ / MinGW-w64). The game uses `conio.h` and `windows.h`, so it runs on **Windows only**. Best viewed in Windows Terminal or the VS Code terminal.

| Key | Action |
|---|---|
| `A` / `D` | Go left / right |
| `Space` | Start |
| `R` | Restart |
| `Q` | Quit |

## How the BST is used
| Game event | BST operation |
|---|---|
| Player presses A / D | One comparison step of the insert path |
| Player reaches an empty spot | `insert()` places the number (same path the player took) |
| Picking a new number | `contains()` prevents duplicates |
| Wrong key or time out | `insert()` puts the number in its correct place automatically |
| Game over screen | `height()` shows the final tree height |
| Restart | `clear()` frees the old tree |

The tree is drawn top-down with box-drawing lines; node positions are computed with an inorder traversal.

---

## Монгол тайлбар

### Товч тайлбар
Шинэ тоо ирэх бүрт тоглогч түүнийг Binary Search Tree-д өөрөө байршуулна. Root-ээс эхлэн зангилаа бүрт "бага бол зүүн, их бол баруун" гэж шийдэж, хоосон байранд хүргэнэ. Мод томрох тусам зам уртсаж, хэцүү болно.

### Хэрхэн ажиллуулах
- C++17 compiler (g++ / MinGW-w64), **зөвхөн Windows** (`conio.h`, `windows.h` ашигласан)
- Тоглоом:
  ```
  g++ main.cpp bst.cpp -o game
  ./game
  ```
- BST-ийн шалгалт:
  ```
  g++ test_bst.cpp bst.cpp -o test_bst
  ./test_bst
  ```

### Хэрхэн тоглох
- **Зорилго:** 12 тоог зөв байранд нь байршуулах.
- **Тоо:** мод 0 язгууртай эхэлнэ. Шинэ тоонууд −100-аас 100 хооронд, давхардахгүй.
- **Удирдлага:**
  - `A`: зүүн (шинэ тоо одоогийн зангилаанаас бага)
  - `D`: баруун (шинэ тоо одоогийн зангилаанаас их)
  - `Space`: эхлэх
  - `R`: шинээр эхлэх
  - `Q`: гарах
- **Дэлгэц:** мод дээрээс доош хэвлэгдэнэ. Одоогийн зангилаа `[0]` гэж хаалтанд ногоон өнгөтэй харагдана.
- **Хугацаа:** тоо бүрийг тодорхой хугацаанд багтаж байршуулах ёстой. Шинэ тоо бүрт 8 секунд, оноо нэмэгдэх бүрт 0.4 секундээр богиносоно. Хамгийн багадаа 3 секунд.
- **Ялах:** 12 оноо авах.
- **Ялагдах:** дараах тохиолдлуудад амь хасагдана. 3 амь дуусвал ялагдана.
  - буруу чиглэл дарах (тоо автоматаар зөв байрандаа орно)
  - хугацаандаа амжиж тоог байршуулж чадаагүй

### Ашигласан өгөгдлийн бүтэц
- **Үндсэн бүтэц:** Binary Search Tree
- **Хэрэгжүүлсэн файл, класс:** `bst.h`, `bst.cpp` → `Node` (`value`, `parent`, `left`, `right`), `BST` (`newNode`, `insert`, `contains`, `height`, `findRoot`, `print`, `clear`, `~BST`)
- **Тоглоомд юунд ашигласан:**
  - Тоглогчийн алхам бүр = BST-д оруулах (insert) замын нэг харьцуулалт.
  - Хоосон байранд хүрэхэд `insert` дуудагдана.
  - Шинэ тоо давтагдахгүйн тулд `contains`-оор шалгана.
  - Тоглоом дуусахад `height`-аар модны өндрийг харуулна.
  - Тоглоом шинээр эхлэхэд `clear`-аар хуучин модыг устгаж хоослоно.
- **Яагаад массив биш энэ бүтцийг сонгосон:**
  - Тоглоомын гол механик нь BST-ийн "бага → зүүн, их → баруун" дүрэм өөрөө.
  - Оруулах, хайх нь O(h). Тэнцвэртэй модонд h ≈ log n, харин эрэмбэлэгдсэн массивт оруулах нь элементүүдийг шилжүүлэх тул O(n).
  - Модны хэлбэр (тэнцвэртэй эсэх) тоглоомын хүнд эсэхийг шууд тодорхойлдог: өндөр мод = урт зам.
- **Туслах бүтэц, алгоритм:**
  - Inorder traversal: модыг дэлгэцэнд зурахдаа зангилааны хэвтээ байрлалыг тооцоолох
  - `std::vector`, `std::string`: зөвхөн модыг консолд зурах хүснэгтэд

### Өөрийн онцлог
BST-д тоо оруулах алгоритмыг тоглогч өөрөө гараар гүйцэтгэдэг. Мод тэнцвэргүй болох тусам зам уртасч тоглоом хэцүүддэг тул BST-ийн өндөр яагаад чухал болохыг тоглож байхдаа мэдэрнэ.