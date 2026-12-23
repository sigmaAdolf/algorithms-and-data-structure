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
