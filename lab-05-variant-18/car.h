#pragma once

#include <iostream>
#include <string>

class Car {
private:
    std::string _model;
    double _fuel[3]; // highway, city, mixed
    int _maxSpeed;
    int _power;

public:
    Car(const std::string& model = "", double highway = 0.0, double city = 0.0,
        double mixed = 0.0, int maxSpeed = 0, int power = 0);

    Car(const Car& oth);
    Car(Car&& oth) noexcept;
    ~Car();

    Car& operator=(const Car& oth);
    Car& operator=(Car&& oth) noexcept;

    std::string getModel() const;
    double getHighwayFuel() const;
    double getCityFuel() const;
    double getMixedFuel() const;
    int getMaxSpeed() const;
    int getPower() const;

    void setModel(const std::string& model);
    void setHighwayFuel(double highway);
    void setCityFuel(double city);
    void setMixedFuel(double mixed);
    void setMaxSpeed(int maxSpeed);
    void setPower(int power);

    bool operator<(const Car& oth) const;
    bool operator>(const Car& oth) const;

    friend std::ostream& operator<<(std::ostream& os, const Car& car);
    friend std::istream& operator>>(std::istream& is, Car& car);
};
