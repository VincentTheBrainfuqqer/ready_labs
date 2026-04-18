#include "car.h"

#include <sstream>
#include <utility>

Car::Car(const std::string& model, double highway, double city,
         double mixed, int maxSpeed, int power)
    : _model(model), _fuel{highway, city, mixed}, _maxSpeed(maxSpeed), _power(power) {}

Car::Car(const Car& oth)
    : _model(oth._model), _fuel{oth._fuel[0], oth._fuel[1], oth._fuel[2]},
      _maxSpeed(oth._maxSpeed), _power(oth._power) {}

Car::Car(Car&& oth) noexcept
    : _model(std::move(oth._model)), _fuel{oth._fuel[0], oth._fuel[1], oth._fuel[2]},
      _maxSpeed(oth._maxSpeed), _power(oth._power) {
    oth._fuel[0] = 0.0;
    oth._fuel[1] = 0.0;
    oth._fuel[2] = 0.0;
    oth._maxSpeed = 0;
    oth._power = 0;
}

Car::~Car() {}

Car& Car::operator=(const Car& oth) {
    if (this != &oth) {
        _model = oth._model;
        _fuel[0] = oth._fuel[0];
        _fuel[1] = oth._fuel[1];
        _fuel[2] = oth._fuel[2];
        _maxSpeed = oth._maxSpeed;
        _power = oth._power;
    }

    return *this;
}

Car& Car::operator=(Car&& oth) noexcept {
    if (this != &oth) {
        _model = std::move(oth._model);
        _fuel[0] = oth._fuel[0];
        _fuel[1] = oth._fuel[1];
        _fuel[2] = oth._fuel[2];
        _maxSpeed = oth._maxSpeed;
        _power = oth._power;

        oth._fuel[0] = 0.0;
        oth._fuel[1] = 0.0;
        oth._fuel[2] = 0.0;
        oth._maxSpeed = 0;
        oth._power = 0;
    }

    return *this;
}

std::string Car::getModel() const { return _model; }
double Car::getHighwayFuel() const { return _fuel[0]; }
double Car::getCityFuel() const { return _fuel[1]; }
double Car::getMixedFuel() const { return _fuel[2]; }
int Car::getMaxSpeed() const { return _maxSpeed; }
int Car::getPower() const { return _power; }

void Car::setModel(const std::string& model) { _model = model; }
void Car::setHighwayFuel(double highway) { _fuel[0] = highway; }
void Car::setCityFuel(double city) { _fuel[1] = city; }
void Car::setMixedFuel(double mixed) { _fuel[2] = mixed; }
void Car::setMaxSpeed(int maxSpeed) { _maxSpeed = maxSpeed; }
void Car::setPower(int power) { _power = power; }

// sort by model name
bool Car::operator<(const Car& oth) const {
    return _model < oth._model;
}

bool Car::operator>(const Car& oth) const {
    return _model > oth._model;
}

std::ostream& operator<<(std::ostream& os, const Car& car) {
    os << car._model << " | "
       << car._fuel[0] << " | "
       << car._fuel[1] << " | "
       << car._fuel[2] << " | "
       << car._maxSpeed << " | "
       << car._power;

    return os;
}

std::istream& operator>>(std::istream& is, Car& car) {
    std::string row;

    if (std::getline(is, row)) {
        if (row.empty()) {
            return is;
        }

        std::stringstream ss(row);
        std::string temp;

        std::getline(ss, car._model, '|');
        if (!car._model.empty() && car._model.back() == ' ') {
            car._model.pop_back();
        }

        std::getline(ss, temp, '|');
        temp.erase(0, 1);
        temp.erase(temp.length() - 1);
        car._fuel[0] = std::stod(temp);

        std::getline(ss, temp, '|');
        temp.erase(0, 1);
        temp.erase(temp.length() - 1);
        car._fuel[1] = std::stod(temp);

        std::getline(ss, temp, '|');
        temp.erase(0, 1);
        temp.erase(temp.length() - 1);
        car._fuel[2] = std::stod(temp);

        std::getline(ss, temp, '|');
        temp.erase(0, 1);
        temp.erase(temp.length() - 1);
        car._maxSpeed = std::stoi(temp);

        std::getline(ss, temp);
        temp.erase(0, 1);
        car._power = std::stoi(temp);
    }

    return is;
}
