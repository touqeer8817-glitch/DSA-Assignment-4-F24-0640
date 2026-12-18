
#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

// ==========================================
// ASSIGNMENT 4
// University/City Information and Navigation System
// Student: Muhammad Touqeer
// Roll No: F24-0640
// ==========================================

const int RR = 40;
const int M = 11;
const int N = 10;
const int V = 7;
const double INF = 999999;

string places[N] = {
    "Home of Muhammad Touqeer",
    "Pak-Austria Fachhochschule",
    "Mang Dam",
    "BHU Mang",
    "Government School Mang",
    "Jamia Masjid Mang",
    "Paragliding Place Mang",
    "Main Gate PAF-IAST",
    "Medical and Dental College Haripur",
    "Sino-Pak Centre for AI"
};

string locations[V] = {
    "Home of Muhammad Touqeer",
    "Pak-Austria Fachhochschule",
    "Mang Dam",
    "BHU Mang",
    "Government School Mang",
    "Jamia Masjid Mang",
    "Paragliding Place Mang"
};

void banner() {
    time_t now = time(0);
    tm *t = localtime(&now);

    cout << "\n========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "              ASSIGNMENT 4\n";
    cout << "Student: Muhammad Touqeer\n";
    cout << "Roll No: F24-0640\n";
    cout << "Date: " << 1900+t->tm_year << "-"
         << 1+t->tm_mon << "-" << t->tm_mday << "\n";
    cout << "Time: " << t->tm_hour << ":"
         << t->tm_min << ":" << t->tm_sec << "\n";
    cout << "========================================\n";
}

// ==========================================
// TASK 1: HASH TABLE - CHAINING
// ==========================================

struct HashNode {
    string key;
    HashNode *next;

    HashNode(string k) {
        key = k;
        next = NULL;
    }
};

HashNode *chain[M];

int asciiSum(string s) {
    int sum = 0;
    for (int i = 0; i < (int)s.length(); i++)
        sum += (unsigned char)s[i];
    return sum;
}

int hashFunction(string s) {
    return (asciiSum(s) + RR) % M;
}

void initChain() {
    for (int i = 0; i < M; i++)
        chain[i] = NULL;
}

void chainInsert(string key) {
    int index = hashFunction(key);

    HashNode *n = new HashNode(key);

    if (chain[index] == NULL) {
        chain[index] = n;
    } else {
        HashNode *p = chain[index];
        while (p->next != NULL)
            p = p->next;
        p->next = n;
    }

    cout << "Inserted: " << key
         << " | ASCII Sum: " << asciiSum(key)
         << " | Index: " << index << "\n";
}

bool chainSearch(string key) {
    int index = hashFunction(key);
    HashNode *p = chain[index];

    while (p != NULL) {
        if (p->key == key)
            return true;
        p = p->next;
    }
    return false;
}

bool chainDelete(string key) {
    int index = hashFunction(key);
    HashNode *p = chain[index];
    HashNode *prev = NULL;

    while (p != NULL) {
        if (p->key == key) {
            if (prev == NULL)
                chain[index] = p->next;
            else
                prev->next = p->next;

            delete p;
            return true;
        }

        prev = p;
        p = p->next;
    }
    return false;
}

void displayChain() {
    cout << "\nHASH TABLE - CHAINING\n";

    for (int i = 0; i < M; i++) {
        cout << "[" << i << "] ";

        HashNode *p = chain[i];

        if (p == NULL)
            cout << "EMPTY";

        while (p != NULL) {
            cout << p->key;
            if (p->next != NULL)
                cout << " -> ";
            p = p->next;
        }
        cout << "\n";
    }
}

void runChaining() {
    initChain();

    cout << "\n========== CHAINING ==========\n";
    cout << "Hash Table Size = " << M << "\n";
    cout << "Hash Function = (ASCII Sum + 40) % 11\n\n";

    for (int i = 0; i < N; i++)
        chainInsert(places[i]);

    displayChain();

    cout << "\nExisting Search: "
         << (chainSearch(places[0]) ? "FOUND" : "NOT FOUND");

    cout << "\nMissing Search: "
         << (chainSearch("Haripur Library") ? "FOUND" : "NOT FOUND");

    cout << "\nDelete " << places[3] << ": "
         << (chainDelete(places[3]) ? "DELETED" : "NOT FOUND");

    displayChain();

    cout << "\nLoad Factor after deletion = 9/11 = "
         << fixed << setprecision(2) << 9.0/11.0 << "\n";
}

