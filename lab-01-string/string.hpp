#pragma once

#include <cstddef>
#include <iosfwd>

class String {
 private:
  char* Data;

  static size_t StrLen(const char* s);
  static void StrCopy(char* dst, const char* src);
  static int StrCmp(const char* lhs, const char* rhs);

 public:
  ~String();
  String();
  String(const String& rhs);
  String(String&& rhs) noexcept;
  String(const char* data);

  String& operator=(const String& rhs);
  String& operator=(String&& rhs) noexcept;

  String& operator+=(const String& rhs);
  String& operator*=(unsigned int m);

  bool operator==(const String& rhs) const;
  bool operator<(const String& rhs) const;

  size_t Find(const String& substr) const;
  void Replace(char oldSymbol, char newSymbol);
  size_t Size() const;
  bool Empty() const;

  char operator[](size_t index) const;
  char& operator[](size_t index);

  void RTrim(char symbol);
  void LTrim(char symbol);

  void swap(String& oth) noexcept;

  friend std::ostream& operator<<(std::ostream& out, const String& str);
};

String operator+(const String& a, const String& b);
String operator*(const String& a, unsigned int b);

bool operator!=(const String& a, const String& b);
bool operator>(const String& a, const String& b);
