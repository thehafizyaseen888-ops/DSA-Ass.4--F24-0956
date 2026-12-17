
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// Personalized parameters for Roll No: F24-0956
// RR = 56, T = 5, U = 6
// Hash table size m = 11 + (56 % 5) = 12
// Hash function h(key) = (ASCII_Sum(key) + 56) % 12
// BST keys: key_i = (56 + 13 * i) % 100 for i = 0..9
//   -> 56, 69, 82, 95, 8, 21, 34, 47, 60, 73
// Graph Start = 56 % 7 = 0, Destination = (56 + 3) % 7 = 3

const string STUDENT_NAME = "Muhammad Yaseen";
const string ROLL_NUMBER  = "F24-0956";
const int    RR_VAL       = 56;
const int    HASH_SIZE    = 12;
const int    NUM_PLACES   = 10;
const int    NUM_BST_KEYS = 10;
const int    NUM_VERTICES = 7;
const int    START_VERTEX = 0;
const int    DEST_VERTEX  = 3;

// ---------------- BANNER ----------------

void printBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char dateBuf[16];
    char timeBuf[16];
    if (ltm != 0) {
        strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d", ltm);
        strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", ltm);
    } else {
        snprintf(dateBuf, sizeof(dateBuf), "Unavailable");
        snprintf(timeBuf, sizeof(timeBuf), "Unavailable");
    }

    cout << "============================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 4\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NUMBER << "\n";
    cout << "Date         : " << dateBuf << "\n";
    cout << "Time         : " << timeBuf << "\n";
    cout << "============================================================\n\n";
}

// ---------------- PART 1: HASH TABLE (CHAINING & LINEAR PROBING) ----------------

int asciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.size(); i++) {
        sum += static_cast<unsigned char>(key[i]);
    }
    return sum;
}

int hashIndex(const string& key, int m = HASH_SIZE) {
    return (asciiSum(key) + RR_VAL) % m;
}

struct ChainNode {
    string key;
    ChainNode* next;
};

