# Лабораторная работа №17: Реализация мини-проекта с использованием алгоритмов и структур данных

**Студент:** Аджамян Рудик Агаронович
**Группа:** ПИЖ-б-о-25-2(1)
**Дисциплина:** Алгоритмы и структура данных
**Вариант:** 3
**Тема индивидуального задания:** Транспорт (продвинутый уровень) — Автомобиль, Грузовик, Мотоцикл; сортировка по цене, году, мощности; поиск по марке, типу, цене.
**Проверила:** Белик Ангелина Игоревна

## 1. Цель работы

- Завершить разработку проекта, начатого в ЛР16.
- Реализовать методы, использующие изученные алгоритмы и структуры данных.
- Освоить сериализацию (сохранение и загрузку данных в файл).
- Освоить механизм обработки исключительных ситуаций (try-catch-throw).
- Создать пользовательский интерфейс (меню) для взаимодействия с системой.
- Защитить разработанный проект.

## 2. Теоретическая часть

### 2.1. Сериализация объектов

Сериализация — процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс называется десериализацией.

**Способы сериализации в C++:**

| Способ | Описание | Сложность реализации | Читаемость файла |
|---|---|---|---|
| Текстовый | Данные записываются в текстовом виде (CSV, JSON, XML) | Средняя | Высокая |
| Бинарный | Данные записываются в бинарном виде (как в памяти) | Низкая | Нет |
| С использованием библиотек | Boost.Serialization, Protobuf, nlohmann/json | Высокая | Зависит от библиотеки |

Пример текстовой сериализации:

```cpp
void saveToFile(std::ofstream& out) const {
    out << title << std::endl;
    out << author << std::endl;
    out << year << std::endl;
}

void loadFromFile(std::ifstream& in) {
    std::getline(in, title);
    std::getline(in, author);
    in >> year;
    in.ignore();
}
```

### 2.2. Обработка исключительных ситуаций

Исключение (exception) — событие, которое нарушает нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода программы.

**Основные конструкции:**

| Конструкция | Назначение |
|---|---|
| `try` | Блок кода, в котором могут возникнуть исключения |
| `throw` | Генерация исключения (передача управления обработчику) |
| `catch` | Блок обработки исключения определённого типа |

**Стандартные классы исключений:**

| Класс исключения | Назначение | Заголовочный файл |
|---|---|---|
| `std::exception` | Базовый класс для всех исключений | `<exception>` |
| `std::runtime_error` | Ошибки времени выполнения | `<stdexcept>` |
| `std::logic_error` | Логические ошибки в программе | `<stdexcept>` |
| `std::out_of_range` | Выход за границы диапазона | `<stdexcept>` |
| `std::invalid_argument` | Некорректный аргумент функции | `<stdexcept>` |
| `std::bad_alloc` | Ошибка выделения памяти | `<new>` |

**Правила работы с исключениями:**

| Правило | Объяснение |
|---|---|
| Деструкторы не должны выбрасывать исключения | Исключение в деструкторе может вызвать `std::terminate()` |
| Перехватывайте исключения по ссылке | `catch (const std::exception& e)` — избегает срезки объекта |
| Не используйте исключения для нормального потока управления | Исключения — для исключительных ситуаций |
| Всегда обрабатывайте возможные исключения | Неперехваченное исключение вызывает аварийное завершение |

### 2.3. Требования к проекту

**Функциональные требования:**

| No | Требование | Описание |
|---|---|---|
| 1 | Иерархия классов | Минимум базовый абстрактный класс + 2 производных |
| 2 | Виртуальные методы | Полиморфное поведение через указатель на базовый класс |
| 3 | Контейнер STL | Использование `std::vector` (или `std::list`, `std::map`) |
| 4 | Сортировка | Сортировка коллекции по заданному критерию |
| 5 | Поиск | Поиск элементов по различным критериям |
| 6 | Сериализация | Сохранение и загрузка данных в/из файла |
| 7 | Обработка исключений | Обработка ошибок с помощью try-catch-throw |
| 8 | Пользовательский интерфейс | Консольное меню с выбором действий |

**Обязательные ситуации для использования исключений:**

