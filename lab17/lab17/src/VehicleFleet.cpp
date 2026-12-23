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