class ChainingHashTable {
private:
    ChainNode* buckets[HASH_SIZE];
    int storedCount;

public:
    ChainingHashTable() : storedCount(0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            buckets[i] = 0;
        }
    }

    ~ChainingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            ChainNode* curr = buckets[i];
            while (curr != 0) {
                ChainNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
    }

    void insertKey(const string& key) {
        int idx = hashIndex(key);
        bool occupied = (buckets[idx] != 0);

        ChainNode* node = new ChainNode;
        node->key = key;
        node->next = 0;

        if (buckets[idx] == 0) {
            buckets[idx] = node;
        } else {
            ChainNode* curr = buckets[idx];
            while (curr->next != 0) {
                curr = curr->next;
            }
            curr->next = node;
        }
        storedCount++;

        cout << "  Insert \"" << key << "\" -> index " << idx;
        if (occupied) {
            cout << " [COLLISION - appended to chain]";
        }
        cout << "\n";
    }

    bool searchKey(const string& key, int& outIdx) const {
        outIdx = hashIndex(key);
        ChainNode* curr = buckets[outIdx];
        while (curr != 0) {
            if (curr->key == key) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool deleteKey(const string& key) {
        int idx = hashIndex(key);
        ChainNode* curr = buckets[idx];
        ChainNode* prev = 0;

        while (curr != 0) {
            if (curr->key == key) {
                if (prev == 0) {
                    buckets[idx] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                storedCount--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        cout << "Chaining Hash Table (m = " << HASH_SIZE << ", keys = " << storedCount << "):\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  [" << i << "]: ";
            ChainNode* curr = buckets[i];
            if (curr == 0) {
                cout << "EMPTY";
            } else {
                while (curr != 0) {
                    cout << "\"" << curr->key << "\"";
                    if (curr->next != 0) cout << " -> ";
                    curr = curr->next;
                }
            }
            cout << "\n";
        }
        double lf = static_cast<double>(storedCount) / static_cast<double>(HASH_SIZE);
        cout << "  Load Factor = " << storedCount << " / " << HASH_SIZE << " = " << lf << "\n";
    }
};

class LinearProbingHashTable {
private:
    string table[HASH_SIZE];
    bool occupied[HASH_SIZE];
    int totalCollisions;
    int storedCount;

public:
    LinearProbingHashTable() : totalCollisions(0), storedCount(0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }

    bool insertKey(const string& key) {
        if (storedCount >= HASH_SIZE) {
            cout << "  Table full! Cannot insert \"" << key << "\"\n";
            return false;
        }
        int home = hashIndex(key);
        int idx = home;
        int keyCollisions = 0;

        while (occupied[idx]) {
            keyCollisions++;
            totalCollisions++;
            idx = (idx + 1) % HASH_SIZE;
        }

        table[idx] = key;
        occupied[idx] = true;
        storedCount++;

        cout << "  Key \"" << key << "\" | home=" << home << " -> placed at=" << idx;
        if (keyCollisions > 0) {
            cout << " | probe collisions=" << keyCollisions;
        } else {
            cout << " | no collision";
        }
        cout << "\n";
        return true;
    }

    void display() const {
        cout << "Linear Probing Hash Table (m = " << HASH_SIZE << "):\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  [" << i << "]: " << (occupied[i] ? ("\"" + table[i] + "\"") : "[EMPTY]") << "\n";
        }
        cout << "Total insertion collisions (probe steps onto occupied slots): " << totalCollisions << "\n";
    }
};

void runPart1Demo() {
    cout << "\n--- PART 1: HASH TABLE (CHAINING & LINEAR PROBING) ---\n";
    string places[NUM_PLACES] = {
        "Home of Muhammad Yaseen",
        "DHQ Hospital",
        "University Campus",
        "Central Library",
        "Main City Market",
        "General Bus Stand",
        "Railway Station",
        "City Sports Complex",
        "Jinnah Public Park",
        "Civil Secretariat"
    };

    cout << "\n1) Hash Index Calculations (m = " << HASH_SIZE << ", RR = " << RR_VAL << "):\n";
    for (int i = 0; i < NUM_PLACES; i++) {
        int s = asciiSum(places[i]);
        int h = hashIndex(places[i]);
        cout << "  " << (i + 1) << ". \"" << places[i] << "\" -> ASCII=" << s
             << ", (" << s << " + " << RR_VAL << ") % " << HASH_SIZE << " = " << h << "\n";
    }

    cout << "\n2) Separate Chaining Insertion:\n";
    ChainingHashTable cht;
    for (int i = 0; i < NUM_PLACES; i++) {
        cht.insertKey(places[i]);
    }
    cout << "\n";
    cht.display();

    string existingKey = "Central Library";
    string missingKey = "Moon Rocket Station";
    int foundIdx = -1;

    cout << "\nSearch \"" << existingKey << "\": "
         << (cht.searchKey(existingKey, foundIdx) ? "FOUND" : "NOT FOUND")
         << " (bucket " << foundIdx << ")\n";
    cout << "Search \"" << missingKey << "\": "
         << (cht.searchKey(missingKey, foundIdx) ? "FOUND" : "NOT FOUND")
         << " (bucket " << foundIdx << ")\n";

    cout << "\nDeleting \"" << existingKey << "\"...\n";
    cht.deleteKey(existingKey);
    cht.display();

    cout << "\n3) Linear Probing Insertion:\n";
    LinearProbingHashTable lpht;
    for (int i = 0; i < NUM_PLACES; i++) {
        lpht.insertKey(places[i]);
    }
    cout << "\n";
    lpht.display();
}

// ---------------- PART 2: BINARY SEARCH TREE (BST) ----------------

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, int val) {
        if (node == 0) {
            BSTNode* n = new BSTNode;
            n->key = val;
            n->left = n->right = 0;
            return n;
        }
        if (val < node->key) {
            node->left = insertRec(node->left, val);
        } else if (val > node->key) {
            node->right = insertRec(node->right, val);
        }
        return node;
    }

    bool searchRec(BSTNode* node, int val) const {
        if (node == 0) return false;
        if (node->key == val) return true;
        if (val < node->key) return searchRec(node->left, val);
        return searchRec(node->right, val);
    }

    BSTNode* findMinNode(BSTNode* node) const {
        while (node != 0 && node->left != 0) {
            node = node->left;
        }
        return node;
    }

    BSTNode* findMaxNode(BSTNode* node) const {
        while (node != 0 && node->right != 0) {
            node = node->right;
        }
        return node;
    }

    BSTNode* deleteRec(BSTNode* node, int val) {
        if (node == 0) return 0;
        if (val < node->key) {
            node->left = deleteRec(node->left, val);
        } else if (val > node->key) {
            node->right = deleteRec(node->right, val);
        } else {
            if (node->left == 0) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == 0) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* succ = findMinNode(node->right);
            node->key = succ->key;
            node->right = deleteRec(node->right, succ->key);
        }
        return node;
    }

    int heightRec(BSTNode* node) const {
        if (node == 0) return -1;
        int lh = heightRec(node->left);
        int rh = heightRec(node->right);
        return 1 + (lh > rh ? lh : rh);
    }

    void inorderRec(BSTNode* node) const {
        if (node == 0) return;
        inorderRec(node->left);
        cout << node->key << " ";
        inorderRec(node->right);
    }

    void preorderRec(BSTNode* node) const {
        if (node == 0) return;
        cout << node->key << " ";
        preorderRec(node->left);
        preorderRec(node->right);
    }

    void postorderRec(BSTNode* node) const {
        if (node == 0) return;
        postorderRec(node->left);
        postorderRec(node->right);
        cout << node->key << " ";
    }

    void displayStructRec(BSTNode* node, int depth) const {
        if (node == 0) return;
        for (int i = 0; i < depth; i++) cout << "  ";
        cout << "- " << node->key << "\n";
        displayStructRec(node->left, depth + 1);
        displayStructRec(node->right, depth + 1);
    }

    void clearRec(BSTNode* node) {
        if (node == 0) return;
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }

