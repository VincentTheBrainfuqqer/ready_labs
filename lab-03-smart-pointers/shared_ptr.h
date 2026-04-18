#pragma once

#include <stdexcept>
#include <utility>

template<class T>
class MyShared {
private:
    T* p;
    int* count;

    void release() {
        if (count != nullptr) {
            --(*count);
            if (*count == 0) {
                delete p;
                delete count;
            }
        }
    }

public:
    explicit MyShared(T* ptr = nullptr) : p(ptr), count(nullptr) {
        if (p != nullptr) {
            count = new int(1);
        }
    }

    ~MyShared() {
        release();
    }

    MyShared(const MyShared& other) : p(other.p), count(other.count) {
        if (count != nullptr) {
            ++(*count);
        }
    }

    MyShared(MyShared&& other) noexcept : p(other.p), count(other.count) {
        other.p = nullptr;
        other.count = nullptr;
    }

    MyShared& operator=(const MyShared& other) {
        if (this != &other) {
            release();
            p = other.p;
            count = other.count;
            if (count != nullptr) {
                ++(*count);
            }
        }
        return *this;
    }

    MyShared& operator=(MyShared&& other) noexcept {
        if (this != &other) {
            release();
            p = other.p;
            count = other.count;
            other.p = nullptr;
            other.count = nullptr;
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

    int use_count() const {
        if (count == nullptr) {
            return 0;
        }
        return *count;
    }
};
