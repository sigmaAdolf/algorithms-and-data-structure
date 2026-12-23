#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

// === Базовый абстрактный класс ===
class LibraryItem {
protected:
    string title;      // название
    int year;          // год выпуска
    int id;            // инвентарный номер
    bool available;    // доступен ли для выдачи

public:
    LibraryItem(const string& t, int y, int i)
        : title(t), year(y), id(i), available(true) {
    }

    virtual ~LibraryItem() {}

    // Чисто виртуальные методы
    virtual string getType() const = 0;
    virtual string getInfo() const = 0;

    // Виртуальный метод с реализацией по умолчанию
    virtual void printInfo() const {
        cout << "=== " << getType() << " ===" << endl;
        cout << "ID: " << id << endl;
        cout << "Название: " << title << endl;
        cout << "Год: " << year << endl;
        cout << "Статус: " << (available ? "Доступен" : "Выдан") << endl;
        cout << getInfo() << endl;
    }

    // Обычные методы
    void checkout() {
        if (available) {
            available = false;
            cout << "\"" << title << "\" выдана." << endl;
        }
        else {
            cout << "\"" << title << "\" уже выдана." << endl;
        }
    }

    void returnItem() {
        if (!available) {
            available = true;
            cout << "\"" << title << "\" возвращена." << endl;
        }
        else {
            cout << "\"" << title << "\" не была выдана." << endl;
        }
    }

    int getId() const { return id; }
    string getTitle() const { return title; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }
};

// === Производный класс: Книга ===
class Book : public LibraryItem {
private:
    string author;
    int pages;

public:
    Book(const string& t, int y, int i, const string& a, int p)
        : LibraryItem(t, y, i), author(a), pages(p) {
    }

    string getType() const override { return "Книга"; }

    string getInfo() const override {
        ostringstream oss;
        oss << "Автор: " << author << ", Страниц: " << pages;
        return oss.str();
    }

    void printAuthor() const {
        cout << "Автор: " << author << endl;
    }
};

// === Производный класс: Журнал ===
class Magazine : public LibraryItem {
private:
    int issueNumber;
    string periodicity;

public:
    Magazine(const string& t, int y, int i, int issue, const string& p)
        : LibraryItem(t, y, i), issueNumber(issue), periodicity(p) {
    }

    string getType() const override { return "Журнал"; }

    string getInfo() const override {
        ostringstream oss;
        oss << "Номер выпуска: " << issueNumber << ", Периодичность: " << periodicity;
        return oss.str();
    }

    void printIssue() const {
        cout << "Выпуск: " << issueNumber << endl;
    }
};

// === Производный класс: DVD ===
class DVD : public LibraryItem {
private:
    string director;
    int duration; // минуты

public:
    DVD(const string& t, int y, int i, const string& d, int dur)
        : LibraryItem(t, y, i), director(d), duration(dur) {
    }

    string getType() const override { return "DVD"; }

    string getInfo() const override {
        ostringstream oss;
        oss << "Режиссёр: " << director << ", Длительность: " << duration << " мин";
        return oss.str();
    }

    void printDirector() const {
        cout << "Режиссёр: " << director << endl;
    }
};

// === Класс библиотеки ===
class Library {
private:
    vector<unique_ptr<LibraryItem>> items;

public:
    ~Library() = default;

    void addItem(unique_ptr<LibraryItem> item) {
        cout << "Добавлен элемент: " << item->getTitle() << endl;
        items.push_back(move(item));
    }

    void printAll() const {
        if (items.empty()) {
            cout << "Библиотека пуста." << endl;
            return;
        }
        cout << "\n=== Все элементы библиотеки ===" << endl;
        for (const auto& item : items) {
            item->printInfo();
        }
    }

    LibraryItem* findById(int id) {
        for (const auto& item : items) {
            if (item->getId() == id) return item.get();
        }
        return nullptr;
    }

    void checkoutById(int id) {
        LibraryItem* item = findById(id);
        if (item) item->checkout();
        else cout << "Элемент с ID " << id << " не найден." << endl;
    }

    void returnById(int id) {
        LibraryItem* item = findById(id);
        if (item) item->returnItem();
        else cout << "Элемент с ID " << id << " не найден." << endl;
    }

    void searchByTitle(const string& query) const {
        cout << "\n=== Поиск по названию: \"" << query << "\" ===" << endl;
        bool found = false;
        for (const auto& item : items) {
            if (item->getTitle().find(query) != string::npos) {
                item->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Ничего не найдено." << endl;
    }

    // Сериализация (сохранение в файл)
    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) {
            cout << "Ошибка открытия файла для записи." << endl;
            return;
        }
        for (const auto& item : items) {
            out << item->getType() << "|"
                << item->getId() << "|"
                << item->getTitle() << "|"
                << item->getInfo() << "|"
                << (item->isAvailable() ? 1 : 0) << "\n";
        }
        out.close();
        cout << "Сохранено в файл " << filename << endl;
    }

    // Десериализация (загрузка из файла)
    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) {
            cout << "Ошибка открытия файла для чтения." << endl;
            return;
        }
        items.clear();
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string type, idStr, title, info, availStr;
            getline(ss, type, '|');
            getline(ss, idStr, '|');
            getline(ss, title, '|');
            getline(ss, info, '|');
            getline(ss, availStr, '|');

            int id = stoi(idStr);
            bool avail = (availStr == "1");

            if (type == "Книга") {
                auto book = make_unique<Book>(title, 2020, id, "Автор", 100);
                book->setAvailable(avail);
                items.push_back(move(book));
            }
            else if (type == "Журнал") {
                auto mag = make_unique<Magazine>(title, 2020, id, 1, "Месяц");
                mag->setAvailable(avail);
                items.push_back(move(mag));
            }
            else if (type == "DVD") {
                auto dvd = make_unique<DVD>(title, 2020, id, "Режиссёр", 120);
                dvd->setAvailable(avail);
                items.push_back(move(dvd));
            }
        }
        in.close();
        cout << "Загружено из файла " << filename << endl;
    }
};

// === Главная функция ===
int main() {
    setlocale(LC_ALL, "ru");
    Library lib;

    // Демонстрация добавления
    lib.addItem(make_unique<Book>("Война и мир", 1869, 1, "Л. Толстой", 1225));
    lib.addItem(make_unique<Magazine>("Наука и жизнь", 2023, 2, 5, "Месяц"));
    lib.addItem(make_unique<DVD>("Матрица", 1999, 3, "Вачовски", 136));

    // Демонстрация полиморфизма
    lib.printAll();

    // Выдача и возврат
    cout << "\n--- Выдача и возврат ---" << endl;
    lib.checkoutById(1);
    lib.checkoutById(1); // уже выдана
    lib.returnById(1);

    // Поиск
    lib.searchByTitle("Матрица");

    // Сериализация
    cout << "\n--- Сериализация ---" << endl;
    lib.saveToFile("library.txt");
    lib.loadFromFile("library.txt");

    return 0;
}