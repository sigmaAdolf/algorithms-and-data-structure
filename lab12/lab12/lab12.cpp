#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#include <chrono>
#include <random>
using namespace std;
using namespace chrono;

const int INF = INT_MAX / 2;

// ==================== Алгоритм Дейкстры (O(V^2), ориентированный граф) ====================
class DijkstraGraph {
private:
    int V;
    vector<vector<int>> adj; // adj[u][v] = вес ребра u -> v, 0 = нет ребра

public:
    DijkstraGraph(int vertices) : V(vertices) {
        adj.assign(V, vector<int>(V, 0));
    }

    // Добавление ориентированного ребра u -> v
    void addEdge(int u, int v, int weight) {
        adj[u][v] = weight;
    }

    // Базовый алгоритм Дейкстры O(V^2)
    vector<int> dijkstra(int start) {
        vector<int> dist(V, INF);
        vector<bool> visited(V, false);
        dist[start] = 0;

        for (int i = 0; i < V - 1; i++) {
            // Выбираем непосещённую вершину с минимальным расстоянием
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }
            if (u == -1 || dist[u] == INF) break; // остальные недостижимы
            visited[u] = true;

            // Релаксация рёбер из u
            for (int v = 0; v < V; v++) {
                if (adj[u][v] != 0 && !visited[v]) {
                    if (dist[u] + adj[u][v] < dist[v]) {
                        dist[v] = dist[u] + adj[u][v];
                    }
                }
            }
        }
        return dist;
    }

    // Дейкстра с восстановлением пути (массив prev)
    pair<vector<int>, vector<int>> dijkstraWithPath(int start) {
        vector<int> dist(V, INF), prev(V, -1);
        vector<bool> visited(V, false);
        dist[start] = 0;

        for (int i = 0; i < V - 1; i++) {
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }
            if (u == -1 || dist[u] == INF) break;
            visited[u] = true;

            for (int v = 0; v < V; v++) {
                if (adj[u][v] != 0 && !visited[v]) {
                    if (dist[u] + adj[u][v] < dist[v]) {
                        dist[v] = dist[u] + adj[u][v];
                        prev[v] = u; // запоминаем предка
                    }
                }
            }
        }
        return { dist, prev };
    }

    // Восстановление пути по массиву prev
    vector<int> getPath(int start, int end, const vector<int>& prev) {
        vector<int> path;
        if (start != end && prev[end] == -1) return path; // пути нет
        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

// ==================== Алгоритм Флойда-Уоршелла (неориентированный граф) ====================
class FloydGraph {
private:
    int V;
    vector<vector<int>> adj;

public:
    FloydGraph(int vertices) : V(vertices) {
        adj.assign(V, vector<int>(V, 0));
    }

    // Неориентированное ребро: добавляем в обе стороны
    void addEdge(int u, int v, int weight) {
        adj[u][v] = weight;
        adj[v][u] = weight;
    }

    // Флойд-Уоршелл с восстановлением путей (матрица next)
    pair<vector<vector<int>>, vector<vector<int>>> floydWarshallWithPath() {
        vector<vector<int>> dist(V, vector<int>(V, INF));
        vector<vector<int>> next(V, vector<int>(V, -1));

        for (int i = 0; i < V; i++) {
            dist[i][i] = 0;
            for (int j = 0; j < V; j++) {
                if (adj[i][j] != 0) {
                    dist[i][j] = adj[i][j];
                    next[i][j] = j; // следующая вершина на пути
                }
            }
        }

        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INF && dist[k][j] != INF) {
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                            next[i][j] = next[i][k];
                        }
                    }
                }
            }
        }
        return { dist, next };
    }

    // Восстановление пути по матрице next
    vector<int> getPath(int u, int v, const vector<vector<int>>& next) {
        if (next[u][v] == -1) return {};
        vector<int> path = { u };
        while (u != v) {
            u = next[u][v];
            path.push_back(u);
        }
        return path;
    }

    // Обнаружение отрицательных циклов
    bool hasNegativeCycle() {
        auto [dist, next] = floydWarshallWithPath();
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) return true;
        }
        return false;
    }
};

// ==================== Генерация случайного графа ====================
DijkstraGraph makeRandomDirected(int V, int maxWeight, mt19937& rng) {
    DijkstraGraph g(V);
    uniform_int_distribution<int> weightDist(1, maxWeight);
    uniform_real_distribution<double> prob(0.0, 1.0);
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i != j && prob(rng) < 0.3) {
                g.addEdge(i, j, weightDist(rng));
            }
        }
    }
    return g;
}

FloydGraph makeRandomUndirected(int V, int maxWeight, mt19937& rng) {
    FloydGraph g(V);
    uniform_int_distribution<int> weightDist(1, maxWeight);
    uniform_real_distribution<double> prob(0.0, 1.0);
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (prob(rng) < 0.3) {
                g.addEdge(i, j, weightDist(rng));
            }
        }
    }
    return g;
}

