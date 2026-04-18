#include "string.hpp"

#include <stdexcept>
#include <utility>
#include <ostream>

size_t String::StrLen(const char* s) {
  if (s == nullptr) {
    return 0;
  }

  size_t len = 0;
  while (s[len] != '\0') {
    ++len;
  }
  return len;
}

void String::StrCopy(char* dst, const char* src) {
  if (dst == nullptr || src == nullptr) {
    return;
  }

  while (*src != '\0') {
    *dst = *src;
    ++dst;
    ++src;
  }
  *dst = '\0';
}

int String::StrCmp(const char* lhs, const char* rhs) {
  if (lhs == nullptr && rhs == nullptr) {
    return 0;
  }
  if (lhs == nullptr) {
    return -1;
  }
  if (rhs == nullptr) {
    return 1;
  }

  while (*lhs != '\0' && *rhs != '\0' && *lhs == *rhs) {
    ++lhs;
    ++rhs;
  }

  return static_cast<unsigned char>(*lhs) - static_cast<unsigned char>(*rhs);
}

String::String() : Data(new char[1]{'\0'}) {}

String::String(const String& rhs) : Data(new char[StrLen(rhs.Data) + 1]) {
  StrCopy(Data, rhs.Data);
}

String::String(String&& rhs) noexcept : Data(rhs.Data) {
  rhs.Data = new char[1]{'\0'};
}

String::String(const char* data) : Data(new char[StrLen(data) + 1]) {
  if (data == nullptr) {
    Data[0] = '\0';
  } else {
    StrCopy(Data, data);
  }
}

String::~String() {
  delete[] Data;
}

String& String::operator=(const String& rhs) {
  if (this != &rhs) {
    String temp(rhs);
    swap(temp);
  }
  return *this;
}

String& String::operator=(String&& rhs) noexcept {
  if (this != &rhs) {
    delete[] Data;
    Data = rhs.Data;
    rhs.Data = new char[1]{'\0'};
  }
  return *this;
}

String& String::operator+=(const String& rhs) {
  const size_t left_size = Size();
  const size_t right_size = rhs.Size();

  char* new_data = new char[left_size + right_size + 1];

  for (size_t i = 0; i < left_size; ++i) {
    new_data[i] = Data[i];
  }
  for (size_t i = 0; i < right_size; ++i) {
    new_data[left_size + i] = rhs.Data[i];
  }
  new_data[left_size + right_size] = '\0';

  delete[] Data;
  Data = new_data;
  return *this;
}

String& String::operator*=(unsigned int m) {
  const size_t old_size = Size();

  if (m == 0 || old_size == 0) {
    delete[] Data;
    Data = new char[1]{'\0'};
    return *this;
  }

  char* new_data = new char[old_size * m + 1];

  for (unsigned int block = 0; block < m; ++block) {
    for (size_t i = 0; i < old_size; ++i) {
      new_data[block * old_size + i] = Data[i];
    }
  }
  new_data[old_size * m] = '\0';

  delete[] Data;
  Data = new_data;
  return *this;
}

bool String::operator==(const String& rhs) const {
  return StrCmp(Data, rhs.Data) == 0;
}

bool String::operator<(const String& rhs) const {
  return StrCmp(Data, rhs.Data) < 0;
}

size_t String::Find(const String& substr) const {
  const size_t text_size = Size();
  const size_t sub_size = substr.Size();

  if (sub_size == 0) {
    return 0;
  }
  if (sub_size > text_size) {
    return static_cast<size_t>(-1);
  }

  for (size_t pos = 0; pos + sub_size <= text_size; ++pos) {
    bool equal = true;
    for (size_t j = 0; j < sub_size; ++j) {
      if (Data[pos + j] != substr.Data[j]) {
        equal = false;
        break;
      }
    }
    if (equal) {
      return pos;
    }
  }

  return static_cast<size_t>(-1);
}

void String::Replace(char oldSymbol, char newSymbol) {
  for (size_t i = 0; i < Size(); ++i) {
    if (Data[i] == oldSymbol) {
      Data[i] = newSymbol;
    }
  }
}

size_t String::Size() const {
  return StrLen(Data);
}

bool String::Empty() const {
  return Size() == 0;
}

char String::operator[](size_t index) const {
  if (index >= Size()) {
    throw std::out_of_range("String index out of range");
  }
  return Data[index];
}

char& String::operator[](size_t index) {
  if (index >= Size()) {
    throw std::out_of_range("String index out of range");
  }
  return Data[index];
}

void String::RTrim(char symbol) {
  size_t len = Size();
  while (len > 0 && Data[len - 1] == symbol) {
    --len;
  }
  Data[len] = '\0';
}

void String::LTrim(char symbol) {
  size_t start = 0;
  const size_t len = Size();

  while (start < len && Data[start] == symbol) {
    ++start;
  }

  if (start == 0) {
    return;
  }

  size_t write_index = 0;
  while (start + write_index <= len) {
    Data[write_index] = Data[start + write_index];
    ++write_index;
  }
}

void String::swap(String& oth) noexcept {
  std::swap(Data, oth.Data);
}

std::ostream& operator<<(std::ostream& out, const String& str) {
  out << str.Data;
  return out;
}

String operator+(const String& a, const String& b) {
  String result(a);
  result += b;
  return result;
}

String operator*(const String& a, unsigned int b) {
  String result(a);
  result *= b;
  return result;
}

bool operator!=(const String& a, const String& b) {
  return !(a == b);
}

bool operator>(const String& a, const String& b) {
  return b < a;
}
