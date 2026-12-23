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
