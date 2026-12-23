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
