#include "triangle.h"

#include <sstream>

// TriangleException
TriangleException::TriangleException(double a, double b, double c,
                                     const std::string& error_reason,
                                     const std::string& error_msg)
    : std::invalid_argument(error_msg), _a(a), _b(b), _c(c), _errorReason(error_reason) {}

void TriangleException::print() const {
    std::cout << "triangle exception in object: {a: " << getA()
              << ", b: " << getB()
              << ", c: " << getC() << "}" << std::endl;
    std::cout << "reason: " << getErrorReason() << std::endl;
    std::cout << what() << std::endl;
}

double TriangleException::getA() const {
    return _a;
}

double TriangleException::getB() const {
    return _b;
}

double TriangleException::getC() const {
    return _c;
}

std::string TriangleException::getErrorReason() const {
    return _errorReason;
}

// Triangle
void Triangle::test_triangle(double a, double b, double c) const {
    if (a <= 0 || b <= 0 || c <= 0) {
        throw TriangleException(a, b, c,
                                "side length must be positive",
                                "Triangle sides must be greater than 0");
    }

    if (a + b <= c || a + c <= b || b + c <= a) {
        throw TriangleException(a, b, c,
                                "triangle inequality is not satisfied",
                                "Triangle with such sides does not exist");
    }
}

Triangle::Triangle(double a, double b, double c) : _a(a), _b(b), _c(c) {
    test_triangle(a, b, c);
}

Triangle::Triangle() : _a(3), _b(4), _c(5) {}

double Triangle::getA() const {
    return _a;
}

double Triangle::getB() const {
    return _b;
}

double Triangle::getC() const {
    return _c;
}

void Triangle::setA(double a) {
    test_triangle(a, _b, _c);
    _a = a;
}

void Triangle::setB(double b) {
    test_triangle(_a, b, _c);
    _b = b;
}

void Triangle::setC(double c) {
    test_triangle(_a, _b, c);
    _c = c;
}

double Triangle::perimeter() const {
    return _a + _b + _c;
}

std::string Triangle::triangleToString() const {
    std::ostringstream out;
    out << "(" << _a << ", " << _b << ", " << _c << ")";
    return out.str();
}

std::ostream& operator<<(std::ostream& os, const Triangle& triangle) {
    os << triangle.triangleToString();
    return os;
}
