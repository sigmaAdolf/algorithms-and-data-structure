#include <iostream>
#include <windows.h>
#include "VehicleFleet.h"
#include "Car.h"
#include "Truck.h"
#include "Motorcycle.h"
#include <limits>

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
        cin.ignore(10000, '\n');

        return -1;
    }
    return choice;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru-RU.UTF-8");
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
