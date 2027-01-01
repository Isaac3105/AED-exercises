# AED Exercises — Algorithms and Data Structures (2025/2026)

My personal C++ solutions to the practical exercises from **Algoritmos e Estruturas de Dados (AED)** — **L.EIC (FEUP/FCUP)**, academic year **2025/2026** ([course page](http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2526/)).

## Why This Repo Is Public

I kept this repository private while taking the course and decided to make it public afterwards so it can help other students going through AED.

When you are stuck on a Mooshak problem or preparing for a test, seeing how someone else approached an exercise can help things click. That is the whole reason I am sharing this.

> **A quick heads-up:** These are the actual solutions I wrote while taking the course. Many of them are probably not the cleanest, shortest, or most optimal way to solve the problem — they are just working attempts from when I was learning the material (and `aed010.cpp` is left as an unfinished attempt).
>
> Please try to solve each exercise on your own first and use this repository as a reference to compare approaches or get unstuck, rather than copying solutions directly.

## Repository Structure

### Root Directory
- **`aed001.cpp` – `aed081.cpp`** — Individual Mooshak exercise solutions (some exercise numbers are skipped or implemented inside the data structure headers below).
- **`aed026_027_028_029_030_031.h`** — Singly Linked List exercises (AED 026–031).
- **`aed039_040_041_042_043_044_045.h`** — Binary Tree exercises (AED 039–045).
- **`binarySearchTree.h`** — Binary Search Tree exercise (AED 052).
- **`graph1.h` & `graph.h`** — Graph exercises: out-degrees, connected components, topological sorting, cycle detection, shortest distances, diameter, and strongly connected components.
- **`hashTableSC.h`** — Hash Table (separate chaining) exercise (AED 075).
- **`teste.cpp`** — Small local driver used to test graph methods.

### Test Preparation Folders
- **`teste1/`** — Re-solved exercises and linked list practice from preparing for Test 1.
- **`teste2/`** — Re-solved exercises and binary tree / graph practice from preparing for Test 2.

## Compiling

Standalone `.cpp` solutions can be compiled with any C++17 compiler, for example:

```bash
g++ -std=c++17 -Wall -Wextra aed001.cpp -o aed001
./aed001
```

Header-only exercises (linked lists, trees, graphs, hash tables) are meant to be used with the driver/test code provided on the course page / Mooshak.

## Credits

Base data structure templates (`SinglyLinkedList`, `BTree`, `BSTree`, `Graph`, `HashTableSC`) were provided by the AED teaching staff (Pedro Ribeiro, DCC/FCUP).
