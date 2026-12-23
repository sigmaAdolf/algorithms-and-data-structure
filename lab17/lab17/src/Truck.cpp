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
