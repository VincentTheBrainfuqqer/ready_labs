#include <iostream>

#include "triangle.h"

int main() {
    bool failed = false;

    std::cout << "test 1: valid triangle" << std::endl;
    try {
        Triangle t(3, 4, 5);
        std::cout << "Object: " << t << std::endl;
        std::cout << "Perimeter: " << t.perimeter() << std::endl;
        std::cout << "[SUCCESS]" << std::endl;
    } catch (const TriangleException& e) {
        std::cout << "[FAIL]" << std::endl;
        failed = true;
        e.print();
    }

    std::cout << std::endl;

    std::cout << "test 2: invalid triangle inequality" << std::endl;
    try {
        Triangle t(1, 2, 5);
        std::cout << "Object: " << t << std::endl;
        std::cout << "[FAIL]" << std::endl;
        failed = true;
    } catch (const TriangleException& e) {
        std::cout << "[SUCCESS]" << std::endl;
        e.print();
    }

    std::cout << std::endl;

    std::cout << "test 3: invalid side" << std::endl;
    try {
        Triangle t(0, 4, 5);
        std::cout << "Object: " << t << std::endl;
        std::cout << "[FAIL] Exception was expected" << std::endl;
        failed = true;
    } catch (const TriangleException& e) {
        std::cout << "[SUCCESS]" << std::endl;
        e.print();
    }

    std::cout << std::endl;

    std::cout << "test 4: setter + invalid side" << std::endl;
    try {
        Triangle t(5, 6, 7);
        std::cout << "Object: " << t << std::endl;
        std::cout << "Setting c = 20" << std::endl;
        t.setC(20);
        std::cout << "New object: " << t << std::endl;
        std::cout << "[FAIL]" << std::endl;
        failed = true;
    } catch (const TriangleException& e) {
        std::cout << "[SUCCESS]" << std::endl;
        e.print();
    }

    std::cout << std::endl;

    if (failed) {
        std::cout << "SOME TESTS FAILED" << std::endl;
    } else {
        std::cout << "ALL GOOD" << std::endl;
    }

    return 0;
}
