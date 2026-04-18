#include "vector.hpp"

#include <stdexcept>

template <class T>
vector<T>::vector() : _data(nullptr), _size(0), _capacity(0) {}

template <class T>
vector<T>::vector(const vector& other) : _data(nullptr), _size(0), _capacity(0) {
  if (other._size == 0) {
    return;
  }

  _data = new T[other._size];
  _size = other._size;
  _capacity = other._size;

  for (size_t i = 0; i < _size; ++i) {
    _data[i] = other._data[i];
  }
}

template <class T>
vector<T>::vector(size_t len, const T& value) : _data(nullptr), _size(0), _capacity(0) {
  if (len == 0) {
    return;
  }

  _data = new T[len];
  _size = len;
  _capacity = len;

  for (size_t i = 0; i < len; ++i) {
    _data[i] = value;
  }
}

template <class T>
vector<T>::~vector() {
  delete[] _data;
}

template <class T>
vector<T>& vector<T>::operator=(const vector& other) {
  if (this == &other) {
    return *this;
  }

  delete[] _data;
  _data = nullptr;
  _size = 0;
  _capacity = 0;

  if (other._size == 0) {
    return *this;
  }

  _data = new T[other._size];
  _size = other._size;
  _capacity = other._size;

  for (size_t i = 0; i < _size; ++i) {
    _data[i] = other._data[i];
  }

  return *this;
}

template <class T>
T& vector<T>::operator[](size_t index) {
  return _data[index];
}

template <class T>
const T& vector<T>::operator[](size_t index) const {
  return _data[index];
}

template <class T>
T& vector<T>::at(size_t index) {
  if (index >= _size) {
    throw std::out_of_range("index is out of range");
  }
  return _data[index];
}

template <class T>
const T& vector<T>::at(size_t index) const {
  if (index >= _size) {
    throw std::out_of_range("index is out of range");
  }
  return _data[index];
}

template <class T>
T& vector<T>::front() {
  if (_size == 0) {
    throw std::out_of_range("vector is empty");
  }
  return _data[0];
}

template <class T>
const T& vector<T>::front() const {
  if (_size == 0) {
    throw std::out_of_range("vector is empty");
  }
  return _data[0];
}

template <class T>
T& vector<T>::back() {
  if (_size == 0) {
    throw std::out_of_range("vector is empty");
  }
  return _data[_size - 1];
}

template <class T>
const T& vector<T>::back() const {
  if (_size == 0) {
    throw std::out_of_range("vector is empty");
  }
  return _data[_size - 1];
}

template <class T>
T* vector<T>::data() {
  return _data;
}

template <class T>
const T* vector<T>::data() const {
  return _data;
}

template <class T>
T* vector<T>::begin() {
  return _data;
}

template <class T>
const T* vector<T>::begin() const {
  return _data;
}

template <class T>
T* vector<T>::end() {
  return _data + _size;
}

template <class T>
const T* vector<T>::end() const {
  return _data + _size;
}

template <class T>
bool vector<T>::empty() const {
  return _size == 0;
}

template <class T>
size_t vector<T>::size() const {
  return _size;
}

template <class T>
size_t vector<T>::capacity() const {
  return _capacity;
}

template <class T>
void vector<T>::reserve(size_t new_capacity) {
  if (new_capacity <= _capacity) {
    return;
  }

  T* new_data = new T[new_capacity];

  for (size_t i = 0; i < _size; ++i) {
    new_data[i] = _data[i];
  }

  delete[] _data;
  _data = new_data;
  _capacity = new_capacity;
}

template <class T>
void vector<T>::clear() {
  for (size_t i = 0; i < _size; ++i) {
    _data[i] = T();
  }
  _size = 0;
}

template <class T>
void vector<T>::insert(size_t index, const T& value) {
  if (index > _size) {
    throw std::out_of_range("index is out of range");
  }

  if (_size == _capacity) {
    if (_capacity == 0) {
      reserve(1);
    } else {
      reserve(_capacity * 2);
    }
  }

  for (size_t i = _size; i > index; --i) {
    _data[i] = _data[i - 1];
  }

  _data[index] = value;
  ++_size;
}

template <class T>
void vector<T>::push_back(const T& value) {
  if (_size == _capacity) {
    if (_capacity == 0) {
      reserve(1);
    } else {
      reserve(_capacity * 2);
    }
  }

  _data[_size] = value;
  ++_size;
}

template <class T>
void vector<T>::pop_back() {
  if (_size == 0) {
    throw std::out_of_range("vector is empty");
  }

  _data[_size - 1] = T();
  --_size;
}

template <class T>
void vector<T>::swap(vector& other) {
  T* temp_data = _data;
  _data = other._data;
  other._data = temp_data;

  size_t temp_size = _size;
  _size = other._size;
  other._size = temp_size;

  size_t temp_capacity = _capacity;
  _capacity = other._capacity;
  other._capacity = temp_capacity;
}
