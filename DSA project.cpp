#include <iostream>
#include <string>
#include <iomanip>
#include<fstream>
#include<sstream>
using namespace std;

// ============================================================================
// CONSTANTS (NO STL CONTAINERS USED ANYWHERE IN THIS PROJECT)
// ============================================================================
const int MAX_STOPS = 20;
const int INF = 999999;
const int HASH_TABLE_SIZE = 11; // Prime number for better hashing
const int MAX_HEAP_SIZE = 50;
const int MAX_DEQUE_SIZE = 30;
const string DATA_FILE="metro_data.txt";

// ============================================================================
// MODULE 1: AUXILIARY DATA STRUCTURES (DEQUE + DYNAMIC STACK FOR HISTORY)
// ============================================================================

// 1A. Circular Array-Based Deque for Real-Time Stop Additions (Front & Rear)
class RealTimeStopDeque {
private:
    string items[MAX_DEQUE_SIZE];
    int frontIdx;
    int rearIdx;
    int count;

public:
    RealTimeStopDeque() {
        frontIdx = -1;
        rearIdx = 0;
        count = 0;
    }

    bool isFull() { return count == MAX_DEQUE_SIZE; }
    bool isEmpty() { return count == 0; }
    void insertFront(const string& stopName) {
        if (isFull()) {
            cout << "[Deque Full] Cannot insert at front.\n";
            return;
        }
        if (frontIdx == -1) {
            frontIdx = 0;
            rearIdx = 0;
        } else if (frontIdx == 0) {
            frontIdx = MAX_DEQUE_SIZE - 1;
        } else {
            frontIdx--;
        }
        items[frontIdx] = stopName;
        count++;
    }
    void clear() {
    frontIdx = -1;
    rearIdx = 0;
    count = 0;
}

int getCount() { return count; }

string getAt(int logicalIndex) {
    if (logicalIndex < 0 || logicalIndex >= count) return "";
    int actual = (frontIdx + logicalIndex) % MAX_DEQUE_SIZE;
    return items[actual];
}

void saveToFile(ofstream& out) {
    out << "DEQUE " << count << "\n";
    for (int i = 0; i < count; i++) {
        out << getAt(i) << "\n";
    }
}
    void insertRear(const string& stopName) {
        if (isFull()) {
            cout << "[Deque Full] Cannot insert at rear.\n";
            return;
        }
        if (frontIdx == -1) {
            frontIdx = 0;
            rearIdx = 0;
        } else if (rearIdx == MAX_DEQUE_SIZE - 1) {
            rearIdx = 0;
        } else {
            rearIdx++;
        }
        items[rearIdx] = stopName;
        count++;
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "[Deque Empty] Nothing to remove from front.\n";
            return;
        }
        cout << "Removed from Front: " << items[frontIdx] << "\n";
        if (frontIdx == rearIdx) {
            frontIdx = -1;
            rearIdx = -1;
        } else if (frontIdx == MAX_DEQUE_SIZE - 1) {
            frontIdx = 0;
        } else {
            frontIdx++;
        }
        count--;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "[Deque Empty] Nothing to remove from rear.\n";
            return;
        }
        cout << "Removed from Rear: " << items[rearIdx] << "\n";
        if (frontIdx == rearIdx) {
            frontIdx = -1;
            rearIdx = -1;
        } else if (rearIdx == 0) {
            rearIdx = MAX_DEQUE_SIZE - 1;
        } else {
            rearIdx--;
        }
        count--;
    }

    void display() {
        if (isEmpty()) {
            cout << "Real-Time Stop Deque is empty.\n";
            return;
        }
        cout << "Real-Time Stop Deque (Front -> Rear): ";
        int i = frontIdx;
        for (int c = 0; c < count; c++) {
            cout << "[" << items[i] << "]";
            if (c < count - 1) cout << " <-> ";
            i = (i + 1) % MAX_DEQUE_SIZE;
        }
        cout << "\n";
    }
};

// 1B. Dynamic Linked-List Stack for Action History / Audit Log
struct HistoryNode {
    string actionLog;
    HistoryNode* next;
    HistoryNode(const string& log) : actionLog(log), next(nullptr) {}
};

class ActionHistoryStack {
private:
    HistoryNode* topNode;

public:
    ActionHistoryStack() : topNode(nullptr) {}

    void push(const string& log) {
        HistoryNode* node = new HistoryNode(log);
        node->next = topNode;
        topNode = node;
    }

    void pop() {
        if (!topNode) {
            cout << "History stack is empty.\n";
            return;
        }
        HistoryNode* temp = topNode;
        cout << "Undid / Removed Last Log: " << temp->actionLog << "\n";
        topNode = topNode->next;
        delete temp;
    }