| No | Ситуация | Тип исключения | Обработка |
|---|---|---|---|
| 1 | Ошибка открытия файла при загрузке | `std::runtime_error` | Сообщение, продолжение работы |
| 2 | Ошибка записи в файл | `std::runtime_error` | Сообщение, предложение другого имени |
| 3 | Некорректный ввод данных (не число) | `std::invalid_argument` | Повтор запроса |
| 4 | Некорректный ввод данных (диапазон) | `std::out_of_range` | Повтор запроса |
| 5 | Попытка удалить несуществующий элемент | `std::out_of_range` | Сообщение пользователю |
| 6 | Попытка доступа к пустой коллекции | `std::logic_error` | Сообщение пользователю |

## 3.1. Постановка задачи (Вариант 3, продвинутый уровень)

**Тема:** Транспорт.

**Типы объектов:** Автомобиль, Грузовик, Мотоцикл.

**Критерии сортировки:** цена, год, мощность.

**Критерии поиска:** марка, тип, цена.

**Общее задание:** разработать полноценную мини-систему с использованием наследования, полиморфизма, алгоритмов STL, сериализации и обработки исключений.

**Проектное решение:**
- Абстрактный базовый класс `Vehicle` — общие поля (марка, модель, год, цена, мощность) и чисто виртуальные методы.
- Производные классы: `Car`, `Truck`, `Motorcycle`.
- Класс `VehicleFleet` — управление коллекцией, сортировка, поиск, сериализация, обработка исключений.
- Консольное меню для демонстрации всех возможностей.

### 3.2. Диаграмма классов UML

![Диаграмма классов UML](screenshots/uml.png)  
**Рисунок 1 — `uml.png`.** Диаграмма классов системы управления автопарком: абстрактный базовый класс `Vehicle`, производные классы `Car`, `Truck`, `Motorcycle` и класс-контейнер `VehicleFleet`.

**Описание диаграммы:**

- **`Vehicle`** — абстрактный базовый класс (`<<abstract>>`). Содержит общие поля: `brand` (марка), `model` (модель), `year` (год), `price` (цена), `power` (мощность). Объявляет чисто виртуальные методы `getType()` и `getInfo()`, а также виртуальные методы сериализации `saveToFile()` / `loadFromFile()`.
- **`Car`**, **`Truck`**, **`Motorcycle`** — производные классы (наследование, стрелка с пустым треугольником ▷). Каждый добавляет свои поля (`passengerCount`/`trunkVolume`, `loadCapacity`/`axles`, `hasSidecar`) и переопределяет `getType()`, `getInfo()`, `saveToFile()`, `loadFromFile()`.
- **`VehicleFleet`** — класс-контейнер. Содержит коллекцию `vector<unique_ptr<Vehicle>>` (агрегация, пустой ромб ◇), управляет добавлением, сортировкой, поиском, удалением и сериализацией.

**Основные отношения:**
- Наследование (is a): `Car ▷ Vehicle`, `Truck ▷ Vehicle`, `Motorcycle ▷ Vehicle`.
- Агрегация (has a): `VehicleFleet ◇ Vehicle` — автопарк содержит транспортные средства.

## 4. Структура проекта

```
transport_project/
├── include/
│   ├── Vehicle.h        # Базовый абстрактный класс
│   ├── Car.h            # Класс автомобиля
│   ├── Truck.h          # Класс грузовика
│   ├── Motorcycle.h     # Класс мотоцикла
│   └── VehicleFleet.h   # Класс автопарка (контейнер)
├── src/
│   ├── Vehicle.cpp
│   ├── Car.cpp
│   ├── Truck.cpp
│   ├── Motorcycle.cpp
│   ├── VehicleFleet.cpp
│   └── main.cpp
├── data/
│   └── fleet.txt        # Файл для сохранения данных
└── README.md
```

## 5. Листинг программы

### `include/Vehicle.h`