// ==========================================
// TASK 1B: HASH TABLE - LINEAR PROBING
// ==========================================

string linearTable[M];
int linearState[M]; // 0=empty, 1=occupied, 2=deleted
int collisions = 0;

void initLinear() {
    for (int i = 0; i < M; i++) {
        linearTable[i] = "";
        linearState[i] = 0;
    }
    collisions = 0;
}

void linearInsert(string key) {
    int index = hashFunction(key);
    int original = index;
    int probes = 0;

    while (linearState[index] == 1) {
        collisions++;
        probes++;
        index = (index + 1) % M;

        if (probes >= M) {
            cout << "Hash Table is Full!\n";
            return;
        }
    }

    linearTable[index] = key;
    linearState[index] = 1;

    cout << "Inserted: " << key
         << " | Hash Index: " << original
         << " | Final Index: " << index
         << " | Probes: " << probes << "\n";
}

bool linearSearch(string key) {
    int index = hashFunction(key);

    for (int i = 0; i < M; i++) {
        int pos = (index + i) % M;

        if (linearState[pos] == 0)
            return false;

        if (linearState[pos] == 1 &&
            linearTable[pos] == key)
            return true;
    }

    return false;
}

bool linearDelete(string key) {
    int index = hashFunction(key);

    for (int i = 0; i < M; i++) {
        int pos = (index + i) % M;

        if (linearState[pos] == 0)
            return false;

        if (linearState[pos] == 1 &&
            linearTable[pos] == key) {
            linearState[pos] = 2;
            linearTable[pos] = "";
            return true;
        }
    }
    return false;
}

void displayLinear() {
    cout << "\nLINEAR PROBING TABLE\n";

    for (int i = 0; i < M; i++) {
        cout << "[" << i << "] ";

        if (linearState[i] == 0)
            cout << "EMPTY";
        else if (linearState[i] == 2)
            cout << "DELETED";
        else
            cout << linearTable[i];

        cout << "\n";
    }
}

void runLinear() {
    initLinear();

    cout << "\n========== LINEAR PROBING ==========\n";

    for (int i = 0; i < N; i++)
        linearInsert(places[i]);

    displayLinear();

    cout << "\nExisting Search: "
         << (linearSearch(places[0]) ? "FOUND" : "NOT FOUND");

    cout << "\nMissing Search: "
         << (linearSearch("Haripur Library") ? "FOUND" : "NOT FOUND");

    cout << "\nDelete " << places[3] << ": "
         << (linearDelete(places[3]) ? "DELETED" : "NOT FOUND");

    displayLinear();

    cout << "\nTotal Insertion Collisions = " << collisions;
    cout << "\nLoad Factor after deletion = 9/11 = "
         << fixed << setprecision(2) << 9.0/11.0 << "\n";
}

// ==========================================
// TASK 2: BINARY SEARCH TREE
// ==========================================

struct BSTNode {
    int key;
    BSTNode *left;
    BSTNode *right;

    BSTNode(int k) {
        key = k;
        left = right = NULL;
    }
};

BSTNode *root = NULL;

BSTNode *insertBST(BSTNode *node, int key) {
    if (node == NULL)
        return new BSTNode(key);

    if (key < node->key)
        node->left = insertBST(node->left, key);
    else if (key > node->key)
        node->right = insertBST(node->right, key);

    return node;
}

bool searchBST(BSTNode *node, int key) {
    if (node == NULL)
        return false;

    if (node->key == key)
        return true;

    if (key < node->key)
        return searchBST(node->left, key);

    return searchBST(node->right, key);
}

BSTNode *minimumNode(BSTNode *node) {
    while (node != NULL && node->left != NULL)
        node = node->left;
    return node;
}

BSTNode *deleteBST(BSTNode *node, int key) {
    if (node == NULL)
        return NULL;

    if (key < node->key)
        node->left = deleteBST(node->left, key);

    else if (key > node->key)
        node->right = deleteBST(node->right, key);

    else {
        if (node->left == NULL) {
            BSTNode *temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == NULL) {
            BSTNode *temp = node->left;
            delete node;
            return temp;
        }

        BSTNode *successor = minimumNode(node->right);
        node->key = successor->key;
        node->right = deleteBST(node->right, successor->key);
    }

    return node;
}

