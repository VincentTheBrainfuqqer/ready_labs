#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

class TriangleException : public std::invalid_argument {
private:
    double _a;
    double _b;
    double _c;
    std::string _errorReason;

public:
    TriangleException(double a, double b, double c,
                      const std::string& error_reason,
                      const std::string& error_msg);

    void print() const;

    double getA() const;
    double getB() const;
    double getC() const;
    std::string getErrorReason() const;
};

class Triangle {
private:
    double _a;
    double _b;
    double _c;

    void test_triangle(double a, double b, double c) const;

public:
    Triangle(double a, double b, double c);
    Triangle();

    double getA() const;
    double getB() const;
    double getC() const;

    void setA(double a);
    void setB(double b);
    void setC(double c);

    double perimeter() const;
    std::string triangleToString() const;

    friend std::ostream& operator<<(std::ostream& os, const Triangle& triangle);
};
