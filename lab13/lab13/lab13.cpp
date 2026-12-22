#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <chrono>
#include <random>
#include <tuple>
#include <map>
#include <set>
#include <functional>

using namespace std;
using namespace chrono;

const int INF = INT_MAX / 2;

// ==================== DSU ====================
class DSU {
private:
    vector<int> parent, rankv;

public:
    DSU(int n) {
        parent.resize(n);
        rankv.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return;
        if (rankv[rx] < rankv[ry]) parent[rx] = ry;
        else if (rankv[rx] > rankv[ry]) parent[ry] = rx;
        else { parent[ry] = rx; rankv[rx]++; }
    }

    bool connected(int x, int y) { return find(x) == find(y); }
};

// ==================== Алгоритм Прима (O(V^2), с восстановлением дерева) ====================
class PrimMST {
private:
    int V;
    vector<vector<int>> graph;

public:
    PrimMST(int vertices) : V(vertices) {
        graph.assign(V, vector<int>(V, 0));
    }

    void addEdge(int u, int v, int weight) {
        graph[u][v] = weight;
        graph[v][u] = weight;
    }

    // Возвращает вес MST и список рёбер (parent[v], v, вес)
    pair<int, vector<tuple<int, int, int>>> primMST(int start = 0) {
        vector<int> minEdge(V, INF);
        vector<bool> inMST(V, false);
        vector<int> parent(V, -1);
        int totalWeight = 0;

        minEdge[start] = 0;

        for (int i = 0; i < V; i++) {
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) {
                    u = j;
                }
            }
            if (u == -1 || minEdge[u] == INF) {
                cout << "Граф несвязный!" << endl;
                return { -1, {} };
            }

            inMST[u] = true;
            totalWeight += minEdge[u];

            for (int v = 0; v < V; v++) {
                if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < minEdge[v]) {
                    minEdge[v] = graph[u][v];
                    parent[v] = u;
                }
            }
        }

        vector<tuple<int, int, int>> edges;
        for (int i = 0; i < V; i++) {
            if (parent[i] != -1) edges.push_back({ parent[i], i, minEdge[i] });
        }
        return { totalWeight, edges };
    }
};

// ==================== Алгоритм Краскала (простая сортировка + проверка связности) ====================
struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
};

class KruskalMST {
private:
    int V;
    vector<Edge> edges;

public:
    KruskalMST(int vertices) : V(vertices) {}

    void addEdge(int u, int v, int weight) {
        edges.push_back(Edge(u, v, weight));
    }

    // Возвращает вес MST, список рёбер и флаг связности
    pair<int, vector<Edge>> kruskalMST(bool& isConnected) {
        sort(edges.begin(), edges.end(),
            [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

        DSU dsu(V);
        int totalWeight = 0;
        vector<Edge> mstEdges;

        for (const Edge& e : edges) {
            if (!dsu.connected(e.u, e.v)) {
                dsu.unite(e.u, e.v);
                totalWeight += e.weight;
                mstEdges.push_back(e);
                if ((int)mstEdges.size() == V - 1) break;
            }
        }

        isConnected = ((int)mstEdges.size() == V - 1);
        return { totalWeight, mstEdges };
    }

    // Вывод компонент связности (если граф несвязный)
    void printComponents() {
        DSU dsu(V);
        for (const Edge& e : edges) dsu.unite(e.u, e.v);

        map<int, vector<int>> comps;
        for (int i = 0; i < V; i++) comps[dsu.find(i)].push_back(i);

        cout << "Компоненты связности (" << comps.size() << "):" << endl;
        int idx = 1;
        for (auto& [root, verts] : comps) {
            cout << "  Компонента " << idx++ << ": ";
            for (int v : verts) cout << v << " ";
            cout << endl;
        }
    }
};

// ==================== Сравнение алгоритмов ====================
class GraphComparison {
private:
    int V;
    vector<vector<int>> adjMatrix;
    vector<tuple<int, int, int>> edgeList;

public:
    GraphComparison(int vertices) : V(vertices) {
        adjMatrix.assign(V, vector<int>(V, 0));
    }

    void generateRandomGraph(int edgeDensity) {
        mt19937 rng(42);
        uniform_int_distribution<int> weightDist(1, 100);
        uniform_int_distribution<int> edgeDist(0, 100);

        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                if (edgeDist(rng) < edgeDensity) {
                    int w = weightDist(rng);
                    adjMatrix[i][j] = w;
                    adjMatrix[j][i] = w;
                    edgeList.push_back({ i, j, w });
                }
            }
        }
    }

    int primMST() {
        vector<int> minEdge(V, INF);
        vector<bool> inMST(V, false);
        minEdge[0] = 0;
        int totalWeight = 0;

        for (int i = 0; i < V; i++) {
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) u = j;
            }
            if (u == -1 || minEdge[u] == INF) return -1;
            inMST[u] = true;
            totalWeight += minEdge[u];

