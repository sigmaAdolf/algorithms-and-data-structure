#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace chrono;

class Graph {
private:
    int V;
    vector<vector<int>> adj;

    void DFS_util(int v, vector<bool>& visited) {
        visited[v] = true;
        cout << v << " ";
        for (int u : adj[v]) {
            if (!visited[u]) DFS_util(u, visited);
        }
    }

public:
    Graph(int vertices) : V(vertices) { adj.resize(V); }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS (рекурсивный): ";
        DFS_util(start, visited);
        cout << endl;
    }

    void DFS_iterative(int start) {
        vector<bool> visited(V, false);
        stack<int> st;
        st.push(start);
        visited[start] = true;
        cout << "DFS (итеративный): ";
        while (!st.empty()) {
            int v = st.top(); st.pop();
            cout << v << " ";
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    st.push(u);
                }
            }
        }
        cout << endl;
    }

    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS: ";
        while (!q.empty()) {
            int v = q.front(); q.pop();
            cout << v << " ";
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << endl;
    }

    int countConnectedComponents() {
        vector<bool> visited(V, false);
        int components = 0;
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                components++;
                DFS_util(i, visited);
            }
        }
        return components;
    }

    vector<int> shortestPath(int start, int end) {
        vector<int> dist(V, -1), prev(V, -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            if (v == end) break;
            for (int u : adj[v]) {
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    prev[u] = v;
                    q.push(u);
                }
            }
        }
        vector<int> path;
        if (dist[end] == -1) return path;
        for (int v = end; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }

    void printPath(int start, int end) {
        vector<int> path = shortestPath(start, end);
        if (path.empty()) {
            cout << "Путь между " << start << " и " << end
                << " не существует" << endl;
            return;
        }
        cout << "Кратчайший путь от " << start << " до " << end << ": ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << " (длина: " << path.size() - 1 << ")" << endl;
    }

    void print() {
        for (int i = 0; i < V; i++) {
            cout << i << ": ";
            for (int u : adj[i]) cout << u << " ";
            cout << endl;
        }
    }
};

class GraphMatrix {
private:
    int V;
    vector<vector<int>> adj;
public:
    GraphMatrix(int vertices) : V(vertices) {
        adj.assign(V, vector<int>(V, 0));
    }
    void addEdge(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u = 0; u < V; u++) {
                if (adj[v][u] && !visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    cout << "=== Пример 1. Список смежности и обходы ===" << endl;
    Graph g(6);
    g.addEdge(0, 1); g.addEdge(0, 3);
    g.addEdge(1, 2); g.addEdge(2, 4);
    g.addEdge(3, 5); g.addEdge(4, 5);
    g.print();
    g.DFS(0);
    g.DFS_iterative(0);
    g.BFS(0);

    cout << "\n=== Пример 2. Компоненты связности ===" << endl;
    Graph g2(7);
    g2.addEdge(0, 1); g2.addEdge(1, 2);
    g2.addEdge(3, 4); g2.addEdge(4, 5); g2.addEdge(5, 6);
    cout << "Количество компонент: " << g2.countConnectedComponents() << endl;

    cout << "\n=== Пример 3. Кратчайший путь (BFS) ===" << endl;
    Graph g3(8);
    g3.addEdge(0, 1); g3.addEdge(0, 2);
    g3.addEdge(1, 3); g3.addEdge(2, 4);
    g3.addEdge(3, 5); g3.addEdge(4, 5);
    g3.addEdge(5, 6); g3.addEdge(6, 7);
    g3.printPath(0, 6);
    g3.printPath(0, 7);
    g3.printPath(1, 4);
    g3.printPath(0, 5);

    cout << "\n=== Пример 4. Сравнение матрицы и списка смежности ===" << endl;
    int sizes[] = { 1000, 5000, 10000 };
    for (int n : sizes) {
        Graph gl(n);
        GraphMatrix gm(n);
        for (int i = 0; i < n - 1; i++) {
            gl.addEdge(i, i + 1);
            gm.addEdge(i, i + 1);
        }
        auto s1 = high_resolution_clock::now();
        gl.BFS(0);
        auto e1 = high_resolution_clock::now();
        long long tList = duration_cast<microseconds>(e1 - s1).count();

        auto s2 = high_resolution_clock::now();
        gm.BFS(0);
        auto e2 = high_resolution_clock::now();
        long long tMat = duration_cast<microseconds>(e2 - s2).count();

        cout << "N = " << n << ": список = " << tList
            << " мкс, матрица = " << tMat << " мкс" << endl;
    }

    return 0;
}