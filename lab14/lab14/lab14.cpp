#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
#include <chrono>

using namespace std;
using namespace chrono;

// ==================== ЗАДАЧА О РЮКЗАКЕ ====================

struct KnapsackResult {
    int maxValue;
    vector<int> selectedItems;
};

// Табличное решение (2D таблица, целочисленные веса и ценности)
KnapsackResult knapsackTable(int W, const vector<int>& weights,
    const vector<int>& values) {
    int n = weights.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (weights[i - 1] > w) {
                dp[i][w] = dp[i - 1][w];
            }
            else {
                dp[i][w] = max(dp[i - 1][w],
                    dp[i - 1][w - weights[i - 1]] + values[i - 1]);
            }
        }
    }

    // Восстановление выбранных предметов
    vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(i - 1);
            w -= weights[i - 1];
        }
    }
    reverse(selected.begin(), selected.end());

    return { dp[n][W], selected };
}

// Вывод таблицы ДП для рюкзака
void printKnapsackTable(const vector<int>& weights,
    const vector<int>& values, int W) {
    int n = weights.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (weights[i - 1] > w) {
                dp[i][w] = dp[i - 1][w];
            }
            else {
                dp[i][w] = max(dp[i - 1][w],
                    dp[i - 1][w - weights[i - 1]] + values[i - 1]);
            }
        }
    }

    cout << "\nТаблица ДП (W=" << W << ", N=" << n << "):" << endl;
    cout << "i\\w\t";
    for (int w = 0; w <= W; w++) cout << w << "\t";
    cout << endl;
    for (int i = 0; i <= n; i++) {
        cout << i << "\t";
        for (int w = 0; w <= W; w++) cout << dp[i][w] << "\t";
        cout << endl;
    }
}

// ==================== LCS ====================

struct LCSResult {
    int length;
    vector<string> subsequences; // все варианты LCS
};

// Табличное решение LCS
vector<vector<int>> lcsTable(const string& X, const string& Y) {
    int m = X.length();
    int n = Y.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp;
}

// Восстановление всех LCS (вариант 3: все варианты)
void findAllLCS(const string& X, const string& Y,
    const vector<vector<int>>& dp, int i, int j,
    string current, set<string>& result) {
    if (i == 0 || j == 0) {
        reverse(current.begin(), current.end());
        result.insert(current);
        return;
    }

    if (X[i - 1] == Y[j - 1]) {
        current.push_back(X[i - 1]);
        findAllLCS(X, Y, dp, i - 1, j - 1, current, result);
        current.pop_back();
    }
    else {
        // Идём в ту сторону, где значение ДП не меньше
        if (dp[i - 1][j] >= dp[i][j - 1]) {
            findAllLCS(X, Y, dp, i - 1, j, current, result);
        }
        if (dp[i][j - 1] >= dp[i - 1][j]) {
            findAllLCS(X, Y, dp, i, j - 1, current, result);
        }
    }
}

LCSResult lcsAll(const string& X, const string& Y) {
    vector<vector<int>> dp = lcsTable(X, Y);
    set<string> all;
    findAllLCS(X, Y, dp, X.length(), Y.length(), "", all);
    vector<string> result(all.begin(), all.end());
    return { dp[X.length()][Y.length()], result };
}

// Вывод таблицы ДП для LCS
void printLCSTable(const string& X, const string& Y) {
    int m = X.length();
    int n = Y.length();
    vector<vector<int>> dp = lcsTable(X, Y);

    cout << "\nТаблица LCS (" << (m + 1) << "x" << (n + 1) << "):" << endl;
    cout << "\t";
    for (int j = 0; j <= n; j++) cout << j << "\t";
    cout << "(Y)" << endl;
    for (int i = 0; i <= m; i++) {
        cout << i << "\t";
        for (int j = 0; j <= n; j++) cout << dp[i][j] << "\t";
        cout << endl;
    }
}

// ==================== MAIN ====================

int main() {
    setlocale(LC_ALL, "ru");

    // ---------- Часть 1: Задача о рюкзаке ----------
    cout << "=== ЗАДАЧА О РЮКЗАКЕ ===" << endl;

    int N, W;
    cout << "Количество предметов: ";
    cin >> N;
    cout << "Вместимость рюкзака: ";
    cin >> W;

    vector<int> weights(N), values(N);
    for (int i = 0; i < N; i++) {
        cout << "Предмет " << i << ": вес=";
        cin >> weights[i];
        cout << ", ценность=";
        cin >> values[i];
    }

    printKnapsackTable(weights, values, W);

    auto knapResult = knapsackTable(W, weights, values);
    cout << "\nМаксимальная стоимость: " << knapResult.maxValue << endl;
    cout << "Выбранные предметы (индексы): ";
    for (int idx : knapResult.selectedItems) cout << idx << " ";
    cout << endl;

    int totalWeight = 0;
    for (int idx : knapResult.selectedItems) totalWeight += weights[idx];
    cout << "Вес выбранных предметов: " << totalWeight << " (из " << W << ")" << endl;

    // ---------- Часть 2: LCS ----------
    cout << "\n=== НАИБОЛЬШАЯ ОБЩАЯ ПОДПОСЛЕДОВАТЕЛЬНОСТЬ ===" << endl;

    string X, Y;
    cout << "Строка X: ";
    cin >> X;
    cout << "Строка Y: ";
    cin >> Y;

    printLCSTable(X, Y);

    auto lcsResult = lcsAll(X, Y);
    cout << "\nДлина LCS = " << lcsResult.length << endl;
    cout << "Все варианты LCS (" << lcsResult.subsequences.size() << "):" << endl;
    for (const string& s : lcsResult.subsequences) {
        cout << "  \"" << s << "\"" << endl;
    }

    return 0;
}
