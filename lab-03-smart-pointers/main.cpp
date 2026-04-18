#include <iostream>
#include <utility>

#include "unique_ptr.h"
#include "shared_ptr.h"

struct Student {
    int id;

    void print() {
        std::cout << "id = " << id << std::endl;
    }
};

int main() {
    std::cout << "----- MyUnique -----" << std::endl;

    MyUnique<int> u1(new int(42));
    std::cout << "*u1 = " << *u1 << std::endl;
    std::cout << "u1.get() = " << u1.get() << std::endl;

    MyUnique<int> u2(std::move(u1));
    std::cout << "after move constructor:" << std::endl;
    std::cout << "u1 is " << (u1.get() ? "not null" : "null") << std::endl;
    std::cout << "*u2 = " << *u2 << std::endl;

    MyUnique<int> u3(new int(100));
    u3 = std::move(u2);
    std::cout << "after move assignment:" << std::endl;
    std::cout << "u2 is " << (u2.get() ? "not null" : "null") << std::endl;
    std::cout << "*u3 = " << *u3 << std::endl;

    MyUnique<Student> u4(new Student{7});
    std::cout << "operator-> for MyUnique: ";
    u4->print();

    std::cout << std::endl;
    std::cout << "----- MyShared -----" << std::endl;

    MyShared<int> s1(new int(10));
    std::cout << "*s1 = " << *s1 << std::endl;
    std::cout << "s1 use_count = " << s1.use_count() << std::endl;

    MyShared<int> s2(s1);
    std::cout << "after copy constructor:" << std::endl;
    std::cout << "*s2 = " << *s2 << std::endl;
    std::cout << "s1 use_count = " << s1.use_count() << std::endl;
    std::cout << "s2 use_count = " << s2.use_count() << std::endl;

    *s2 = 55;
    std::cout << "after change through s2:" << std::endl;
    std::cout << "*s1 = " << *s1 << std::endl;
    std::cout << "*s2 = " << *s2 << std::endl;

    MyShared<int> s3;
    s3 = s2;
    std::cout << "after copy assignment:" << std::endl;
    std::cout << "s1 use_count = " << s1.use_count() << std::endl;
    std::cout << "s2 use_count = " << s2.use_count() << std::endl;
    std::cout << "s3 use_count = " << s3.use_count() << std::endl;

    MyShared<int> s4(std::move(s3));
    std::cout << "after move constructor:" << std::endl;
    std::cout << "s3 is " << (s3.get() ? "not null" : "null") << std::endl;
    std::cout << "*s4 = " << *s4 << std::endl;
    std::cout << "s4 use_count = " << s4.use_count() << std::endl;

    MyShared<Student> s5(new Student{25});
    std::cout << "operator-> for MyShared: ";
    s5->print();
    std::cout << "s5 use_count = " << s5.use_count() << std::endl;

    return 0;
}
