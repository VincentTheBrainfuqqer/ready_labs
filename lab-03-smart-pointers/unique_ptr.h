#pragma once

#include <stdexcept>
#include <utility>

template<class T>
class MyUnique {
private:
    T* p;

public:
    explicit MyUnique(T* ptr = nullptr) : p(ptr) {}

    ~MyUnique() {
        delete p;
    }

    MyUnique(const MyUnique& other) = delete;

    MyUnique(MyUnique&& other) noexcept : p(other.p) {
        other.p = nullptr;
    }

    MyUnique& operator=(const MyUnique& other) = delete;

    MyUnique& operator=(MyUnique&& other) noexcept {
        if (this != &other) {
            delete p;
            p = other.p;
            other.p = nullptr;
        }
        return *this;
    }

    T* get() const {
        return p;
    }

    T& operator*() {
        if (p == nullptr) {
            throw std::runtime_error("pointer is null");
        }
        return *p;
    }

    T* operator->() {
        return p;
    }
};
