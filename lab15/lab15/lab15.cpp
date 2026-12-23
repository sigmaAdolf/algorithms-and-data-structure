#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace chrono;

// ==================== ПРЕФИКС-ФУНКЦИЯ ====================

// Вычисление префикс-функции для образца
vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.length();
    vector<int> pi(m, 0);

    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }

    return pi;
}

// ==================== АЛГОРИТМ КМП ====================

// Поиск всех вхождений образца в текст (вариант 3)
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();

    if (m == 0) return positions;
    if (m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);

    int j = 0; // количество совпавших символов образца
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1]; // продолжаем поиск с перекрытием
        }
    }

    return positions;
}

// ==================== STL: ПРОВЕРКА НА АНАГРАММУ (вариант 3) ====================

// Проверка, являются ли две строки анаграммами
bool isAnagram(string a, string b) {
    // Удаляем пробелы и приводим к нижнему регистру
    a.erase(remove(a.begin(), a.end(), ' '), a.end());
    b.erase(remove(b.begin(), b.end(), ' '), b.end());

    transform(a.begin(), a.end(), a.begin(), ::tolower);
    transform(b.begin(), b.end(), b.begin(), ::tolower);

    if (a.length() != b.length()) return false;

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    return a == b;
}

// ==================== MAIN ====================

int main() {
    setlocale(LC_ALL, "ru");

    // ---------- Часть 1: КМП-поиск ----------
    cout << "=== АЛГОРИТМ КМП ===" << endl;

    string text, pattern;
    cout << "Введите текст: ";
    getline(cin, text);
    cout << "Введите образец: ";
    getline(cin, pattern);

    // Префикс-функция образца
    vector<int> pi = computePrefixFunction(pattern);
    cout << "\nПрефикс-функция образца: ";
    for (int x : pi) cout << x << " ";
    cout << endl;

    // Поиск всех вхождений
    vector<int> positions = kmpSearch(text, pattern);

    cout << "\nТекст: " << text << endl;
    cout << "Образец: " << pattern << endl;
    cout << "Вхождения на позициях: ";
    for (int pos : positions) {
        cout << pos << " ";
    }
    cout << endl;

    // Визуализация
    cout << "\nВизуализация:" << endl;
    cout << text << endl;
    for (int pos : positions) {
        for (int i = 0; i < pos; i++) cout << " ";
        cout << pattern << endl;
    }

    // ---------- Часть 2: STL — проверка на анаграмму ----------
    cout << "\n=== STL: ПРОВЕРКА НА АНАГРАММУ ===" << endl;

    string s1, s2;
    cout << "Введите первую строку: ";
    getline(cin, s1);
    cout << "Введите вторую строку: ";
    getline(cin, s2);

    cout << "\n\"" << s1 << "\" и \"" << s2 << "\" — анаграммы? "
        << (isAnagram(s1, s2) ? "Да" : "Нет") << endl;

    return 0;
}