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
