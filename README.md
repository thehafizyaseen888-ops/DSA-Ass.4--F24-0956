 # Data Structures and Algorithms — Assignment 4

**Student Name:** Muhammad Yaseen  
**Roll Number:** F24-0956  
**Language:** C++ (Standard Library: `<iostream>`, `<string>`, `<ctime>`)

---

## Overview

This C++ console application demonstrates core data structures and graph algorithms using personalized parameters derived from Roll Number **F24-0956** (`RR = 56`):

- **Hash Table Size (`m`):** `11 + (56 % 5) = 12`
- **Hash Function:** `h(key) = (ASCII_Sum(key) + 56) % 12`
- **BST Keys (`key_i = (56 + 13 * i) % 100` for `i = 0..9`):** `56, 69, 82, 95, 8, 21, 34, 47, 60, 73`
- **Graph Start Vertex:** `56 % 7 = 0` (*University Campus*)
- **Graph Destination Vertex:** `(56 + 3) % 7 = 3` (*Main City Market*)

---

## Program Structure & Modules

### 1. Hash Table (`ChainingHashTable` & `LinearProbingHashTable`)
- Hashes **10 local/landmark place names** into a table of size `12`.
- **Separate Chaining:** Uses linked-list buckets (`ChainNode`) to handle collisions, supports insertion, search, deletion, and calculates the load factor.
- **Linear Probing:** Uses open addressing with step `+ 1` (`mod 12`) and tracks per-key and total probe collisions.

### 2. Binary Search Tree (`BST`)
- Inserts the 10 generated integer keys into a standard BST (`BSTNode`).
- Supports **Inorder**, **Preorder**, and **Postorder** traversals.
- Computes **tree height** (in edges), **minimum key**, and **maximum key**.
- Supports **search** (`key_5`) and **deletion** (including deleting the root node `key_0` using the inorder successor when two children exist).

### 3 & 4. Weighted Graph, Traversals & Dijkstra (`WeightedGraph` & `MinHeap`)
- Models a **7-vertex undirected weighted graph** (distances in `km`) with 11 edges using an adjacency list (`AdjEdge`).
- **BFS & DFS:** Traverses from vertex `0` (*University Campus*), visiting neighbors sorted alphabetically by location name.
- **Dijkstra's Shortest Path:** Uses a custom array-based binary `MinHeap` (with lazy deletion for stale entries) to compute shortest paths from vertex `0` to all vertices and reconstructs the shortest path to vertex `3` (*Main City Market*).

### 5. Topological Sort & Cycle Detection (`runKahnTopoSort`)
- Models a **6-course prerequisite DAG** using a `6x6` adjacency matrix and 7 prerequisite edges.
- Runs **Kahn's Algorithm** (indegree + queue) to output a valid topological ordering.
- Tests **cycle detection** by adding a reverse edge from *Algorithms* (`3`) to *Data Structures* (`2`) and verifying that a valid topological sort is impossible when a cycle is present.

---

## Compilation & Execution

### Using `g++`
```bash
g++ -std=c++17 -Wall -Wextra assignment4.cpp -o assignment4
./assignment4