public:
    BST() : root(0) {}
    ~BST() { clearRec(root); }

    void insert(int val) { root = insertRec(root, val); }
    bool search(int val) const { return searchRec(root, val); }
    void remove(int val) { root = deleteRec(root, val); }
    int height() const { return heightRec(root); }

    int minKey() const {
        BSTNode* m = findMinNode(root);
        return (m != 0) ? m->key : -1;
    }

    int maxKey() const {
        BSTNode* m = findMaxNode(root);
        return (m != 0) ? m->key : -1;
    }

    void printInorder() const { inorderRec(root); cout << "\n"; }
    void printPreorder() const { preorderRec(root); cout << "\n"; }
    void printPostorder() const { postorderRec(root); cout << "\n"; }
    void displayStructure() const {
        if (root == 0) {
            cout << "  [Empty BST]\n";
            return;
        }
        displayStructRec(root, 0);
    }
};

void runPart2Demo() {
    cout << "\n--- PART 2: BINARY SEARCH TREE (BST) ---\n";
    int keys[NUM_BST_KEYS];
    cout << "Generated BST Keys (i = 0..9): ";
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        keys[i] = (RR_VAL + 13 * i) % 100;
        cout << keys[i] << (i + 1 < NUM_BST_KEYS ? ", " : "\n");
    }

    BST bst;
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        bst.insert(keys[i]);
    }

    cout << "\nBST Structure (before deleting root):\n";
    bst.displayStructure();

    cout << "Inorder  : "; bst.printInorder();
    cout << "Preorder : "; bst.printPreorder();
    cout << "Postorder: "; bst.printPostorder();
    cout << "Height (edges): " << bst.height() << "\n";
    cout << "Smallest key  : " << bst.minKey() << "\n";
    cout << "Largest key   : " << bst.maxKey() << "\n";

    int target5 = keys[5];
    cout << "Search key_5 (" << target5 << "): "
         << (bst.search(target5) ? "FOUND" : "NOT FOUND") << "\n";

    int rootKey = keys[0];
    cout << "\nDeleting root node key_0 (" << rootKey << ")...\n";
    bst.remove(rootKey);

    cout << "Updated BST Structure:\n";
    bst.displayStructure();
    cout << "Updated Inorder: ";
    bst.printInorder();
}

// ---------------- PART 3 & 4: WEIGHTED GRAPH, BFS, DFS, MIN-HEAP, DIJKSTRA ----------------

struct AdjEdge {
    int to;
    double weight;
    AdjEdge* next;
};

class WeightedGraph {
private:
    string locations[NUM_VERTICES];
    AdjEdge* adj[NUM_VERTICES];

public:
    WeightedGraph() {
        locations[0] = "University Campus";
        locations[1] = "Central Library";
        locations[2] = "DHQ Hospital";
        locations[3] = "Main City Market";
        locations[4] = "General Bus Stand";
        locations[5] = "Railway Station";
        locations[6] = "City Sports Complex";

        for (int i = 0; i < NUM_VERTICES; i++) {
            adj[i] = 0;
        }
    }

