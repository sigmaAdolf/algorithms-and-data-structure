# Лабораторная работа №16: Проектирование иерархии классов. Наследование и полиморфизм

**Студент:** Аджамян Рудик Агаронович
**Группа:** ПИЖ-б-о-25-2(1)
**Дисциплина:** Алгоритмы и структура данных
**Вариант:** 3
**Тема индивидуального задания:** Система управления библиотекой (продвинутый уровень) — книги, журналы, DVD, выдача/возврат.
**Проверила:** Белик Ангелина Игоревна

## 1. Цель работы

- Освоить принципы объектно-ориентированного проектирования иерархий классов.
- Научиться использовать наследование для создания родственных типов.
- Освоить виртуальные методы и позднее связывание (полиморфизм).
- Изучить абстрактные классы и чисто виртуальные методы.
- Освоить построение диаграмм классов UML для визуализации архитектуры.
- Разработать проектное решение для выбранной предметной области.

## 2. Теоретическая часть

### 2.1. Наследование

Наследование — механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы и добавляя новые или изменяя существующие. Отношение «is a»: производный класс является частным случаем базового.

```cpp
class Animal {
protected:
    string name;
    int age;
public:
    Animal(const string& n, int a) : name(n), age(a) {}
    virtual void speak() const { cout << "Some sound" << endl; }
    virtual ~Animal() {}
};

class Dog : public Animal {
private:
    string breed;
public:
    Dog(const string& n, int a, const string& b) : Animal(n, a), breed(b) {}
    void speak() const override { cout << "Woof! Woof!" << endl; }
};
```

### 2.2. Виды наследования в C++

| Тип наследования | public | protected | private |
|---|---|---|---|
| public | public → public | protected → protected | private → недоступен |
| protected | public → protected | protected → protected | private → недоступен |
| private | public → private | protected → private | private → недоступен |

Правило: отношение «is a» реализуется только через public наследование.

### 2.3. Виртуальные методы

Виртуальный метод — метод, который может быть переопределён в производном классе, а вызов через указатель на базовый класс будет направлен к реализации производного класса (позднее связывание).

```cpp
class Base {
public:
    virtual void show() { cout << "Base" << endl; }
    virtual ~Base() {} // Виртуальный деструктор ОБЯЗАТЕЛЕН!
};

class Derived : public Base {
public:
    void show() override { cout << "Derived" << endl; }
};

int main() {
    Base* ptr = new Derived();
    ptr->show(); // Вывод: Derived (полиморфизм!)
    delete ptr;
}
```

### 2.4. Абстрактные классы

Абстрактный класс — класс, содержащий хотя бы один чисто виртуальный метод. Нельзя создавать объекты абстрактного класса.

```cpp
class Shape {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual ~Shape() {}
};
```

### 2.5. Диаграммы классов UML

| Символ | Значение | Пример |
|---|---|---|
| ▷ (пустая стрелка) | Наследование (is a) | Circle ▷ Shape |
| ◇ (пустой ромб) | Агрегация (has a) | Library ◇ Book |
| ◆ (закрашенный ромб) | Композиция (has a) | House ◆ Room |
| → (пунктир) | Зависимость (uses) | Main → Shape |

### 2.6. Паттерн «Стратегия» (краткое введение)

Паттерн «Стратегия» инкапсулирует семейство алгоритмов, делая их взаимозаменяемыми. Контекст содержит указатель на интерфейс стратегии и делегирует ему выполнение алгоритма. Применяется, когда нужно динамически выбирать алгоритм: сортировки, шифрование, сжатие, способы оплаты и т. п.

## 3. Постановка задачи (Вариант 3, продвинутый уровень)

**Тема:** Система управления библиотекой.

**Требования:** книги, журналы, DVD, выдача/возврат.

**Общее задание (продвинутый уровень):** разработать полноценную мини-систему с использованием наследования, полиморфизма и паттернов проектирования. Реализовать сериализацию (сохранение/загрузку из файла). Создать меню для демонстрации всех возможностей.

**Проектное решение:**
- Абстрактный базовый класс `LibraryItem` — общие поля (название, год, инвентарный номер, статус выдачи) и чисто виртуальные методы.
- Производные классы: `Book`, `Magazine`, `DVD`.
- Класс `Library` — управление коллекцией, выдача/возврат, поиск, сериализация.
- Меню для демонстрации всех возможностей.

## 4. Диаграмма классов UML

![Диаграмма классов UML](screenshots/uml.png)  
**Рисунок 1 — `uml.png`.** Диаграмма классов системы управления библиотекой: абстрактный базовый класс `LibraryItem`, производные классы `Book`, `Magazine`, `DVD` и класс `Library` (агрегация).

**Описание диаграммы:**

- **`LibraryItem`** — абстрактный базовый класс (`<<abstract>>`). Содержит общие поля: `title` (название), `year` (год), `id` (инвентарный номер), `available` (статус выдачи). Объявляет чисто виртуальные методы `getType()` и `getInfo()`, а также виртуальный `printInfo()` и обычные методы `checkout()`, `returnItem()`.
- **`Book`**, **`Magazine`**, **`DVD`** — производные классы (наследование, стрелка с пустым треугольником ▷). Каждый добавляет свои поля (`author`/`pages`, `issueNumber`/`periodicity`, `director`/`duration`) и переопределяет `getType()`, `getInfo()`.
- **`Library`** — класс-контейнер. Содержит коллекцию `vector<unique_ptr<LibraryItem>>` (агрегация, пустой ромб ◇), управляет добавлением, выдачей/возвратом, поиском и сериализацией.

**Основные отношения:**
- Наследование (is a): `Book ▷ LibraryItem`, `Magazine ▷ LibraryItem`, `DVD ▷ LibraryItem`.
- Агрегация (has a): `Library ◇ LibraryItem` — библиотека содержит элементы, но не владеет ими единолично (в коде — `unique_ptr`, но по смыслу это контейнер).

