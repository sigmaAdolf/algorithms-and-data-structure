#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <iostream>
#include <fstream>

// Базовый абстрактный класс
class Vehicle {
protected:
    std::string brand;
    std::string model;
    int year;
    double price;
    int power; // мощность (л.с.)

public:
    Vehicle();
    Vehicle(const std::string& brand, const std::string& model,
            int year, double price, int power);
    virtual ~Vehicle() {}

    // Геттеры
    std::string getBrand() const;
    std::string getModel() const;
    int getYear() const;
    double getPrice() const;
    int getPower() const;

    // Сеттеры с проверкой
    void setBrand(const std::string& brand);
    void setModel(const std::string& model);
    void setYear(int year);
    void setPrice(double price);
    void setPower(int power);

    // Чисто виртуальные методы
    virtual std::string getType() const = 0;
    virtual std::string getInfo() const = 0;

    // Виртуальные методы сериализации
    virtual void saveToFile(std::ofstream& out) const;
    virtual void loadFromFile(std::ifstream& in);
};

#endif