    ~WeightedGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjEdge* curr = adj[i];
            while (curr != 0) {
                AdjEdge* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
    }

    string getLocation(int v) const { return locations[v]; }
    AdjEdge* getAdjList(int v) const { return adj[v]; }

    void addUndirectedEdge(int u, int v, double km) {
        if (u == v || u < 0 || v < 0 || u >= NUM_VERTICES || v >= NUM_VERTICES) return;
        AdjEdge* e1 = new AdjEdge;
        e1->to = v;
        e1->weight = km;
        e1->next = adj[u];
        adj[u] = e1;

        AdjEdge* e2 = new AdjEdge;
        e2->to = u;
        e2->weight = km;
        e2->next = adj[v];
        adj[v] = e2;
    }

    void buildDefaultRoads() {
        // 11 unique road connections (km)
        addUndirectedEdge(0, 1, 2.4);
        addUndirectedEdge(0, 2, 4.1);
        addUndirectedEdge(0, 4, 5.5);
        addUndirectedEdge(1, 3, 3.2);
        addUndirectedEdge(1, 6, 2.8);
        addUndirectedEdge(2, 3, 2.9);
        addUndirectedEdge(2, 5, 6.0);
        addUndirectedEdge(3, 4, 3.7);
        addUndirectedEdge(3, 5, 4.4);
        addUndirectedEdge(4, 6, 4.8);
        addUndirectedEdge(5, 6, 5.2);
    }