```cpp
#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <iostream>
#include <fstream>

// Базовый абстрактный класс
class Vehicle {
protected:
    std::string brand;
    std::string model;
    int year;
    double price;
    int power; // мощность (л.с.)

public:
    Vehicle();
    Vehicle(const std::string& brand, const std::string& model,
            int year, double price, int power);
    virtual ~Vehicle() {}

    // Геттеры
    std::string getBrand() const;
    std::string getModel() const;
    int getYear() const;
    double getPrice() const;
    int getPower() const;

    // Сеттеры с проверкой
    void setBrand(const std::string& brand);
    void setModel(const std::string& model);
    void setYear(int year);
    void setPrice(double price);
    void setPower(int power);

    // Чисто виртуальные методы
    virtual std::string getType() const = 0;
    virtual std::string getInfo() const = 0;

    // Виртуальные методы сериализации
    virtual void saveToFile(std::ofstream& out) const;
    virtual void loadFromFile(std::ifstream& in);
};

#endif
```

### `include/Car.h`

```cpp
#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

class Car : public Vehicle {
private:
    int passengerCount;
    double trunkVolume;

public:
    Car();
    Car(const std::string& brand, const std::string& model,
        int year, double price, int power,
        int passengers, double trunk);

    std::string getType() const override { return "Автомобиль"; }
    std::string getInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    int getPassengerCount() const { return passengerCount; }
    double getTrunkVolume() const { return trunkVolume; }
};

#endif
```

### `include/Truck.h`

```cpp
#ifndef TRUCK_H
#define TRUCK_H

#include "Vehicle.h"

class Truck : public Vehicle {
private:
    double loadCapacity;
    int axles;

public:
    Truck();
    Truck(const std::string& brand, const std::string& model,
          int year, double price, int power,
          double capacity, int axlesCount);

    std::string getType() const override { return "Грузовик"; }
    std::string getInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    double getLoadCapacity() const { return loadCapacity; }
    int getAxles() const { return axles; }
};

#endif
```

### `include/Motorcycle.h`

```cpp
#ifndef MOTORCYCLE_H
#define MOTORCYCLE_H

#include "Vehicle.h"

class Motorcycle : public Vehicle {
private:
    bool hasSidecar;

public:
    Motorcycle();
    Motorcycle(const std::string& brand, const std::string& model,
               int year, double price, int power,
               bool sidecar);

    std::string getType() const override { return "Мотоцикл"; }
    std::string getInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;

    bool getHasSidecar() const { return hasSidecar; }
};

#endif
```

### `include/VehicleFleet.h`

```cpp
#ifndef VEHICLE_FLEET_H
#define VEHICLE_FLEET_H

#include "Vehicle.h"
#include <vector>
#include <memory>
#include <string>

class VehicleFleet {
private:
    std::vector<std::unique_ptr<Vehicle>> vehicles;

public:
    ~VehicleFleet() = default;

    void addVehicle(std::unique_ptr<Vehicle> vehicle);
    void showAll() const;

    // Сортировка
    void sortByPrice();
    void sortByYear();
    void sortByPower();

    // Поиск
    void findByBrand(const std::string& brand) const;
    void findByType(const std::string& type) const;
    void findByPriceRange(double minPrice, double maxPrice) const;

    // Удаление
    void removeByIndex(int index);
    void removeByBrand(const std::string& brand);

    // Сериализация
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // Служебные методы
    int getSize() const;
    bool isEmpty() const;
    void clear();
};

#endif
```

### `src/Vehicle.cpp`

```cpp
#include "Vehicle.h"
#include <stdexcept>

Vehicle::Vehicle() : year(0), price(0), power(0) {}

Vehicle::Vehicle(const std::string& b, const std::string& m,
                 int y, double p, int pw)
    : brand(b), model(m), year(y), price(p), power(pw) {
    if (y < 1900 || y > 2026)
        throw std::out_of_range("Год выпуска вне диапазона (1900-2026)");
    if (p < 0)
        throw std::invalid_argument("Цена не может быть отрицательной");
    if (pw < 0)
        throw std::invalid_argument("Мощность не может быть отрицательной");
}

std::string Vehicle::getBrand() const { return brand; }
std::string Vehicle::getModel() const { return model; }
int Vehicle::getYear() const { return year; }
double Vehicle::getPrice() const { return price; }
int Vehicle::getPower() const { return power; }

void Vehicle::setBrand(const std::string& b) { brand = b; }
void Vehicle::setModel(const std::string& m) { model = m; }
void Vehicle::setYear(int y) { year = y; }
void Vehicle::setPrice(double p) { price = p; }
void Vehicle::setPower(int pw) { power = pw; }

void Vehicle::saveToFile(std::ofstream& out) const {
    out << brand << std::endl;
    out << model << std::endl;
    out << year << std::endl;
    out << price << std::endl;
    out << power << std::endl;
}

void Vehicle::loadFromFile(std::ifstream& in) {
    std::getline(in, brand);
    std::getline(in, model);
    in >> year >> price >> power;
    in.ignore();
}
```

