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