    void display() {
        if (!topNode) {
            cout << "No recent actions recorded.\n";
            return;
        }
        cout << "\n--- Recent System Activity (Stack Top -> Bottom) ---\n";
        HistoryNode* curr = topNode;
        int step = 1;
        while (curr) {
            cout << step++ << ". " << curr->actionLog << "\n";
            curr = curr->next;
        }
    }

    ~ActionHistoryStack() {
        while (topNode) {
            HistoryNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

// ============================================================================
// MODULE 2: HASH TABLE WITH SEPARATE CHAINING (SMART CARD ID -> BALANCE)
// ============================================================================
struct CardNode {
    int cardId;
    string commuterName;
    double balance;
    CardNode* next;

    CardNode(int id, const string& name, double bal)
        : cardId(id), commuterName(name), balance(bal), next(nullptr) {}
};

class SmartCardHashTable {
private:
    CardNode* table[HASH_TABLE_SIZE];

    // Custom Polynomial/Modulo Hash Function
    int hashFunction(int cardId) {
        int hashVal = (cardId * 31 + 7) % HASH_TABLE_SIZE;
        return (hashVal < 0) ? -hashVal : hashVal;
    }

public:
    SmartCardHashTable() {
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }
    void clearAll() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        CardNode* curr = table[i];
        while (curr) {
            CardNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        table[i] = nullptr;
    }
}

int countCards() {
    int total = 0;
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        CardNode* curr = table[i];
        while (curr) {
            total++;
            curr = curr->next;
        }
    }
    return total;
}

void saveToFile(ofstream& out) {
    out << "CARDS " << countCards() << "\n";
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        CardNode* curr = table[i];
        while (curr) {
            out << curr->cardId << "|" << curr->commuterName << "|" << curr->balance << "\n";
            curr = curr->next;
        }
    }
}
    void insertCard(int cardId, const string& name, double balance, bool silent = false) {
        int index = hashFunction(cardId);
        CardNode* curr = table[index];

        while (curr != nullptr) {
            if (curr->cardId == cardId) {
                curr->commuterName = name;
                curr->balance = balance;
                if (!silent)
                    cout << "Updated Card #" << cardId << " (" << name << ") -> Balance: Rs. " << balance << "\n";
                return;
            }
            curr = curr->next;
        }

        CardNode* newNode = new CardNode(cardId, name, balance);
        newNode->next = table[index];
        table[index] = newNode;

        if (!silent)
            cout << "Inserted Card #" << cardId << " at Bucket [" << index << "] -> Balance: Rs. " << balance << "\n";
    }

