#include <iostream>
#include "some_rectangles.h"

int main() {
    Rectangle rect(4, 5);
    Parallelepiped box(4, 5, 6);

    std::cout << "DEFAULT (without pointers):" << std::endl;
    std::cout << "rect.print(): ";
    rect.print();
    std::cout << std::endl;

    std::cout << "box.print(): ";
    box.print();
    std::cout << std::endl;

    std::cout << "rect.print_st(): ";
    rect.print_st();
    std::cout << std::endl;

    std::cout << "box.print_st(): ";
    box.print_st();
    std::cout << std::endl;

    Rectangle* p = &box;

    std::cout << "\nSTATIC:" << std::endl;
    std::cout << "p->print_st(): ";
    p->print_st();
    std::cout << std::endl;

    std::cout << "\nDYNAMIC:" << std::endl;
    std::cout << "p->print(): ";
    p->print();
    std::cout << std::endl;

    return 0;
}
