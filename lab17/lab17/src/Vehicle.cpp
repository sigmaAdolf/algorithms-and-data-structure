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