void inorder(BSTNode *n) {
    if (n == NULL) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

void preorder(BSTNode *n) {
    if (n == NULL) return;
    cout << n->key << " ";
    preorder(n->left);
    preorder(n->right);
}

void postorder(BSTNode *n) {
    if (n == NULL) return;
    postorder(n->left);
    postorder(n->right);
    cout << n->key << " ";
}

int heightBST(BSTNode *n) {
    if (n == NULL) return -1;

    int l = heightBST(n->left);
    int r = heightBST(n->right);

    return 1 + (l > r ? l : r);
}

void printBST(BSTNode *n, int space = 0) {
    if (n == NULL) return;

    space += 6;
    printBST(n->right, space);

    cout << "\n";
    for (int i = 6; i < space; i++)
        cout << " ";

    cout << n->key << "\n";

    printBST(n->left, space);
}

void runBST() {
    root = NULL;
    int keys[10];

    cout << "\n========== BINARY SEARCH TREE ==========\n";
    cout << "Generated Keys:\n";

    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13*i) % 100;
        cout << keys[i] << " ";
        root = insertBST(root, keys[i]);
    }

    cout << "\n\nBST Structure (sideways):\n";
    printBST(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    BSTNode *mn = minimumNode(root);
    BSTNode *mx = root;

    while (mx->right != NULL)
        mx = mx->right;

    cout << "\nMinimum = " << mn->key;
    cout << "\nMaximum = " << mx->key;
    cout << "\nHeight in edges = " << heightBST(root);

    cout << "\nSearch 57: "
         << (searchBST(root, 57) ? "FOUND" : "NOT FOUND");

    cout << "\nDeleting Root Key 40\n";

    BSTNode *successor = minimumNode(root->right);
    cout << "Inorder Successor = " << successor->key << "\n";

    root = deleteBST(root, 40);

    cout << "\nUpdated BST:\n";
    printBST(root);

    cout << "\nUpdated Inorder: ";
    inorder(root);
    cout << "\n";
}

// ==========================================
// TASK 3: GRAPH - ADJACENCY LIST
// ==========================================

struct Edge {
    int to;
    double weight;
    Edge *next;

    Edge(int v, double w) {
        to = v;
        weight = w;
        next = NULL;
    }
};

Edge *graph[V];

void initGraph() {
    for (int i = 0; i < V; i++)
        graph[i] = NULL;
}

void addDirected(int u, int v, double w) {
    Edge *e = new Edge(v, w);
    e->next = graph[u];
    graph[u] = e;
}

void addRoad(int u, int v, double w) {
    addDirected(u, v, w);
    addDirected(v, u, w);
}

// TEMPORARY TEST WEIGHTS.
// Replace these with verified Google Maps driving distances.

void buildGraph() {
    initGraph();

    addRoad(0, 1, 3);
    addRoad(0, 2, 4);
    addRoad(0, 3, 2);
    addRoad(1, 2, 5);
    addRoad(1, 4, 6);
    addRoad(1, 5, 4);
    addRoad(2, 3, 3);
    addRoad(2, 6, 7);
    addRoad(3, 4, 5);
    addRoad(5, 6, 6);
}

void displayGraph() {
    cout << "\n========== GRAPH LOCATIONS ==========\n";

    for (int i = 0; i < V; i++)
        cout << "Vertex " << i << " = " << locations[i] << "\n";

    cout << "\nADJACENCY LIST:\n";

    for (int i = 0; i < V; i++) {
        cout << i << " : ";

        Edge *p = graph[i];

        while (p != NULL) {
            cout << p->to << "(" << p->weight << " km) -> ";
            p = p->next;
        }

        cout << "NULL\n";
    }
}

// Alphabetical neighbor order

void getSortedNeighbors(int u, int a[], int &count) {
    count = 0;

    Edge *p = graph[u];

    while (p != NULL) {
        a[count++] = p->to;
        p = p->next;
    }

    for (int i = 0; i < count-1; i++) {
        for (int j = 0; j < count-i-1; j++) {
            if (locations[a[j]] > locations[a[j+1]]) {
                int temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
            }
        }
    }
}