    void displayVertices() const {
        cout << "Graph Vertices (0 to 6):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  " << i << " -> " << locations[i] << "\n";
        }
    }

    void displayAdjacencyList() const {
        cout << "\nAdjacency List (Undirected Weighted Graph in km):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  [" << i << "] " << locations[i] << ": ";
            AdjEdge* curr = adj[i];
            if (curr == 0) {
                cout << "None";
            }
            while (curr != 0) {
                cout << "(" << curr->to << ": " << locations[curr->to] << ", " << curr->weight << " km)";
                if (curr->next != 0) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }

    // Collect neighbours of u sorted alphabetically by location name
    int getSortedNeighbours(int u, int outNbrs[]) const {
        int cnt = 0;
        AdjEdge* curr = adj[u];
        while (curr != 0) {
            outNbrs[cnt++] = curr->to;
            curr = curr->next;
        }
        for (int i = 0; i < cnt - 1; i++) {
            for (int j = 0; j < cnt - i - 1; j++) {
                if (locations[outNbrs[j]] > locations[outNbrs[j + 1]]) {
                    int t = outNbrs[j];
                    outNbrs[j] = outNbrs[j + 1];
                    outNbrs[j + 1] = t;
                }
            }
        }
        return cnt;
    }

    void bfs(int startV) const {
        bool visited[NUM_VERTICES];
        int queueArr[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;

        int front = 0, rear = 0;
        visited[startV] = true;
        queueArr[rear++] = startV;

        cout << "BFS from vertex " << startV << " (" << locations[startV] << "): ";
        bool first = true;
        while (front < rear) {
            int curr = queueArr[front++];
            if (!first) cout << " -> ";
            cout << curr << " (" << locations[curr] << ")";
            first = false;

            int nbrs[NUM_VERTICES];
            int nCnt = getSortedNeighbours(curr, nbrs);
            for (int i = 0; i < nCnt; i++) {
                int nxt = nbrs[i];
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    queueArr[rear++] = nxt;
                }
            }
        }
        cout << "\n";
    }

    void dfsUtil(int curr, bool visited[], bool& first) const {
        visited[curr] = true;
        if (!first) cout << " -> ";
        cout << curr << " (" << locations[curr] << ")";
        first = false;

        int nbrs[NUM_VERTICES];
        int nCnt = getSortedNeighbours(curr, nbrs);
        for (int i = 0; i < nCnt; i++) {
            int nxt = nbrs[i];
            if (!visited[nxt]) {
                dfsUtil(nxt, visited, first);
            }
        }
    }

    void dfs(int startV) const {
        bool visited[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;
        cout << "DFS from vertex " << startV << " (" << locations[startV] << "): ";
        bool first = true;
        dfsUtil(startV, visited, first);
        cout << "\n";
    }
};

struct HeapItem {
    double dist;
    int vertex;
};

class MinHeap {
private:
    static const int MAX_CAP = 128;
    HeapItem arr[MAX_CAP];
    int sz;

    bool comesBefore(const HeapItem& a, const HeapItem& b) const {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex;
    }

    void siftUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (comesBefore(arr[idx], arr[parent])) {
                HeapItem tmp = arr[idx];
                arr[idx] = arr[parent];
                arr[parent] = tmp;
                idx = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < sz && comesBefore(arr[left], arr[smallest])) {
                smallest = left;
            }
            if (right < sz && comesBefore(arr[right], arr[smallest])) {
                smallest = right;
            }
            if (smallest != idx) {
                HeapItem tmp = arr[idx];
                arr[idx] = arr[smallest];
                arr[smallest] = tmp;
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() : sz(0) {}
    bool isEmpty() const { return sz == 0; }

    bool insert(double d, int v) {
        if (sz >= MAX_CAP) return false;
        arr[sz].dist = d;
        arr[sz].vertex = v;
        siftUp(sz);
        sz++;
        return true;
    }

    bool extractMin(HeapItem& out) {
        if (sz <= 0) return false;
        out = arr[0];
        sz--;
        if (sz > 0) {
            arr[0] = arr[sz];
            siftDown(0);
        }
        return true;
    }

    void display() const {
        cout << "  Heap array [size=" << sz << "]: ";
        if (sz == 0) {
            cout << "[Empty]\n";
            return;
        }
        for (int i = 0; i < sz; i++) {
            cout << "(v=" << arr[i].vertex << ", d=" << arr[i].dist << ")";
            if (i + 1 < sz) cout << " ";
        }
        cout << "\n";
    }
};

void runPart3And4Demo() {
    cout << "\n--- PART 3 & 4: GRAPH, BFS, DFS & DIJKSTRA (MIN-HEAP) ---\n";
    WeightedGraph g;
    g.buildDefaultRoads();
    g.displayVertices();
    g.displayAdjacencyList();
    cout << "\n";
    g.bfs(START_VERTEX);
    g.dfs(START_VERTEX);

    const double INF = 1e18;
    double dist[NUM_VERTICES];
    int parent[NUM_VERTICES];
    for (int i = 0; i < NUM_VERTICES; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    MinHeap pq;
    dist[START_VERTEX] = 0.0;

    int heapOpCount = 0;
    cout << "\nDijkstra Execution (Start = " << START_VERTEX << ", Dest = " << DEST_VERTEX << "):\n";

    if (pq.insert(0.0, START_VERTEX)) {
        heapOpCount++;
        if (heapOpCount <= 5) {
            cout << "Heap Op #" << heapOpCount << ": insert(v=" << START_VERTEX << ", d=0)\n";
            pq.display();
        }
    }

    while (!pq.isEmpty()) {
        HeapItem top;
        if (!pq.extractMin(top)) break;
        heapOpCount++;
        if (heapOpCount <= 5) {
            cout << "Heap Op #" << heapOpCount << ": extractMin() -> (v=" << top.vertex << ", d=" << top.dist << ")\n";
            pq.display();
        }

        int u = top.vertex;
        if (top.dist > dist[u]) {
            continue; // Lazy deletion stale entry
        }

        AdjEdge* curr = g.getAdjList(u);
        while (curr != 0) {
            int v = curr->to;
            double nd = dist[u] + curr->weight;
            if (nd < dist[v]) {
                dist[v] = nd;
                parent[v] = u;
                if (pq.insert(nd, v)) {
                    heapOpCount++;
                    if (heapOpCount <= 5) {
                        cout << "Heap Op #" << heapOpCount << ": insert(v=" << v << ", d=" << nd << ")\n";
                        pq.display();
                    }
                }
            }
            curr = curr->next;
        }
    }

    cout << "\nShortest distances from vertex " << START_VERTEX << " (" << g.getLocation(START_VERTEX) << "):\n";
    for (int i = 0; i < NUM_VERTICES; i++) {
        cout << "  To [" << i << "] " << g.getLocation(i) << ": " << dist[i] << " km\n";
    }

    int path[NUM_VERTICES];
    int pLen = 0;
    for (int cur = DEST_VERTEX; cur != -1; cur = parent[cur]) {
        path[pLen++] = cur;
    }

    cout << "\nShortest path from " << START_VERTEX << " to " << DEST_VERTEX << ": ";
    for (int i = pLen - 1; i >= 0; i--) {
        cout << path[i] << " (" << g.getLocation(path[i]) << ")";
        if (i > 0) cout << " -> ";
    }
    cout << "\nTotal distance: " << dist[DEST_VERTEX] << " km\n";
}

// ---------------- PART 5: TOPOLOGICAL SORT (KAHN'S) & CYCLE DETECTION ----------------

void runKahnTopoSort(int n, const string courses[], int adjMat[6][6], bool testCycle) {
    int mat[6][6];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mat[i][j] = adjMat[i][j];
        }
    }

    // If testing cycle, add reverse edge B -> A for edge 2 -> 3 (DSA -> Algorithms)
    if (testCycle) {
        mat[3][2] = 1;
        cout << "\nAdded reverse edge: \"" << courses[3] << "\" -> \"" << courses[2] << "\"\n";
    }

    int indeg[6];
    for (int i = 0; i < n; i++) indeg[i] = 0;

    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (mat[u][v] != 0) {
                indeg[v]++;
            }
        }
    }

    int q[6];
    int front = 0, rear = 0;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) {
            q[rear++] = i;
        }
    }

    int topoOrder[6];
    int processed = 0;

    while (front < rear) {
        int u = q[front++];
        topoOrder[processed++] = u;

        for (int v = 0; v < n; v++) {
            if (mat[u][v] != 0) {
                indeg[v]--;
                if (indeg[v] == 0) {
                    q[rear++] = v;
                }
            }
        }
    }

    if (processed == n) {
        cout << "Valid Topological Order (" << processed << "/" << n << " courses):\n";
        for (int i = 0; i < processed; i++) {
            cout << "  " << (i + 1) << ". " << courses[topoOrder[i]] << "\n";
        }
    } else {
        cout << "CYCLE DETECTED! Only " << processed << " of " << n
             << " vertices processed; valid topological ordering does NOT exist.\n";
    }
}

