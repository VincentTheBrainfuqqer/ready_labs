#pragma once

#include <iostream>

class Rectangle {
protected:
    double a;
    double b;

public:
    Rectangle(const double a, const double b) : a(a), b(b) {}

    // Динамический полиморфизм
    virtual double calc() const {
        return a * b;
    }

    virtual void print() const {
        std::cout << "Rectangle: a = " << a
                  << ", b = " << b
                  << ", area = " << calc();
    }

    // Статический полиморфизм
    double calc_st() const {
        return a * b;
    }

    void print_st() const {
        std::cout << "Rectangle: a = " << a
                  << ", b = " << b
                  << ", area = " << calc_st();
    }

    virtual ~Rectangle() {}
};

class Parallelepiped : public Rectangle {
private:
    double h;

public:
    Parallelepiped(const double a, const double b, const double h)
        : Rectangle(a, b), h(h) {}

    // Динамический полиморфизм
    double calc() const override {
        return Rectangle::calc() * h;
    }

    void print() const override {
        std::cout << "Parallelepiped: a = " << a
                  << ", b = " << b
                  << ", h = " << h
                  << ", volume = " << calc();
    }

    // Статический полиморфизм
    double calc_st() const {
        return Rectangle::calc_st() * h;
    }

    void print_st() const {
        std::cout << "Parallelepiped: a = " << a
                  << ", b = " << b
                  << ", h = " << h
                  << ", volume = " << calc_st();
    }
};