// ==========================================
// BFS
// ==========================================

void BFS(int start) {
    bool visited[V] = {false};

    int queue[100];
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = true;

    cout << "\nBFS Traversal from Vertex " << start << ":\n";

    while (front < rear) {
        int u = queue[front++];

        cout << u << " (" << locations[u] << ")\n";

        int neighbors[V], count;
        getSortedNeighbors(u, neighbors, count);

        for (int i = 0; i < count; i++) {
            int v = neighbors[i];

            if (!visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
}

// ==========================================
// DFS
// ==========================================

void DFSvisit(int u, bool visited[]) {
    visited[u] = true;

    cout << u << " (" << locations[u] << ")\n";

    int neighbors[V], count;
    getSortedNeighbors(u, neighbors, count);

    for (int i = 0; i < count; i++) {
        int v = neighbors[i];

        if (!visited[v])
            DFSvisit(v, visited);
    }
}

void DFS(int start) {
    bool visited[V] = {false};

    cout << "\nDFS Traversal from Vertex " << start << ":\n";

    DFSvisit(start, visited);
}

// ==========================================
// TASK 4: OWN BINARY MIN HEAP
// AND DIJKSTRA'S ALGORITHM
// ==========================================

struct HeapItem {
    double distance;
    int vertex;
};

class MinHeap {
    HeapItem a[300];
    int size;

    bool smaller(HeapItem x, HeapItem y) {
        if (x.distance != y.distance)
            return x.distance < y.distance;

        return x.vertex < y.vertex;
    }

    void swapItems(int i, int j) {
        HeapItem temp = a[i];
        a[i] = a[j];
        a[j] = temp;
    }

public:
    MinHeap() {
        size = 0;
    }

    bool empty() {
        return size == 0;
    }

    void show(string message) {
        cout << message << " Heap: ";

        if (size == 0)
            cout << "EMPTY";

        for (int i = 0; i < size; i++)
            cout << "(" << a[i].vertex << ","
                 << a[i].distance << ") ";

        cout << "\n";
    }

    void insert(double d, int v, bool display) {
        a[size].distance = d;
        a[size].vertex = v;

        int i = size;
        size++;

        while (i > 0) {
            int parent = (i-1)/2;

            if (smaller(a[i], a[parent])) {
                swapItems(i, parent);
                i = parent;
            } else {
                break;
            }
        }

        if (display)
            show("After INSERT");
    }

    HeapItem extractMin(bool display) {
        HeapItem result = a[0];

        a[0] = a[size-1];
        size--;

        int i = 0;

        while (true) {
            int left = 2*i+1;
            int right = 2*i+2;
            int smallest = i;

            if (left < size &&
                smaller(a[left], a[smallest]))
                smallest = left;

            if (right < size &&
                smaller(a[right], a[smallest]))
                smallest = right;

            if (smallest != i) {
                swapItems(i, smallest);
                i = smallest;
            } else {
                break;
            }
        }

        if (display)
            show("After EXTRACT-MIN");

        return result;
    }
};

void Dijkstra() {
    double dist[V];
    int previous[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        previous[i] = -1;
    }

    int start = RR % 7;
    int destination = (RR+3) % 7;

    cout << "\n========== DIJKSTRA ==========\n";
    cout << "Start Vertex = " << start;
    cout << "\nDestination Vertex = " << destination << "\n";

    MinHeap heap;

    dist[start] = 0;

    int operations = 0;

    heap.insert(0, start, operations < 5);
    operations++;

    while (!heap.empty()) {
        HeapItem current =
            heap.extractMin(operations < 5);

        operations++;

        int u = current.vertex;

        // Ignore outdated heap entries (lazy insertion)
        if (current.distance > dist[u])
            continue;

        Edge *p = graph[u];

        while (p != NULL) {
            int v = p->to;

            double newDistance =
                dist[u] + p->weight;

            if (newDistance < dist[v]) {
                dist[v] = newDistance;
                previous[v] = u;

                heap.insert(
                    newDistance,
                    v,
                    operations < 5
                );

                operations++;
            }

            p = p->next;
        }
    }

    cout << "\nSHORTEST DISTANCES:\n";

    for (int i = 0; i < V; i++) {
        cout << i << " " << locations[i] << " = ";

        if (dist[i] >= INF)
            cout << "UNREACHABLE\n";
        else
            cout << dist[i] << " km\n";
    }

    cout << "\nShortest Path to Destination:\n";

    int path[V];
    int count = 0;
    int current = destination;

    while (current != -1 && count < V) {
        path[count++] = current;
        current = previous[current];
    }

    for (int i = count-1; i >= 0; i--) {
        cout << path[i];

        if (i > 0)
            cout << " -> ";
    }

    cout << "\nTotal Distance = "
         << dist[destination] << " km\n";

    cout << "NOTE: Road weights are temporary test values.\n";
}

// ==========================================
// TASK 5: TOPOLOGICAL SORTING
// KAHN'S ALGORITHM AND CYCLE DETECTION
// ==========================================

const int C = 6;

string courses[C] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

int dependency[C][C];

void addDependency(int u, int v) {
    dependency[u][v] = 1;
}

bool topologicalSort() {
    int indegree[C] = {0};

    for (int i = 0; i < C; i++) {
        for (int j = 0; j < C; j++) {
            if (dependency[i][j])
                indegree[j]++;
        }
    }

    cout << "\nIndegree Values:\n";

    for (int i = 0; i < C; i++)
        cout << courses[i] << " = "
             << indegree[i] << "\n";

    int queue[100];
    int front = 0, rear = 0;

    for (int i = 0; i < C; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    int processed = 0;

    cout << "\nTopological Order:\n";

    while (front < rear) {
        int u = queue[front++];

        cout << courses[u] << " -> ";

        processed++;

        for (int v = 0; v < C; v++) {
            if (dependency[u][v]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    queue[rear++] = v;
            }
        }
    }

    cout << "END\n";

    cout << "Processed Vertices = "
         << processed << "/" << C << "\n";

    if (processed == C) {
        cout << "No Cycle Detected. Valid Topological Order Exists.\n";
        return true;
    }

    cout << "CYCLE DETECTED. No Valid Topological Order Exists.\n";
    return false;
}

void runTopological() {
    for (int i = 0; i < C; i++)
        for (int j = 0; j < C; j++)
            dependency[i][j] = 0;

    // Directed Acyclic Graph

    addDependency(0,1);
    addDependency(0,2);
    addDependency(1,3);
    addDependency(2,3);
    addDependency(2,4);
    addDependency(3,5);
    addDependency(4,5);

    cout << "\n========== TOPOLOGICAL SORT ==========\n";

    cout << "\nInitial DAG:\n";

    for (int i = 0; i < C; i++)
        for (int j = 0; j < C; j++)
            if (dependency[i][j])
                cout << courses[i] << " -> "
                     << courses[j] << "\n";

    topologicalSort();

    cout << "\nAdding Reverse Edge to Create Cycle:\n";

    cout << courses[1] << " -> "
         << courses[0] << "\n";

    addDependency(1,0);

    topologicalSort();
}

// ==========================================
// MAIN MENU
// ==========================================

int main() {
    banner();

    int choice;

    do {
        cout << "\n============== MAIN MENU ==============\n";
        cout << "1. Run Complete Assignment 4\n";
        cout << "2. Hash Table - Chaining and Linear Probing\n";
        cout << "3. Binary Search Tree\n";
        cout << "4. Graph, BFS and DFS\n";
        cout << "5. Dijkstra Shortest Path\n";
        cout << "6. Topological Sort and Cycle Detection\n";
        cout << "0. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                runChaining();
                runLinear();
                runBST();

                buildGraph();
                displayGraph();

                BFS(RR % 7);
                DFS(RR % 7);

                Dijkstra();
                runTopological();
                break;

            case 2:
                runChaining();
                runLinear();
                break;

            case 3:
                runBST();
                break;

            case 4:
                buildGraph();
                displayGraph();
                BFS(RR % 7);
                DFS(RR % 7);
                break;

            case 5:
                buildGraph();
                Dijkstra();
                break;

            case 6:
                runTopological();
                break;

            case 0:
                cout << "Program Terminated.\n";
                break;

            default:
                cout << "Invalid Choice. Try Again.\n";
        }

    } while (choice != 0);

    return 0;
}