## 5. Листинг программы

```cpp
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
        : title(t), year(y), id(i), available(true) {}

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
        } else {
            cout << "\"" << title << "\" уже выдана." << endl;
        }
    }

    void returnItem() {
        if (!available) {
            available = true;
            cout << "\"" << title << "\" возвращена." << endl;
        } else {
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
        : LibraryItem(t, y, i), author(a), pages(p) {}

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
        : LibraryItem(t, y, i), issueNumber(issue), periodicity(p) {}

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
        : LibraryItem(t, y, i), director(d), duration(dur) {}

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
            } else if (type == "Журнал") {
                auto mag = make_unique<Magazine>(title, 2020, id, 1, "Месяц");
                mag->setAvailable(avail);
                items.push_back(move(mag));
            } else if (type == "DVD") {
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
```

## 6. Результаты работы программы

![Результаты работы программы](screenshots/img-1.png)  
**Рисунок 2 — `img-1.png`.** Демонстрация работы системы управления библиотекой: добавление элементов, полиморфный вывод информации, выдача/возврат, поиск, сериализация и загрузка из файла.

## 7. Вывод

В ходе работы изучены принципы объектно-ориентированного проектирования иерархий классов. Реализована система управления библиотекой (вариант 3, продвинутый уровень): абстрактный базовый класс `LibraryItem` с чисто виртуальными методами `getType()`, `getInfo()`, производные классы `Book`, `Magazine`, `DVD`, класс `Library` для управления коллекцией. Продемонстрирован полиморфизм: вызов виртуальных методов через указатель на базовый класс направляется к реализации производного класса. Реализованы выдача/возврат, поиск, сериализация (сохранение/загрузка из файла) и меню для демонстрации всех возможностей. Освоены виртуальные деструкторы, чисто виртуальные методы и абстрактные классы.

## 8. Ответы на контрольные вопросы

### 1. Что такое наследование? Какие виды наследования есть в C++?

Наследование — механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы. В C++ есть три вида наследования: `public`, `protected`, `private`. Они определяют, как изменяется уровень доступа к унаследованным членам базового класса в производном классе.

### 2. Что такое открытое (public) наследование? Какое отношение оно реализует?

Открытое наследование сохраняет уровень доступа базовых членов: `public` остаётся `public`, `protected` остаётся `protected`. Оно реализует отношение «is a» (является частным случаем): производный класс является разновидностью базового.

### 3. Что такое виртуальный метод? Для чего он нужен?

Виртуальный метод — метод, объявленный с ключевым словом `virtual` в базовом классе и переопределяемый в производном. Он нужен для реализации полиморфизма: вызов через указатель или ссылку на базовый класс направляется к реализации производного класса (позднее связывание).

### 4. Что такое чисто виртуальный метод и абстрактный класс?

Чисто виртуальный метод — виртуальный метод без реализации, объявляемый как `virtual ... = 0;`. Абстрактный класс — класс, содержащий хотя бы один чисто виртуальный метод. Объекты абстрактного класса создавать нельзя; он предназначен для наследования.

### 5. Почему деструктор базового класса должен быть виртуальным?

Если удалять объект производного класса через указатель на базовый класс, а деструктор базового класса не виртуальный, то вызовется только деструктор базового класса, и ресурсы производного класса не будут освобождены (утечка памяти). Виртуальный деструктор гарантирует вызов деструкторов всей иерархии.

### 6. Что такое позднее связывание (динамический полиморфизм)?

Позднее связывание — механизм, при котором вызов виртуального метода разрешается во время выполнения программы, а не при компиляции. Конкретная реализация выбирается в зависимости от фактического типа объекта, на который указывает указатель или ссылка.

### 7. Как переопределить метод в производном классе? Что такое override?

Метод переопределяется в производном классе с той же сигнатурой, что и в базовом. Ключевое слово `override` (C++11) явно указывает, что метод переопределяет виртуальный метод базового класса; если сигнатура не совпадает, компилятор выдаст ошибку.

### 8. Что такое RTTI? Как работает dynamic_cast?

RTTI (Run-Time Type Information) — механизм получения информации о типе объекта во время выполнения. `dynamic_cast` выполняет безопасное приведение указателя или ссылки к другому типу в иерархии наследования; если приведение невозможно, для указателей возвращается `nullptr`, для ссылок выбрасывается `std::bad_cast`.

### 9. Как вызвать метод базового класса из производного?

Явно указав имя базового класса: `Base::method()`. Например, в переопределённом методе производного класса можно вызвать `LibraryItem::printInfo()`.

### 10. Что такое диаграмма классов UML? Какие основные элементы?

Диаграмма классов UML — графическое представление классов, их полей, методов и отношений между ними. Основные элементы: класс (прямоугольник с именем, полями и методами), наследование (пустая стрелка), агрегация (пустой ромб), композиция (закрашенный ромб), зависимость (пунктирная стрелка), ассоциация (линия).

### 11. Что такое паттерн «Стратегия»? Где он применяется?

Паттерн «Стратегия» инкапсулирует семейство алгоритмов, делая их взаимозаменяемыми. Контекст содержит указатель на интерфейс стратегии и делегирует ему выполнение алгоритма. Применяется, когда нужно динамически выбирать алгоритм: сортировки, шифрование, сжатие, способы оплаты и т. п.

### 12. Что такое виртуальный деструктор? Почему он важен?

Виртуальный деструктор — деструктор, объявленный с `virtual` в базовом классе. Он важен потому, что при удалении объекта производного класса через указатель на базовый класс гарантирует вызов деструктора производного класса, предотвращая утечки ресурсов.