### `src/Car.cpp`

```cpp
#include "Car.h"

Car::Car() : passengerCount(0), trunkVolume(0) {}

Car::Car(const std::string& b, const std::string& m,
         int y, double p, int pw, int passengers, double trunk)
    : Vehicle(b, m, y, p, pw),
      passengerCount(passengers), trunkVolume(trunk) {}

std::string Car::getInfo() const {
    return "Пассажиров: " + std::to_string(passengerCount) +
           ", Багажник: " + std::to_string((int)trunkVolume) + " л";
}

void Car::saveToFile(std::ofstream& out) const {
    out << "Car" << std::endl;
    Vehicle::saveToFile(out);
    out << passengerCount << std::endl;
    out << trunkVolume << std::endl;
}

void Car::loadFromFile(std::ifstream& in) {
    Vehicle::loadFromFile(in);
    in >> passengerCount >> trunkVolume;
    in.ignore();
}
```

### `src/Truck.cpp`

```cpp
#include "Truck.h"

Truck::Truck() : loadCapacity(0), axles(0) {}

Truck::Truck(const std::string& b, const std::string& m,
             int y, double p, int pw, double capacity, int axlesCount)
    : Vehicle(b, m, y, p, pw),
      loadCapacity(capacity), axles(axlesCount) {}

std::string Truck::getInfo() const {
    return "Грузоподъёмность: " + std::to_string((int)loadCapacity) +
           " т, Осей: " + std::to_string(axles);
}

void Truck::saveToFile(std::ofstream& out) const {
    out << "Truck" << std::endl;
    Vehicle::saveToFile(out);
    out << loadCapacity << std::endl;
    out << axles << std::endl;
}

void Truck::loadFromFile(std::ifstream& in) {
    Vehicle::loadFromFile(in);
    in >> loadCapacity >> axles;
    in.ignore();
}
```

### `src/Motorcycle.cpp`

```cpp
#include "Motorcycle.h"

Motorcycle::Motorcycle() : hasSidecar(false) {}

Motorcycle::Motorcycle(const std::string& b, const std::string& m,
                       int y, double p, int pw, bool sidecar)
    : Vehicle(b, m, y, p, pw), hasSidecar(sidecar) {}

std::string Motorcycle::getInfo() const {
    return std::string("Коляска: ") + (hasSidecar ? "да" : "нет");
}

void Motorcycle::saveToFile(std::ofstream& out) const {
    out << "Motorcycle" << std::endl;
    Vehicle::saveToFile(out);
    out << hasSidecar << std::endl;
}

void Motorcycle::loadFromFile(std::ifstream& in) {
    Vehicle::loadFromFile(in);
    in >> hasSidecar;
    in.ignore();
}
```

### `src/VehicleFleet.cpp`

