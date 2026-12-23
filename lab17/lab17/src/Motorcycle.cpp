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