void runPart5Demo() {
    cout << "\n--- PART 5: TOPOLOGICAL SORT (KAHN'S) & CYCLE DETECTION ---\n";
    const int N_COURSES = 6;
    string courses[N_COURSES] = {
        "Programming Fundamentals",
        "Object-Oriented Programming",
        "Data Structures",
        "Algorithms",
        "Database Systems",
        "Software Engineering"
    };

    int adjMat[6][6];
    for (int i = 0; i < N_COURSES; i++)
        for (int j = 0; j < N_COURSES; j++)
            adjMat[i][j] = 0;

    // 7 prerequisite edges (A -> B means A before B)
    adjMat[0][1] = 1; // PF -> OOP
    adjMat[0][4] = 1; // PF -> Databases
    adjMat[1][2] = 1; // OOP -> DSA
    adjMat[1][5] = 1; // OOP -> SE
    adjMat[2][3] = 1; // DSA -> Algorithms
    adjMat[2][4] = 1; // DSA -> Databases
    adjMat[4][5] = 1; // Databases -> SE

    cout << "\n1) DAG Topological Sort:\n";
    runKahnTopoSort(N_COURSES, courses, adjMat, false);

    cout << "\n2) Cycle Detection Test:\n";
    runKahnTopoSort(N_COURSES, courses, adjMat, true);
}

// ---------------- MENU ----------------

void printMenu() {
    cout << "\n==================== MENU ====================\n";
    cout << "1. Run All Parts (Part 1 to Part 5)\n";
    cout << "2. Part 1: Hash Table (Chaining & Linear Probing)\n";
    cout << "3. Part 2: Binary Search Tree (BST)\n";
    cout << "4. Part 3 & 4: Graph, BFS, DFS & Dijkstra\n";
    cout << "5. Part 5: Topological Sort & Cycle Detection\n";
    cout << "0. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    printBanner();

    int choice = -1;
    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting program. Good luck!\n";
            break;
        } else if (choice == 1) {
            runPart1Demo();
            runPart2Demo();
            runPart3And4Demo();
            runPart5Demo();
        } else if (choice == 2) {
            runPart1Demo();
        } else if (choice == 3) {
            runPart2Demo();
        } else if (choice == 4) {
            runPart3And4Demo();
        } else if (choice == 5) {
            runPart5Demo();
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