```cpp
#include "VehicleFleet.h"
#include "Car.h"
#include "Truck.h"
#include "Motorcycle.h"
#include <algorithm>
#include <stdexcept>
#include <fstream>

void VehicleFleet::addVehicle(std::unique_ptr<Vehicle> vehicle) {
    vehicles.push_back(std::move(vehicle));
}

void VehicleFleet::showAll() const {
    if (vehicles.empty()) {
        std::cout << "Автопарк пуст." << std::endl;
        return;
    }
    std::cout << "\n=== Все транспортные средства ===" << std::endl;
    for (const auto& v : vehicles) {
        std::cout << "--- " << v->getType() << " ---" << std::endl;
        std::cout << "Марка: " << v->getBrand() << " " << v->getModel() << std::endl;
        std::cout << "Год: " << v->getYear() << std::endl;
        std::cout << "Цена: " << v->getPrice() << std::endl;
        std::cout << "Мощность: " << v->getPower() << " л.с." << std::endl;
        std::cout << v->getInfo() << std::endl;
    }
}

void VehicleFleet::sortByPrice() {
    std::sort(vehicles.begin(), vehicles.end(),
              [](const auto& a, const auto& b) {
                  return a->getPrice() < b->getPrice();
              });
    std::cout << "Отсортировано по цене." << std::endl;
}

void VehicleFleet::sortByYear() {
    std::sort(vehicles.begin(), vehicles.end(),
              [](const auto& a, const auto& b) {
                  return a->getYear() < b->getYear();
              });
    std::cout << "Отсортировано по году." << std::endl;
}

void VehicleFleet::sortByPower() {
    std::sort(vehicles.begin(), vehicles.end(),
              [](const auto& a, const auto& b) {
                  return a->getPower() < b->getPower();
              });
    std::cout << "Отсортировано по мощности." << std::endl;
}

void VehicleFleet::findByBrand(const std::string& brand) const {
    bool found = false;
    for (const auto& v : vehicles) {
        if (v->getBrand() == brand) {
            std::cout << v->getType() << ": " << v->getBrand()
                      << " " << v->getModel() << std::endl;
            found = true;
        }
    }
    if (!found) std::cout << "Не найдено." << std::endl;
}

void VehicleFleet::findByType(const std::string& type) const {
    bool found = false;
    for (const auto& v : vehicles) {
        if (v->getType() == type) {
            std::cout << v->getType() << ": " << v->getBrand()
                      << " " << v->getModel() << std::endl;
            found = true;
        }
    }
    if (!found) std::cout << "Не найдено." << std::endl;
}

void VehicleFleet::findByPriceRange(double minPrice, double maxPrice) const {
    bool found = false;
    for (const auto& v : vehicles) {
        if (v->getPrice() >= minPrice && v->getPrice() <= maxPrice) {
            std::cout << v->getType() << ": " << v->getBrand()
                      << " " << v->getModel() << " — " << v->getPrice() << std::endl;
            found = true;
        }
    }
    if (!found) std::cout << "Не найдено." << std::endl;
}

void VehicleFleet::removeByIndex(int index) {
    if (index < 0 || index >= (int)vehicles.size()) {
        throw std::out_of_range("Индекс вне диапазона");
    }
    vehicles.erase(vehicles.begin() + index);
    std::cout << "Элемент удалён." << std::endl;
}

void VehicleFleet::removeByBrand(const std::string& brand) {
    auto it = std::remove_if(vehicles.begin(), vehicles.end(),
                             [&brand](const auto& v) {
                                 return v->getBrand() == brand;
                             });
    if (it == vehicles.end()) {
        std::cout << "Не найдено." << std::endl;
    } else {
        vehicles.erase(it, vehicles.end());
        std::cout << "Элементы марки " << brand << " удалены." << std::endl;
    }
}

void VehicleFleet::saveToFile(const std::string& filename) const {
    try {
        std::ofstream out(filename);
        if (!out.is_open()) {
            throw std::runtime_error("Не удалось открыть файл " + filename);
        }
        out << vehicles.size() << std::endl;
        for (const auto& v : vehicles) {
            v->saveToFile(out);
        }
        std::cout << "Сохранено в " << filename << std::endl;
    } catch (const std::runtime_error& e) {
        std::cerr << "Ошибка сохранения: " << e.what() << std::endl;
    }
}

void VehicleFleet::loadFromFile(const std::string& filename) {
    try {
        std::ifstream in(filename);
        if (!in.is_open()) {
            throw std::runtime_error("Не удалось открыть файл " + filename);
        }
        clear();
        int size;
        in >> size;
        in.ignore();
        for (int i = 0; i < size; i++) {
            std::string type;
            std::getline(in, type);
            if (type == "Car") {
                auto car = std::make_unique<Car>();
                car->loadFromFile(in);
                vehicles.push_back(std::move(car));
            } else if (type == "Truck") {
                auto truck = std::make_unique<Truck>();
                truck->loadFromFile(in);
                vehicles.push_back(std::move(truck));
            } else if (type == "Motorcycle") {
                auto moto = std::make_unique<Motorcycle>();
                moto->loadFromFile(in);
                vehicles.push_back(std::move(moto));
            } else {
                throw std::runtime_error("Неизвестный тип: " + type);
            }
        }
        std::cout << "Загружено из " << filename << std::endl;
    } catch (const std::runtime_error& e) {
        std::cerr << "Ошибка загрузки: " << e.what() << std::endl;
    }
}

int VehicleFleet::getSize() const { return vehicles.size(); }
bool VehicleFleet::isEmpty() const { return vehicles.empty(); }
void VehicleFleet::clear() { vehicles.clear(); }
```