    void searchCard(int cardId) {
        int index = hashFunction(cardId);
        CardNode* curr = table[index];

        while (curr != nullptr) {
            if (curr->cardId == cardId) {
                cout << "FOUND in Bucket [" << index << "] -> Card ID: " << curr->cardId
                     << " | Commuter: " << curr->commuterName
                     << " | Balance: Rs. " << curr->balance << "\n";
                return;
            }
            curr = curr->next;
        }
        cout << "Card ID " << cardId << " not found in system.\n";
    }
    void deleteCard(int cardId) {
        int index = hashFunction(cardId);
        CardNode* curr = table[index];
        CardNode* prev = nullptr;

        while (curr != nullptr) {
            if (curr->cardId == cardId) {
                if (prev == nullptr) {
                    table[index] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                cout << "Deleted Card ID " << cardId << " from Bucket [" << index << "].\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Card ID " << cardId << " not found to delete.\n";
    }

    void displayTable() {
        cout << "\n================ SMART CARD HASH TABLE ================\n";
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            cout << "Bucket [" << setw(2) << i << "]: ";
            CardNode* curr = table[i];
            if (!curr) {
                cout << "NULL";
            }
            while (curr) {
                cout << "[ID:" << curr->cardId << " | " << curr->commuterName << " | Rs." << curr->balance << "]";
                if (curr->next) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
        cout << "=======================================================\n";
    }

    ~SmartCardHashTable() {
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            CardNode* curr = table[i];
            while (curr) {
                CardNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }
};

// ============================================================================
// MODULE 3: PRIORITY QUEUE - BINARY MAX-HEAP (OVERCROWDED STOP PRIORITY)
// ============================================================================
struct StopPriorityRequest {
    int stopId;
    string stopName;
    int waitingPassengers;
    int urgencyScore; // Higher value = higher priority
};

class OvercrowdedStopHeap {
private:
    StopPriorityRequest heap[MAX_HEAP_SIZE];
    int size;

    void swapNodes(StopPriorityRequest& a, StopPriorityRequest& b) {
        StopPriorityRequest temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (heap[idx].urgencyScore > heap[parent].urgencyScore) {
                swapNodes(heap[idx], heap[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int largest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < size && heap[left].urgencyScore > heap[largest].urgencyScore)
                largest = left;
            if (right < size && heap[right].urgencyScore > heap[largest].urgencyScore)
                largest = right;

            if (largest != idx) {
                swapNodes(heap[idx], heap[largest]);
                idx = largest;
            } else {
                break;
            }
        }
    }

public:
    OvercrowdedStopHeap() : size(0) {}
    
    void clear() {
    size = 0;
}

    void saveToFile(ofstream& out) {
    out << "HEAP " << size << "\n";
    for (int i = 0; i < size; i++) {
        out << heap[i].stopId << "|" << heap[i].stopName << "|"
            << heap[i].waitingPassengers << "|" << heap[i].urgencyScore << "\n";
    }
}
    void enqueue(int stopId, const string& stopName, int passengers, int urgency, bool silent = false) {
        if (size >= MAX_HEAP_SIZE) {
            cout << "Priority Queue is full!\n";
            return;
        }
        heap[size] = {stopId, stopName, passengers, urgency};
        heapifyUp(size);
        size++;

        if (!silent) {
            cout << "Enqueued Stop Request: " << stopName << " (Passengers: " << passengers
                 << ", Urgency: " << urgency << ")\n";
        }
    }

    void dequeueHighestPriority() {
        if (size == 0) {
            cout << "No pending overcrowded stop requests.\n";
            return;
        }
        StopPriorityRequest top = heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0) heapifyDown(0);

        cout << "\n>>> DISPATCHING EXPRESS FEEDER BUS <<<\n";
        cout << "Stop ID: " << top.stopId << " | Name: " << top.stopName
             << " | Waiting Passengers: " << top.waitingPassengers
             << " | Urgency Score: " << top.urgencyScore << "\n";
    }

    void displayHeap() {
        if (size == 0) {
            cout << "Priority Queue is empty.\n";
            return;
        }
        cout << "\n--- Peak-Hour Overcrowded Stop Max-Heap (Array Order) ---\n";
        for (int i = 0; i < size; i++) {
            cout << "[" << i << "] Stop: " << setw(22) << left << heap[i].stopName
                 << " | Passengers: " << setw(4) << heap[i].waitingPassengers
                 << " | Urgency: " << heap[i].urgencyScore << "\n";
        }
    }
};

// ============================================================================
// MODULE 4 & 5: WEIGHTED GRAPH, DFS/BFS, DIJKSTRA SHORTEST PATH & PRIM'S MST
// ============================================================================
class MetroGraph {
private:
    string stopNames[MAX_STOPS];
    bool active[MAX_STOPS];
    int adjMatrix[MAX_STOPS][MAX_STOPS]; // Edge weight = Travel time in minutes
    int stopCount;

    void dfsHelper(int u, bool visited[]) {
        visited[u] = true;
        cout << "[" << u << ": " << stopNames[u] << "] ";
        for (int v = 0; v < stopCount; v++) {
            if (active[v] && adjMatrix[u][v] != INF && !visited[v]) {
                dfsHelper(v, visited);
            }
        }
    }

    void printPathRecursive(int parent[], int j) {
        if (parent[j] == -1) {
            cout << stopNames[j];
            return;
        }
        printPathRecursive(parent, parent[j]);
        cout << " -> " << stopNames[j];
    }

public:
    MetroGraph() {
        stopCount = 0;
        for (int i = 0; i < MAX_STOPS; i++) {
            active[i] = false;
            for (int j = 0; j < MAX_STOPS; j++) {
                adjMatrix[i][j] = (i == j) ? 0 : INF;
            }
        }
    }
    void clear() {
    stopCount = 0;
    for (int i = 0; i < MAX_STOPS; i++) {
        active[i] = false;
        stopNames[i] = "";
        for (int j = 0; j < MAX_STOPS; j++) {
            adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void setStopCount(int cnt) { stopCount = cnt; }

void restoreStopSlot(int id, bool isActive, const string& name) {
    if (id >= 0 && id < MAX_STOPS) {
        stopNames[id] = name;
        active[id] = isActive;
        if (id + 1 > stopCount) stopCount = id + 1;
    }
}

void setMatrixEntry(int i, int j, int val) {
    if (i >= 0 && i < MAX_STOPS && j >= 0 && j < MAX_STOPS) {
        adjMatrix[i][j] = val;
    }
}

void saveToFile(ofstream& out) {
    out << "STOPS " << stopCount << "\n";
    for (int i = 0; i < stopCount; i++) {
        out << i << "|" << (active[i] ? 1 : 0) << "|" << stopNames[i] << "\n";
    }
    out << "MATRIX " << stopCount << "\n";
    for (int i = 0; i < stopCount; i++) {
        for (int j = 0; j < stopCount; j++) {
            out << adjMatrix[i][j] << (j == stopCount - 1 ? "" : " ");
        }
        out << "\n";
    }
}
    int addStop(const string& name, bool silent = false) {
        if (stopCount >= MAX_STOPS) {
            cout << "Maximum station limit reached.\n";
            return -1;
        }
        int id = stopCount++;
        stopNames[id] = name;
        active[id] = true;
        for (int i = 0; i < stopCount; i++) {
            adjMatrix[id][i] = (id == i) ? 0 : INF;
            adjMatrix[i][id] = (id == i) ? 0 : INF;
        }
        if (!silent)
            cout << "Added Station [" << id << "]: " << name << "\n";
        return id;
    }

    void deleteStop(int id) {
        if (id < 0 || id >= stopCount || !active[id]) {
            cout << "Invalid or already deleted Station ID.\n";
            return;
        }
        active[id] = false;
        for (int i = 0; i < stopCount; i++) {
            adjMatrix[id][i] = INF;
            adjMatrix[i][id] = INF;
        }
        cout << "Deleted Station [" << id << "]: " << stopNames[id] << "\n";
    }

    void addRoute(int u, int v, int travelMinutes, bool bidirectional = true, bool silent = false) {
        if (u < 0 || u >= stopCount || v < 0 || v >= stopCount || !active[u] || !active[v]) {
            cout << "Invalid station IDs.\n";
            return;
        }
        adjMatrix[u][v] = travelMinutes;
        if (bidirectional) {
            adjMatrix[v][u] = travelMinutes;
        }
        if (!silent) {
            cout << "Route added: " << stopNames[u] << (bidirectional ? " <-> " : " -> ")
                 << stopNames[v] << " (" << travelMinutes << " mins)\n";
        }
    }

    void deleteRoute(int u, int v, bool bidirectional = true) {
        if (u < 0 || u >= stopCount || v < 0 || v >= stopCount) {
            cout << "Invalid station IDs.\n";
            return;
        }
        adjMatrix[u][v] = INF;
        if (bidirectional) adjMatrix[v][u] = INF;
        cout << "Route removed between " << stopNames[u] << " and " << stopNames[v] << ".\n";
    }

    void displayStopsAndMatrix() {
        cout << "\n--- Active Metro & Feeder Stops ---\n";
        for (int i = 0; i < stopCount; i++) {
            if (active[i]) {
                cout << "  [" << i << "] " << stopNames[i] << "\n";
            }
        }

        cout << "\n--- Adjacency Matrix (Travel Time in Mins, '-' = No Direct Route) ---\n     ";
        for (int j = 0; j < stopCount; j++) {
            if (active[j]) cout << setw(5) << j;
        }
        cout << "\n";

        for (int i = 0; i < stopCount; i++) {
            if (!active[i]) continue;
            cout << setw(4) << i << " ";
            for (int j = 0; j < stopCount; j++) {
                if (!active[j]) continue;
                if (adjMatrix[i][j] == INF)
                    cout << setw(5) << "-";
                else
                    cout << setw(5) << adjMatrix[i][j];
            }
            cout << "\n";
        }
    }

    // Recursive DFS Traversal
    void runDFS(int startId) {
        if (startId < 0 || startId >= stopCount || !active[startId]) {
            cout << "Invalid starting station.\n";
            return;
        }
        bool visited[MAX_STOPS] = {false};
        cout << "\nRecursive DFS Reachability from " << stopNames[startId] << ":\n  ";
        dfsHelper(startId, visited);
        cout << "\n";
    }

    // Manual Queue-Based BFS Traversal
    void runBFS(int startId) {
        if (startId < 0 || startId >= stopCount || !active[startId]) {
            cout << "Invalid starting station.\n";
            return;
        }
        bool visited[MAX_STOPS] = {false};
        int queueArr[MAX_STOPS];
        int front = 0, rear = 0;

        visited[startId] = true;
        queueArr[rear++] = startId;

        cout << "\nBFS Level-Order Reachability from " << stopNames[startId] << ":\n  ";
        while (front < rear) {
            int u = queueArr[front++];
            cout << "[" << u << ": " << stopNames[u] << "] ";

            for (int v = 0; v < stopCount; v++) {
                if (active[v] && adjMatrix[u][v] != INF && !visited[v]) {
                    visited[v] = true;
                    queueArr[rear++] = v;
                }
            }
        }
        cout << "\n";
    }

    // Dijkstra's Shortest Path Algorithm
    void dijkstraShortestPath(int src, int dest) {
        if (src < 0 || src >= stopCount || dest < 0 || dest >= stopCount || !active[src] || !active[dest]) {
            cout << "Invalid source or destination station.\n";
            return;
        }

        int dist[MAX_STOPS];
        bool visited[MAX_STOPS];
        int parent[MAX_STOPS];

        for (int i = 0; i < stopCount; i++) {
            dist[i] = INF;
            visited[i] = false;
            parent[i] = -1;
        }
        dist[src] = 0;

        for (int count = 0; count < stopCount - 1; count++) {
            int minDist = INF, u = -1;
            for (int i = 0; i < stopCount; i++) {
                if (active[i] && !visited[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }
            if (u == -1) break;
            visited[u] = true;

            for (int v = 0; v < stopCount; v++) {
                if (active[v] && !visited[v] && adjMatrix[u][v] != INF &&
                    dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];
                    parent[v] = u;
                }
            }
        }

        cout << "\n--- Shortest Route Result (Dijkstra) ---\n";
        if (dist[dest] == INF) {
            cout << "No route exists from " << stopNames[src] << " to " << stopNames[dest] << ".\n";
        } else {
            cout << "From: " << stopNames[src] << " -> To: " << stopNames[dest] << "\n";
            cout << "Shortest Path : ";
            printPathRecursive(parent, dest);
            cout << "\nTotal Time    : " << dist[dest] << " minutes\n";
        }
    }

    // Prim's Algorithm for Minimum Spanning Tree (Minimum Feeder Coverage Network)
    void primMST() {
        int startNode = -1;
        int activeCount = 0;
        for (int i = 0; i < stopCount; i++) {
            if (active[i]) {
                if (startNode == -1) startNode = i;
                activeCount++;
            }
        }
        if (activeCount == 0) {
            cout << "Graph has no active stations.\n";
            return;
        }

        int key[MAX_STOPS];
        int parent[MAX_STOPS];
        bool inMST[MAX_STOPS];

        for (int i = 0; i < stopCount; i++) {
            key[i] = INF;
            parent[i] = -1;
            inMST[i] = false;
        }
        key[startNode] = 0;

        for (int count = 0; count < activeCount - 1; count++) {
            int minKey = INF, u = -1;
            for (int v = 0; v < stopCount; v++) {
                if (active[v] && !inMST[v] && key[v] < minKey) {
                    minKey = key[v];
                    u = v;
                }
            }
            if (u == -1) break;
            inMST[u] = true;

            for (int v = 0; v < stopCount; v++) {
                if (active[v] && !inMST[v] && adjMatrix[u][v] != INF && adjMatrix[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = adjMatrix[u][v];
                }
            }
        }

        cout << "\n--- Minimum Feeder Coverage Network (Prim's MST) ---\n";
        int totalCost = 0;
        int edgesIncluded = 0;
        for (int i = 0; i < stopCount; i++) {
            if (active[i] && i != startNode && parent[i] != -1) {
                cout << "  " << stopNames[parent[i]] << " -> " << stopNames[i]
                     << " : " << adjMatrix[parent[i]][i] << " mins\n";
                totalCost += adjMatrix[parent[i]][i];
                edgesIncluded++;
            }
        }
        if (edgesIncluded < activeCount - 1) {
            cout << "[Note] Graph is disconnected; MST spans connected component only.\n";
        }
        cout << "Total Minimum Network Cost/Time: " << totalCost << " minutes\n";
    }
};
void saveAllData(MetroGraph& graph, SmartCardHashTable& cards,
                 OvercrowdedStopHeap& pq, RealTimeStopDeque& stopDeque) {
    ofstream out(DATA_FILE.c_str());
    if (!out.is_open()) return;

    graph.saveToFile(out);
    cards.saveToFile(out);
    pq.saveToFile(out);
    stopDeque.saveToFile(out);

    out.close();
}

bool loadAllData(MetroGraph& graph, SmartCardHashTable& cards,
                 OvercrowdedStopHeap& pq, RealTimeStopDeque& stopDeque,
                 ActionHistoryStack& history) {
    ifstream in(DATA_FILE.c_str());
    if (!in.is_open()) return false;

    graph.clear();
    cards.clearAll();
    pq.clear();
    stopDeque.clear();

    string section;
    int count = 0;

    if (!(in >> section >> count) || section != "STOPS") { in.close(); return false; }
    in.ignore();
    graph.setStopCount(count);
    for (int i = 0; i < count; i++) {
        string line;
        getline(in, line);
        size_t p1 = line.find('|'), p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;
        graph.restoreStopSlot(stoi(line.substr(0, p1)), stoi(line.substr(p1 + 1, p2 - p1 - 1)) == 1, line.substr(p2 + 1));
    }

    int matSize = 0;
    if (!(in >> section >> matSize) || section != "MATRIX") { in.close(); return false; }
    for (int i = 0; i < matSize; i++) {
        for (int j = 0; j < matSize; j++) {
            int val;
            in >> val;
            graph.setMatrixEntry(i, j, val);
        }
    }

    int cardCount = 0;
    if (!(in >> section >> cardCount) || section != "CARDS") { in.close(); return false; }
    in.ignore();
    for (int i = 0; i < cardCount; i++) {
        string line;
        getline(in, line);
        size_t p1 = line.find('|'), p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;
        cards.insertCard(stoi(line.substr(0, p1)), line.substr(p1 + 1, p2 - p1 - 1), stod(line.substr(p2 + 1)), true);
    }

    int heapCount = 0;
    if (!(in >> section >> heapCount) || section != "HEAP") { in.close(); return false; }
    in.ignore();
    for (int i = 0; i < heapCount; i++) {
        string line;
        getline(in, line);
        size_t p1 = line.find('|'), p2 = line.find('|', p1 + 1), p3 = line.find('|', p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;
        pq.enqueue(stoi(line.substr(0, p1)), line.substr(p1 + 1, p2 - p1 - 1),
                   stoi(line.substr(p2 + 1, p3 - p2 - 1)), stoi(line.substr(p3 + 1)), true);
    }

    int dequeCount = 0;
    if (in >> section >> dequeCount && section == "DEQUE") {
        in.ignore();
        for (int i = 0; i < dequeCount; i++) {
            string stopName;
            getline(in, stopName);
            if (!stopName.empty()) stopDeque.insertRear(stopName);
        }
    }

    in.close();
    history.push("Loaded saved data from file.");
    return true;
}

// ============================================================================
// PRE-LOAD REALISTIC DATASET (9 STOPS, 14 ROUTES, 11 CARDS, 10 REQUESTS)
// ============================================================================
void preloadSystemData(MetroGraph& graph, SmartCardHashTable& cards,
                       OvercrowdedStopHeap& pq, RealTimeStopDeque& stopDeque,
                       ActionHistoryStack& history) {
    // 1. Pre-load 9 Feeder & Metro Stops
    graph.addStop("Central Metro Hub", true);     // 0
    graph.addStop("Kamalia Chowk", true);         // 1
    graph.addStop("University Gate", true);       // 2
    graph.addStop("City Hospital", true);         // 3
    graph.addStop("Tech Park Station", true);     // 4
    graph.addStop("Railway Crossing", true);      // 5
    graph.addStop("North Bus Terminal", true);    // 6
    graph.addStop("Green Town Feeder", true);     // 7
    graph.addStop("Sports Complex", true);        // 8

    // 2. Pre-load 14 Weighted Routes (Travel Time in Minutes)
    graph.addRoute(0, 1, 6, true, true);
    graph.addRoute(0, 2, 10, true, true);
    graph.addRoute(0, 3, 8, true, true);
    graph.addRoute(1, 2, 5, true, true);
    graph.addRoute(1, 5, 7, true, true);
    graph.addRoute(2, 4, 4, true, true);
    graph.addRoute(2, 6, 9, true, true);
    graph.addRoute(3, 4, 6, true, true);
    graph.addRoute(3, 7, 11, true, true);
    graph.addRoute(4, 6, 5, true, true);
    graph.addRoute(4, 8, 7, true, true);
    graph.addRoute(5, 7, 6, true, true);
    graph.addRoute(6, 8, 4, true, true);
    graph.addRoute(7, 8, 8, true, true);

    // 3. Pre-load 11 Commuter Smart Cards (Hash Table)
    cards.insertCard(1001, "Ayesha Khan", 450.0, true);
    cards.insertCard(1002, "Bilal Ahmed", 180.0, true);
    cards.insertCard(1003, "Zunaira N.", 920.0, true);
    cards.insertCard(1012, "Hamza Tariq", 310.0, true);
    cards.insertCard(1023, "Sara Malik", 75.0, true);
    cards.insertCard(1034, "Usman Ali", 640.0, true);
    cards.insertCard(1045, "Fatima Noor", 510.0, true);
    cards.insertCard(1056, "Hassan Raza", 150.0, true);
    cards.insertCard(1067, "Maryam Bibi", 830.0, true);
    cards.insertCard(1078, "Omer Farooq", 290.0, true);
    cards.insertCard(1089, "Hira Siddiqui", 400.0, true);

    // 4. Pre-load 10 Peak-Hour Overcrowded Stop Requests (Max-Heap)
    pq.enqueue(2, "University Gate", 85, 92, true);
    pq.enqueue(0, "Central Metro Hub", 110, 98, true);
    pq.enqueue(1, "Kamalia Chowk", 60, 75, true);
    pq.enqueue(3, "City Hospital", 70, 88, true);
    pq.enqueue(4, "Tech Park Station", 55, 70, true);
    pq.enqueue(5, "Railway Crossing", 45, 62, true);
    pq.enqueue(6, "North Bus Terminal", 90, 95, true);
    pq.enqueue(7, "Green Town Feeder", 35, 50, true);
    pq.enqueue(8, "Sports Complex", 50, 68, true);
    pq.enqueue(2, "University Gate (Gate 2)", 78, 84, true);

    // 5. Pre-load Real-Time Deque & Initial History Stack
    stopDeque.insertRear("University Gate");
    stopDeque.insertRear("Central Metro Hub");
    stopDeque.insertFront("City Hospital");

    history.push("System initialized with 9 Metro/Feeder stops and 14 routes.");
    history.push("Loaded 11 Commuter Smart Cards into Hash Table.");
    history.push("Loaded 10 Peak-Hour Stop Requests into Max-Heap.");
}

// ============================================================================
// MAIN CONSOLE MENU-DRIVEN APPLICATION
// ============================================================================
int main() {
    MetroGraph graph;
    SmartCardHashTable cardTable;
    OvercrowdedStopHeap priorityQueue;
    RealTimeStopDeque stopDeque;
    ActionHistoryStack historyStack;

    preloadSystemData(graph, cardTable, priorityQueue, stopDeque, historyStack);
    
    if (!loadAllData(graph, cardTable, priorityQueue, stopDeque, historyStack)) {
    preloadSystemData(graph, cardTable, priorityQueue, stopDeque, historyStack);
    saveAllData(graph, cardTable, priorityQueue, stopDeque);
    }

// do-while loop ke baad, return 0 se pehle:
     saveAllData(graph, cardTable, priorityQueue, stopDeque);
    int mainChoice;
    do {
        cout << "\n==========================================================\n";
        cout << "  METRO BUS FEEDER ROUTE & STATION CONNECTIVITY (UKM-019)\n";
        cout << "==========================================================\n";
        cout << "1. Graph & Shortest Path (Stops, Routes, DFS, BFS, Dijkstra)\n";
        cout << "2. Minimum Spanning Tree (Prim's Minimum Feeder Network)\n";
        cout << "3. Smart Card System (Hash Table: Insert/Search/Delete)\n";
        cout << "4. Peak-Hour Stop Priority (Binary Max-Heap Queue)\n";
        cout << "5. Auxiliary Structures (Real-Time Deque & History Stack)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> mainChoice;

        if (mainChoice == 1) {
            int sub;
            cout << "\n--- Graph & Shortest Path Menu ---\n";
            cout << "1. View Stops & Adjacency Matrix\n";
            cout << "2. Add New Stop\n";
            cout << "3. Delete Stop\n";
            cout << "4. Add Route (Travel Time)\n";
            cout << "5. Delete Route\n";
            cout << "6. Run Recursive DFS & BFS Reachability\n";
            cout << "7. Find Shortest Route (Dijkstra's Algorithm)\n";
            cout << "Choice: ";
            cin >> sub;

            if (sub == 1) {
                graph.displayStopsAndMatrix();
            } else if (sub == 2) {
                string name;
                cout << "Enter new stop name: ";
                cin.ignore();
                getline(cin, name);
                int id = graph.addStop(name);
                if (id != -1) {
                    stopDeque.insertRear(name);
                    historyStack.push("Added new stop: " + name);
                }
                saveAllData(graph, cardTable, priorityQueue, stopDeque);
            } else if (sub == 3) {
                int id;
                cout << "Enter Stop ID to delete: ";
                cin >> id;
                graph.deleteStop(id);
                historyStack.push("Deleted stop ID " + to_string(id));
                saveAllData(graph, cardTable, priorityQueue, stopDeque);
            } else if (sub == 4) {
                int u, v, w;
                cout << "Enter Source ID, Destination ID, Travel Time (mins): ";
                cin >> u >> v >> w;
                graph.addRoute(u, v, w, true);
                historyStack.push("Added route between Stop " + to_string(u) + " and " + to_string(v));
            } else if (sub == 5) {
                int u, v;
                cout << "Enter Source ID & Destination ID to remove route: ";
                cin >> u >> v;
                graph.deleteRoute(u, v, true);
                historyStack.push("Removed route between Stop " + to_string(u) + " and " + to_string(v));
                saveAllData(graph, cardTable, priorityQueue, stopDeque);
            } else if (sub == 6) {
                int startId;
                cout << "Enter starting Stop ID: ";
                cin >> startId;
                graph.runDFS(startId);
                graph.runBFS(startId);
            } else if (sub == 7) {
                int src, dest;
                cout << "Enter Source Stop ID and Destination Stop ID: ";
                cin >> src >> dest;
                graph.dijkstraShortestPath(src, dest);
            }
        } else if (mainChoice == 2) {
            graph.primMST();
            historyStack.push("Computed Prim's Minimum Spanning Tree.");
        } else if (mainChoice == 3) {
            int sub;
            cout << "\n--- Smart Card Hash Table Menu ---\n";
            cout << "1. Insert / Update Smart Card\n";
            cout << "2. Search Smart Card by ID\n";
            cout << "3. Delete Smart Card\n";
            cout << "4. Display Full Hash Table\n";
            cout << "Choice: ";
            cin >> sub;

            if (sub == 1) {
                int id;
                double bal;
                string name;
                cout << "Enter Card ID: ";
                cin >> id;
                cout << "Enter Commuter Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Balance (Rs.): ";
                cin >> bal;
                cardTable.insertCard(id, name, bal);
                historyStack.push("Inserted/Updated Smart Card #" + to_string(id));
            } else if (sub == 2) {
                int id;
                cout << "Enter Card ID to search: ";
                cin >> id;
                cardTable.searchCard(id);
            } else if (sub == 3) {
                int id;
                cout << "Enter Card ID to delete: ";
                cin >> id;
                cardTable.deleteCard(id);
                historyStack.push("Deleted Smart Card #" + to_string(id));
            } else if (sub == 4) {
                cardTable.displayTable();
            }
        } else if (mainChoice == 4) {
            int sub;
            cout << "\n--- Peak-Hour Overcrowded Stop Priority Queue ---\n";
            cout << "1. Enqueue Overcrowded Stop Request\n";
            cout << "2. Dequeue Highest-Priority Stop (Dispatch Bus)\n";
            cout << "3. Display Priority Heap\n";
            cout << "Choice: ";
            cin >> sub;

            if (sub == 1) {
                int id, pass, urg;
                string name;
                cout << "Enter Stop ID: ";
                cin >> id;
                cout << "Enter Stop Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Waiting Passengers & Urgency Score (1-100): ";
                cin >> pass >> urg;
                priorityQueue.enqueue(id, name, pass, urg);
                historyStack.push("Enqueued priority request for " + name);
            } else if (sub == 2) {
                priorityQueue.dequeueHighestPriority();
                historyStack.push("Dispatched express bus to highest-priority stop.");
            } else if (sub == 3) {
                priorityQueue.displayHeap();
            }
        } else if (mainChoice == 5) {
            int sub;
            cout << "\n--- Auxiliary Data Structures (Deque & Stack) ---\n";
            cout << "1. Add Urgent Stop to Front of Deque\n";
            cout << "2. Add Regular Stop to Rear of Deque\n";
            cout << "3. Remove Stop from Front of Deque\n";
            cout << "4. Remove Stop from Rear of Deque\n";
            cout << "5. Display Real-Time Stop Deque\n";
            cout << "6. Display Action History Stack\n";
            cout << "7. Pop Last Action from History Stack\n";
            cout << "Choice: ";
            cin >> sub;

            if (sub == 1 || sub == 2) {
                string name;
                cout << "Enter Stop Name: ";
                cin.ignore();
                getline(cin, name);
                if (sub == 1) stopDeque.insertFront(name);
                else stopDeque.insertRear(name);
                cout << "Added to Deque.\n";
            } else if (sub == 3) {
                stopDeque.deleteFront();
            } else if (sub == 4) {
                stopDeque.deleteRear();
            } else if (sub == 5) {
                stopDeque.display();
            } else if (sub == 6) {
                historyStack.display();
            } else if (sub == 7) {
                historyStack.pop();
            }
        }
    } while (mainChoice != 0);

    cout << "Exiting Metro Bus Feeder System. Goodbye!\n";
    return 0;
}