int main() {
    setlocale(LC_ALL, "ru");
    mt19937 rng(42);

    // ========== Пример 1. Дейкстра (ориентированный граф) ==========
    cout << "=== Пример 1. Алгоритм Дейкстры (ориентированный граф) ===" << endl;
    DijkstraGraph dg(6);
    dg.addEdge(0, 1, 4);
    dg.addEdge(0, 2, 2);
    dg.addEdge(1, 2, 1);
    dg.addEdge(1, 3, 5);
    dg.addEdge(2, 3, 8);
    dg.addEdge(2, 4, 10);
    dg.addEdge(3, 4, 2);
    dg.addEdge(3, 5, 6);
    dg.addEdge(4, 5, 3);

    auto [dist, prev] = dg.dijkstraWithPath(0);
    cout << "Кратчайшие расстояния от вершины 0:" << endl;
    for (int i = 0; i < 6; i++) {
        cout << "  До " << i << ": ";
        if (dist[i] == INF) cout << "недостижима";
        else cout << dist[i];
        vector<int> path = dg.getPath(0, i, prev);
        if (!path.empty()) {
            cout << " (путь: ";
            for (size_t k = 0; k < path.size(); k++) {
                cout << path[k];
                if (k + 1 < path.size()) cout << " -> ";
            }
            cout << ")";
        }
        cout << endl;
    }

    // ========== Пример 2. Флойд-Уоршелл (неориентированный граф) ==========
    cout << "\n=== Пример 2. Алгоритм Флойда-Уоршелла (неориентированный граф) ===" << endl;
    FloydGraph fg(5);
    fg.addEdge(0, 1, 2);
    fg.addEdge(0, 2, 5);
    fg.addEdge(1, 2, 1);
    fg.addEdge(1, 3, 6);
    fg.addEdge(2, 3, 2);
    fg.addEdge(2, 4, 3);
    fg.addEdge(3, 4, 1);

    auto [distFW, next] = fg.floydWarshallWithPath();
    cout << "Кратчайшие пути между всеми парами:" << endl;
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            cout << "  " << i << " -> " << j << ": расстояние = " << distFW[i][j];
            vector<int> path = fg.getPath(i, j, next);
            cout << ", путь: ";
            for (size_t k = 0; k < path.size(); k++) {
                cout << path[k];
                if (k + 1 < path.size()) cout << " -> ";
            }
            cout << endl;
        }
    }

    // ========== Пример 3. Сравнительный анализ (V = 20) ==========
    cout << "\n=== Пример 3. Сравнительный анализ (V = 20) ===" << endl;
    DijkstraGraph dg20 = makeRandomDirected(20, 10, rng);
    FloydGraph fg20 = makeRandomUndirected(20, 10, rng);

    int start = 0;
    auto dDist = dg20.dijkstra(start);
    auto [fwDist, fwNext] = fg20.floydWarshallWithPath();

    cout << "Сравнение расстояний от вершины " << start << ":" << endl;
    for (int j = 1; j < 10; j++) {
        cout << "  " << start << " -> " << j << ": Дейкстра = ";
        if (dDist[j] == INF) cout << "INF"; else cout << dDist[j];
        cout << ", Флойд = ";
        if (fwDist[start][j] == INF) cout << "INF"; else cout << fwDist[start][j];
        cout << endl;
    }

    // ========== Пример 4. Замер времени ==========
    cout << "\n=== Пример 4. Замер времени выполнения ===" << endl;
    cout << "V\tДейкстра (мкс)\tФлойд-Уоршелл (мкс)" << endl;

    int sizes[] = { 10, 20, 50, 100 };
    for (int n : sizes) {
        DijkstraGraph dgN = makeRandomDirected(n, 100, rng);
        FloydGraph fgN = makeRandomUndirected(n, 100, rng);

        auto s1 = high_resolution_clock::now();
        dgN.dijkstra(0);
        auto e1 = high_resolution_clock::now();
        long long tDijkstra = duration_cast<microseconds>(e1 - s1).count();

        auto s2 = high_resolution_clock::now();
        fgN.floydWarshallWithPath();
        auto e2 = high_resolution_clock::now();
        long long tFloyd = duration_cast<microseconds>(e2 - s2).count();

        cout << n << "\t" << tDijkstra << "\t\t" << tFloyd << endl;
    }

    // ========== Пример 5. Отрицательный цикл ==========
    cout << "\n=== Пример 5. Обнаружение отрицательного цикла ===" << endl;
    FloydGraph negG(3);
    negG.addEdge(0, 1, 1);
    negG.addEdge(1, 2, -2);
    negG.addEdge(2, 0, -2);
    cout << "Отрицательный цикл: " << (negG.hasNegativeCycle() ? "есть" : "нет") << endl;

    return 0;
}