### `src/main.cpp`

```cpp
#include <iostream>
#include <limits>
#include "VehicleFleet.h"
#include "Car.h"
#include "Truck.h"
#include "Motorcycle.h"

using namespace std;

void showMenu() {
    cout << "\n==================" << endl;
    cout << "  СИСТЕМА УПРАВЛЕНИЯ АВТОПАРКОМ" << endl;
    cout << "==================" << endl;
    cout << "1. Добавить автомобиль" << endl;
    cout << "2. Добавить грузовик" << endl;
    cout << "3. Добавить мотоцикл" << endl;
    cout << "4. Показать все" << endl;
    cout << "5. Сортировать по цене" << endl;
    cout << "6. Сортировать по году" << endl;
    cout << "7. Сортировать по мощности" << endl;
    cout << "8. Найти по марке" << endl;
    cout << "9. Найти по типу" << endl;
    cout << "10. Найти по диапазону цен" << endl;
    cout << "11. Удалить по индексу" << endl;
    cout << "12. Удалить по марке" << endl;
    cout << "13. Сохранить в файл" << endl;
    cout << "14. Загрузить из файла" << endl;
    cout << "15. Очистить" << endl;
    cout << "0. Выход" << endl;
    cout << "-------------------" << endl;
    cout << "Выберите действие: ";
}

int getChoice() {
    int choice;
    cin >> choice;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    return choice;
}

int main() {
    setlocale(LC_ALL, "ru");
    VehicleFleet fleet;
    int choice;

    cout << "Добро пожаловать в систему управления автопарком!" << endl;

    do {
        showMenu();
        choice = getChoice();

        switch (choice) {
            case 1: {
                try {
                    string brand, model;
                    int year, power;
                    double price, trunk;
                    int passengers;
                    cout << "Марка: "; cin >> brand;
                    cout << "Модель: "; cin >> model;
                    cout << "Год: "; cin >> year;
                    cout << "Цена: "; cin >> price;
                    cout << "Мощность: "; cin >> power;
                    cout << "Пассажиров: "; cin >> passengers;
                    cout << "Багажник: "; cin >> trunk;
                    fleet.addVehicle(make_unique<Car>(
                        brand, model, year, price, power, passengers, trunk));
                } catch (const exception& e) {
                    cerr << "Ошибка: " << e.what() << endl;
                }
                break;
            }
            case 2: {
                try {
                    string brand, model;
                    int year, power, axles;
                    double price, capacity;
                    cout << "Марка: "; cin >> brand;
                    cout << "Модель: "; cin >> model;
                    cout << "Год: "; cin >> year;
                    cout << "Цена: "; cin >> price;
                    cout << "Мощность: "; cin >> power;
                    cout << "Грузоподъёмность: "; cin >> capacity;
                    cout << "Осей: "; cin >> axles;
                    fleet.addVehicle(make_unique<Truck>(
                        brand, model, year, price, power, capacity, axles));
                } catch (const exception& e) {
                    cerr << "Ошибка: " << e.what() << endl;
                }
                break;
            }
            case 3: {
                try {
                    string brand, model;
                    int year, power;
                    double price;
                    bool sidecar;
                    cout << "Марка: "; cin >> brand;
                    cout << "Модель: "; cin >> model;
                    cout << "Год: "; cin >> year;
                    cout << "Цена: "; cin >> price;
                    cout << "Мощность: "; cin >> power;
                    cout << "Коляска (1/0): "; cin >> sidecar;
                    fleet.addVehicle(make_unique<Motorcycle>(
                        brand, model, year, price, power, sidecar));
                } catch (const exception& e) {
                    cerr << "Ошибка: " << e.what() << endl;
                }
                break;
            }
            case 4: fleet.showAll(); break;
            case 5: if (!fleet.isEmpty()) fleet.sortByPrice(); break;
            case 6: if (!fleet.isEmpty()) fleet.sortByYear(); break;
            case 7: if (!fleet.isEmpty()) fleet.sortByPower(); break;
            case 8: {
                string brand;
                cout << "Марка: "; cin >> brand;
                fleet.findByBrand(brand);
                break;
            }
            case 9: {
                string type;
                cout << "Тип (Автомобиль/Грузовик/Мотоцикл): ";
                cin >> type;
                fleet.findByType(type);
                break;
            }
            case 10: {
                double minP, maxP;
                cout << "Мин. цена: "; cin >> minP;
                cout << "Макс. цена: "; cin >> maxP;
                fleet.findByPriceRange(minP, maxP);
                break;
            }
            case 11: {
                try {
                    int index;
                    cout << "Индекс (0-" << fleet.getSize() - 1 << "): ";
                    cin >> index;
                    fleet.removeByIndex(index);
                } catch (const exception& e) {
                    cerr << "Ошибка: " << e.what() << endl;
                }
                break;
            }
            case 12: {
                string brand;
                cout << "Марка: "; cin >> brand;
                fleet.removeByBrand(brand);
                break;
            }
            case 13: fleet.saveToFile("fleet.txt"); break;
            case 14: fleet.loadFromFile("fleet.txt"); break;
            case 15: fleet.clear(); cout << "Очищено." << endl; break;
            case 0: cout << "До свидания!" << endl; break;
            default: cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}
```

