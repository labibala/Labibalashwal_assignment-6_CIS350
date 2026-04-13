
#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include <string>

using namespace std;

// Edge class to represent a weighted edge
class Edge {
public:
    int from, to, weight;

    Edge(int f, int t, int w) : from(f), to(t), weight(w) {}
};

// Min Heap implementation for priority queue operations
class MinHeap {
private:
    vector<pair<int, int>> heap; // Stores (key/distance, vertex) pairs
    int size;

    void swapNodes(int i, int j) {
        pair<int, int> temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index].first < heap[parent].first) {
                swapNodes(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size && heap[left].first < heap[smallest].first)
                smallest = left;
            if (right < size && heap[right].first < heap[smallest].first)
                smallest = right;

            if (smallest != index) {
                swapNodes(index, smallest);
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() : size(0) {}

    void push(int key, int vertex) {
        heap.push_back({key, vertex});
        size++;
        heapifyUp(size - 1);
    }

    pair<int, int> pop() {
        if (size == 0) return {-1, -1};
        pair<int, int> minElement = heap[0];
        heap[0] = heap[size - 1];
        heap.pop_back();
        size--;
        if (size > 0) heapifyDown(0);
        return minElement;
    }

    bool empty() {
        return size == 0;
    }
};

// Disjoint set for Kruskal's algorithm
class DisjointSet {
private:
    vector<int> parent;
    vector<int> rankValue;

public:
    DisjointSet(int n) {
        parent.resize(n);
        rankValue.resize(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) return false;

        if (rankValue[rootA] < rankValue[rootB]) {
            parent[rootA] = rootB;
        } else if (rankValue[rootA] > rankValue[rootB]) {
            parent[rootB] = rootA;
        } else {
            parent[rootB] = rootA;
            rankValue[rootA]++;
        }

        return true;
    }
};

// Graph class
class Graph {
private:
    int V;
    vector<vector<Edge>> adj;
    vector<Edge> edgeList;
    vector<string> labels;

public:
    Graph(int vertices, const vector<string>& vertexLabels) : V(vertices), adj(vertices), labels(vertexLabels) {}

    void addEdge(int from, int to, int weight) {
        adj[from].push_back(Edge(from, to, weight));
        adj[to].push_back(Edge(to, from, weight));
        edgeList.push_back(Edge(from, to, weight));
    }

    void printAdjacencyList() {
        cout << "Adjacency List:\n";
        for (int i = 0; i < V; i++) {
            cout << labels[i] << ": ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << "(" << labels[adj[i][j].to] << ", " << adj[i][j].weight << ")";
                if (j + 1 < adj[i].size()) cout << " ";
            }
            cout << endl;
        }
        cout << endl;
    }

    void dijkstra(int src) {
        vector<int> dist(V, numeric_limits<int>::max());
        vector<bool> visited(V, false);
        MinHeap pq;

        dist[src] = 0;
        pq.push(0, src);

        cout << "Executing Dijkstra's Algorithm from source " << labels[src] << ":\n";

        while (!pq.empty()) {
            pair<int, int> current = pq.pop();
            int u = current.second;

            if (visited[u]) continue;
            visited[u] = true;

            for (const auto& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;

                if (!visited[v] && dist[u] != numeric_limits<int>::max() && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push(dist[v], v);
                }
            }

            cout << "Visited " << labels[u] << " -> ";
            for (int i = 0; i < V; i++) {
                cout << labels[i] << "=";
                if (dist[i] == numeric_limits<int>::max()) cout << "INF";
                else cout << dist[i];
                if (i + 1 < V) cout << ", ";
            }
            cout << endl;
        }

        cout << "\nFinal shortest distances from " << labels[src] << ":\n";
        for (int i = 0; i < V; i++) {
            cout << labels[i] << " : ";
            if (dist[i] == numeric_limits<int>::max()) cout << "INF";
            else cout << dist[i];
            cout << endl;
        }
        cout << endl;
    }

    void primJarnik(int start) {
        vector<int> key(V, numeric_limits<int>::max());
        vector<int> parent(V, -1);
        vector<bool> inMST(V, false);
        MinHeap pq;

        key[start] = 0;
        pq.push(0, start);

        cout << "Executing Prim-Jarnik's Algorithm from start " << labels[start] << ":\n";

        while (!pq.empty()) {
            pair<int, int> current = pq.pop();
            int u = current.second;

            if (inMST[u]) continue;
            inMST[u] = true;

            if (parent[u] != -1) {
                cout << "Add edge " << labels[parent[u]] << " - " << labels[u]
                     << " (" << key[u] << ")\n";
            } else {
                cout << "Start at vertex " << labels[u] << endl;
            }

            for (const auto& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;

                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    parent[v] = u;
                    pq.push(key[v], v);
                }
            }
        }

        int totalWeight = 0;
        cout << "\nPrim-Jarnik MST edges:\n";
        for (int i = 0; i < V; i++) {
            if (parent[i] != -1) {
                cout << labels[parent[i]] << " - " << labels[i] << " = " << key[i] << endl;
                totalWeight += key[i];
            }
        }
        cout << "Total MST weight = " << totalWeight << "\n\n";
    }

    void kruskal() {
        vector<Edge> sortedEdges = edgeList;
        sort(sortedEdges.begin(), sortedEdges.end(),
             [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

        DisjointSet ds(V);
        int totalWeight = 0;

        cout << "Executing Kruskal's Algorithm:\n";

        for (const auto& edge : sortedEdges) {
            if (ds.unite(edge.from, edge.to)) {
                cout << "Take edge " << labels[edge.from] << " - " << labels[edge.to]
                     << " = " << edge.weight << endl;
                totalWeight += edge.weight;
            } else {
                cout << "Skip edge " << labels[edge.from] << " - " << labels[edge.to]
                     << " = " << edge.weight << " (cycle)\n";
            }
        }

        cout << "\nTotal MST weight = " << totalWeight << endl;
    }
};

// Main function to test the implementation
int main() {
    vector<string> labels = {"A", "B", "C", "D", "E", "F", "G", "H", "I"};
    Graph g(9, labels);

    // Input graph from the assignment image
    g.addEdge(5, 3, 2704); // F-D
    g.addEdge(6, 3, 867);  // G-D
    g.addEdge(6, 1, 849);  // G-B
    g.addEdge(3, 0, 187);  // D-A
    g.addEdge(0, 1, 144);  // A-B
    g.addEdge(3, 8, 1258); // D-I
    g.addEdge(0, 8, 1090); // A-I
    g.addEdge(2, 8, 946);  // C-I
    g.addEdge(0, 2, 184);  // A-C
    g.addEdge(6, 0, 740);  // G-A
    g.addEdge(6, 2, 621);  // G-C
    g.addEdge(6, 7, 802);  // G-H
    g.addEdge(5, 6, 1846); // F-G
    g.addEdge(5, 7, 1464); // F-H
    g.addEdge(5, 4, 337);  // F-E
    g.addEdge(4, 7, 1235); // E-H
    g.addEdge(4, 8, 2342); // E-I
    g.addEdge(7, 8, 1121); // H-I
    g.addEdge(7, 0, 1391); // H-A

    g.printAdjacencyList();
    g.dijkstra(0);
    g.primJarnik(0);
    g.kruskal();

    return 0;
}