            for (int v = 0; v < V; v++) {
                if (adjMatrix[u][v] != 0 && !inMST[v] && adjMatrix[u][v] < minEdge[v]) {
                    minEdge[v] = adjMatrix[u][v];
                }
            }
        }
        return totalWeight;
    }

    int kruskalMST() {
        vector<tuple<int, int, int>> edges = edgeList;
        sort(edges.begin(), edges.end(),
            [](const auto& a, const auto& b) { return get<2>(a) < get<2>(b); });

        DSU dsu(V);  // <-- вместо ручного parent и лямбды find
        int totalWeight = 0, edgesUsed = 0;

        for (const auto& e : edges) {
            int u = get<0>(e), v = get<1>(e), w = get<2>(e);
            if (!dsu.connected(u, v)) {
                dsu.unite(u, v);
                totalWeight += w;
                edgesUsed++;
                if (edgesUsed == V - 1) break;
            }
        }
        return edgesUsed == V - 1 ? totalWeight : -1;
    }

    void compare(int edgeDensity) {
        generateRandomGraph(edgeDensity);

        auto s1 = high_resolution_clock::now();
        int primW = primMST();
        auto e1 = high_resolution_clock::now();
        auto primT = duration_cast<microseconds>(e1 - s1).count();

        auto s2 = high_resolution_clock::now();
        int kruskalW = kruskalMST();
        auto e2 = high_resolution_clock::now();
        auto kruskalT = duration_cast<microseconds>(e2 - s2).count();

        cout << "V = " << V << ", плотность = " << edgeDensity << "%" << endl;
        cout << "  Прим: время = " << primT << " мкс, вес = " << primW << endl;
        cout << "  Краскал: время = " << kruskalT << " мкс, вес = " << kruskalW << endl;
        cout << "  Отношение (Краскал/Прим): " << (double)kruskalT / primT << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    // ========== Пример 1. Прим (с восстановлением дерева) ==========
    cout << "=== Пример 1. Алгоритм Прима (с восстановлением дерева) ===" << endl;
    PrimMST pg(5);
    pg.addEdge(0, 1, 2);
    pg.addEdge(0, 3, 6);
    pg.addEdge(1, 2, 3);
    pg.addEdge(1, 3, 8);
    pg.addEdge(1, 4, 5);
    pg.addEdge(2, 4, 7);
    pg.addEdge(3, 4, 9);

    auto [pWeight, pEdges] = pg.primMST(0);
    cout << "Рёбра MST:" << endl;
    for (auto [u, v, w] : pEdges) cout << "  " << u << " - " << v << " (вес: " << w << ")" << endl;
    cout << "Общий вес MST: " << pWeight << endl;

    // ========== Пример 2. Краскал (простая сортировка + проверка связности) ==========
    cout << "\n=== Пример 2. Алгоритм Краскала ===" << endl;
    KruskalMST kg(5);
    kg.addEdge(0, 1, 2);
    kg.addEdge(0, 3, 6);
    kg.addEdge(1, 2, 3);
    kg.addEdge(1, 3, 8);
    kg.addEdge(1, 4, 5);
    kg.addEdge(2, 4, 7);
    kg.addEdge(3, 4, 9);

    bool connected;
    auto [kWeight, kEdges] = kg.kruskalMST(connected);
    cout << "Рёбра MST:" << endl;
    for (const Edge& e : kEdges) cout << "  " << e.u << " - " << e.v << " (вес: " << e.weight << ")" << endl;
    cout << "Общий вес MST: " << kWeight << endl;
    cout << "Граф связный: " << (connected ? "да" : "нет") << endl;

    // ========== Пример 3. Задача о прокладке сетей ==========
    cout << "\n=== Пример 3. Прокладка сетей (6 городов) ===" << endl;
    // Города: A=0, B=1, C=2, D=3, E=4, F=5
    vector<string> cityNames = { "A", "B", "C", "D", "E", "F" };
    KruskalMST cityG(6);
    cityG.addEdge(0, 1, 4); // A-B
    cityG.addEdge(0, 2, 3); // A-C
    cityG.addEdge(1, 2, 2); // B-C
    cityG.addEdge(1, 3, 2); // B-D
    cityG.addEdge(2, 4, 3); // C-E
    cityG.addEdge(3, 4, 5); // D-E
    cityG.addEdge(4, 5, 5); // E-F

    bool cityConnected;
    auto [cityWeight, cityEdges] = cityG.kruskalMST(cityConnected);
    cout << "Минимальная стоимость: " << cityWeight << endl;
    cout << "Дороги для строительства:" << endl;
    for (const Edge& e : cityEdges) {
        cout << "  " << cityNames[e.u] << "-" << cityNames[e.v] << " (" << e.weight << ")" << endl;
    }

    // ========== Пример 4. Несвязный граф ==========
    cout << "\n=== Пример 4. Несвязный граф ===" << endl;
    KruskalMST disconnG(6);
    disconnG.addEdge(0, 1, 2);
    disconnG.addEdge(1, 2, 3);
    disconnG.addEdge(3, 4, 4);
    // вершина 5 — изолирована
    bool dc;
    auto [dw, de] = disconnG.kruskalMST(dc);
    cout << "Граф связный: " << (dc ? "да" : "нет") << endl;
    disconnG.printComponents();

    // ========== Пример 5. Сравнение производительности ==========
    cout << "\n=== Пример 5. Сравнение Прима и Краскала (V = 100) ===" << endl;
    GraphComparison sparse(100);
    sparse.compare(20);    // разреженный (20%)
    GraphComparison dense(100);
    dense.compare(60);     // плотный (60%)
    GraphComparison veryDense(100);
    veryDense.compare(90); // очень плотный (90%)

    return 0;
}