## 6. Результаты работы программы

![Добавление автомобиля](screenshots/img-1.png)  
**Рисунок 2 — `img-1.png`.** Добавление автомобиля (марка lada, модель largus, 2013, 532356, 89 л.с., 6 пассажиров, багажник 1344 л).

![Добавление грузовика и мотоцикла](screenshots/img-2.png)  
**Рисунок 3 — `img-2.png`.** Добавление грузовика (yamaha 14, 1988, 50000, 26 л.с., 6262 т, 3 оси) и мотоцикла (gaz 3, 1933, 33333, 33 л.с., без коляски).

![Полиморфный вывод всех средств](screenshots/img-3.png)  
**Рисунок 4 — `img-3.png`.** Полиморфный вывод всех транспортных средств через указатель на базовый класс `Vehicle` (действие 4).

![Сортировка по цене](screenshots/img-4.png)  
**Рисунок 5 — `img-4.png`.** Сортировка коллекции по цене (действие 5): мотоцикл → грузовик → автомобиль.

![Сортировка по мощности](screenshots/img-5.png)  
**Рисунок 6 — `img-5.png`.** Сортировка коллекции по мощности (действие 7).

![Поиск по марке](screenshots/img-6.png)  
**Рисунок 7 — `img-6.png`.** Поиск по марке (действие 8, марка lada) — найден автомобиль lada largus.

![Удаление по индексу и вывод](screenshots/img-7.png)  
**Рисунок 8 — `img-7.png`.** Удаление элемента по индексу 2 (действие 11) и последующий вывод оставшихся средств (действие 4).

![Сохранение и загрузка из файла](screenshots/img-8.png)  
**Рисунок 9 — `img-8.png`.** Сериализация: сохранение в `fleet.txt` (действие 13) и загрузка из `fleet.txt` (действие 14).

![Очистка и загрузка](screenshots/img-9.png)  
**Рисунок 10 — `img-9.png`.** Очистка коллекции (действие 15) и повторная загрузка из файла (действие 14).

![Повторный вывод после загрузки](screenshots/img-10.png)  
**Рисунок 11 — `img-10.png`.** Полиморфный вывод после загрузки из файла (действие 4) — данные восстановлены.

![Выход из программы](screenshots/img-11.png)  
**Рисунок 12 — `img-11.png`.** Завершение работы программы (действие 0) — «До свидания!».
## 7. Вывод

