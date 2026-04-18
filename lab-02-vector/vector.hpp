#pragma once

#include <cstddef>

template <class T>
class vector {
 private:
  T* _data;
  size_t _size;
  size_t _capacity;

 public:
  using value_type = T;

  vector();
  vector(const vector& other);
  vector(size_t len, const T& value);
  ~vector();

  vector& operator=(const vector& other);

  T& operator[](size_t index);
  const T& operator[](size_t index) const;

  T& at(size_t index);
  const T& at(size_t index) const;

  T& front();
  const T& front() const;

  T& back();
  const T& back() const;

  T* data();
  const T* data() const;

  T* begin();
  const T* begin() const;

  T* end();
  const T* end() const;

  bool empty() const;
  size_t size() const;
  size_t capacity() const;

  void reserve(size_t new_capacity);
  void clear();
  void insert(size_t index, const T& value);
  void push_back(const T& value);
  void pop_back();
  void swap(vector& other);
};