В ходе работы реализована полноценная мини-система управления автопарком (вариант 3, продвинутый уровень). Создана иерархия классов: абстрактный базовый класс `Vehicle` с чисто виртуальными методами `getType()`, `getInfo()` и производные классы `Car`, `Truck`, `Motorcycle`. Реализованы: контейнер `std::vector<std::unique_ptr<Vehicle>>`, сортировка по цене, году и мощности, поиск по марке, типу и диапазону цен, сериализация в текстовый файл, обработка исключений (`std::out_of_range`, `std::invalid_argument`, `std::runtime_error`), консольное меню. Освоены механизмы сериализации и исключений, закреплены навыки работы с STL и полиморфизмом.

## 8. Ответы на контрольные вопросы

### 1. Что такое сериализация? Для чего она нужна?

Сериализация — процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Нужна для сохранения данных между запусками программы, передачи объектов по сети, межпрограммного обмена.

### 2. Какие способы сериализации в C++ вы знаете?

Текстовый (CSV, JSON, XML), бинарный (запись как в памяти), с использованием библиотек (Boost.Serialization, Protobuf, nlohmann/json).

### 3. В чём преимущества и недостатки текстовой сериализации?

Преимущества: читаемость файла, простота отладки, переносимость. Недостатки: больший размер файла, медленнее бинарной, требуется парсинг.

### 4. В чём преимущества и недостатки бинарной сериализации?

Преимущества: компактность, скорость. Недостатки: нечитаемость, зависимость от платформы (размер типов, порядок байтов), сложность отладки.

### 5. Что такое исключение? Для чего нужен механизм исключений?

Исключение — событие, нарушающее нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода и централизованно обрабатывать ошибки.

### 6. Какие конструкции используются для работы с исключениями (try, catch, throw)?

`try` — блок кода, где могут возникнуть исключения; `throw` — генерация исключения; `catch` — блок обработки исключения определённого типа.

### 7. В чём разница между catch (const std::exception& e) и catch (...)?

`catch (const std::exception& e)` перехватывает только исключения, производные от `std::exception`, и даёт доступ к `e.what()`. `catch (...)` перехватывает любые исключения, но не даёт информации о типе и сообщении.

### 8. Какие стандартные классы исключений вы знаете?

`std::exception`, `std::runtime_error`, `std::logic_error`, `std::out_of_range`, `std::invalid_argument`, `std::bad_alloc`.

### 9. Как создать собственный класс исключения?

Наследовать от `std::exception` или `std::runtime_error` и переопределить метод `what()`:

```cpp
class MyException : public std::runtime_error {
public:
    MyException(const std::string& msg) : std::runtime_error(msg) {}
};
```

### 10. Почему деструкторы не должны выбрасывать исключения?

Если исключение выброшено в деструкторе во время раскрутки стека (при обработке другого исключения), вызывается `std::terminate()` и программа аварийно завершается. Поэтому деструкторы должны быть `noexcept`.

### 11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?

Проверять ввод (например, `cin.fail()`), при ошибке выбрасывать `std::invalid_argument` или `std::out_of_range`, обрабатывать в `try-catch` и запрашивать ввод повторно.

### 12. Как обрабатывать ошибки при работе с файлами с помощью исключений?

Проверять `is_open()` после открытия файла, при ошибке выбрасывать `std::runtime_error`, обрабатывать в `try-catch` с сообщением пользователю.

### 13. Что такое RAII? Как он связан с исключениями?

RAII (Resource Acquisition Is Initialization) — идиома, при которой ресурс захватывается в конструкторе объекта и освобождается в деструкторе. При исключении деструкторы локальных объектов вызываются автоматически, поэтому ресурсы освобождаются без утечек.

### 14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?

Обернуть код выделения памяти в `try-catch (const std::bad_alloc& e)`, вывести сообщение и корректно завершить программу или освободить ресурсы.

### 15. В каких ситуациях в вашем проекте используются исключения?

- Некорректный год выпуска (`std::out_of_range`).
- Отрицательная цена или мощность (`std::invalid_argument`).
- Удаление по индексу вне диапазона (`std::out_of_range`).
- Ошибка открытия файла при сохранении/загрузке (`std::runtime_error`).
- Неизвестный тип объекта при загрузке (`std::runtime_error`).
