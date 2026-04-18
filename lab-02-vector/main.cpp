#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <string>

#include "vector.cpp"

template <class T>
void print_vector(const vector<T>& v, const std::string& name) {
  std::cout << name << " = [";
  for (size_t i = 0; i < v.size(); ++i) {
    std::cout << v[i];
    if (i + 1 < v.size()) {
      std::cout << ", ";
    }
  }
  std::cout << "]";
  std::cout << "  size=" << v.size() << ", capacity=" << v.capacity() << "\n";
}

void print_ok(const std::string& name) {
  std::cout << name << ": OK\n\n";
}

void test_constructors() {
  std::cout << "=== constructors ===\n";

  vector<int> a;
  assert(a.size() == 0);
  assert(a.capacity() == 0);
  assert(a.empty());
  print_vector(a, "default vector");

  vector<int> b(3, 7);
  assert(b.size() == 3);
  assert(b[0] == 7 && b[1] == 7 && b[2] == 7);
  print_vector(b, "fill constructor");

  vector<int> c(b);
  c[0] = 100;
  assert(b[0] == 7);
  assert(c[0] == 100);
  print_vector(b, "original after copy");
  print_vector(c, "copy after change");

  print_ok("constructors");
}

void test_assignment() {
  std::cout << "=== assignment ===\n";

  vector<int> a(4, 5);
  vector<int> b;

  b = a;
  b[1] = 99;

  assert(a[1] == 5);
  assert(b[1] == 99);

  print_vector(a, "a");
  print_vector(b, "b after assignment and change");

  b = b;
  assert(b.size() == 4);

  print_ok("assignment");
}

void test_access() {
  std::cout << "=== access ===\n";

  vector<int> a;
  a.push_back(10);
  a.push_back(20);
  a.push_back(30);

  assert(a[0] == 10);
  assert(a.at(1) == 20);
  assert(a.front() == 10);
  assert(a.back() == 30);
  assert(a.data()[2] == 30);

  print_vector(a, "a");
  std::cout << "front = " << a.front() << "\n";
  std::cout << "back = " << a.back() << "\n";
  std::cout << "at(1) = " << a.at(1) << "\n";

  bool threw = false;
  try {
    a.at(10);
  } catch (const std::out_of_range&) {
    threw = true;
    std::cout << "at(10): out_of_range caught\n";
  }
  assert(threw);

  print_ok("access");
}

void test_capacity() {
  std::cout << "=== capacity ===\n";

  vector<int> a;
  a.reserve(10);
  assert(a.capacity() == 10);
  assert(a.size() == 0);
  print_vector(a, "after reserve(10)");

  a.reserve(5);
  assert(a.capacity() == 10);
  print_vector(a, "after reserve(5)");

  for (int i = 0; i < 8; ++i) {
    a.push_back(i);
  }

  assert(a.size() == 8);
  assert(a.capacity() >= 8);
  print_vector(a, "after push_back 0..7");

  print_ok("capacity");
}

void test_insert_push_pop_clear() {
  std::cout << "=== insert / push_back / pop_back / clear ===\n";

  vector<int> a;

  a.push_back(1);
  a.push_back(2);
  a.push_back(4);
  print_vector(a, "after push_back");

  a.insert(2, 3);
  a.insert(0, 0);
  a.insert(a.size(), 5);

  for (size_t i = 0; i < a.size(); ++i) {
    assert(a[i] == static_cast<int>(i));
  }
  print_vector(a, "after insert");

  a.pop_back();
  assert(a.back() == 4);
  print_vector(a, "after pop_back");

  size_t old_capacity = a.capacity();
  a.clear();
  assert(a.size() == 0);
  assert(a.capacity() == old_capacity);
  print_vector(a, "after clear");

  bool threw = false;
  try {
    a.pop_back();
  } catch (const std::out_of_range&) {
    threw = true;
    std::cout << "pop_back() from empty vector: out_of_range caught\n";
  }
  assert(threw);

  print_ok("insert push_back pop_back clear");
}

void test_swap() {
  std::cout << "=== swap ===\n";

  vector<int> a;
  a.push_back(1);
  a.push_back(2);

  vector<int> b;
  b.push_back(10);
  b.push_back(20);
  b.push_back(30);

  std::cout << "before swap:\n";
  print_vector(a, "a");
  print_vector(b, "b");

  a.swap(b);

  assert(a.size() == 3);
  assert(b.size() == 2);
  assert(a[0] == 10 && a[2] == 30);
  assert(b[0] == 1 && b[1] == 2);

  std::cout << "after swap:\n";
  print_vector(a, "a");
  print_vector(b, "b");

  print_ok("swap");
}

void test_algorithms() {
  std::cout << "=== stl algorithms ===\n";

  vector<int> a;
  a.push_back(5);
  a.push_back(1);
  a.push_back(4);
  a.push_back(2);
  a.push_back(3);
  print_vector(a, "before sort");

  std::sort(a.begin(), a.end());
  assert(a[0] == 1);
  assert(a[4] == 5);
  print_vector(a, "after sort");

  int* it = std::find_if(a.begin(), a.end(), [](int x) { return x > 3; });
  assert(it != a.end());
  assert(*it == 4);
  std::cout << "first element > 3 = " << *it << "\n";

  vector<int> even;
  std::copy_if(a.begin(), a.end(), std::back_inserter(even), [](int x) {
    return x % 2 == 0;
  });

  assert(even.size() == 2);
  assert(even[0] == 2);
  assert(even[1] == 4);
  print_vector(even, "even numbers");

  print_ok("stl algorithms");
}

void test_string() {
  std::cout << "=== string type ===\n";

  vector<std::string> a;
  a.push_back("one");
  a.push_back("two");
  a.insert(1, "middle");

  assert(a.size() == 3);
  assert(a[0] == "one");
  assert(a[1] == "middle");
  assert(a[2] == "two");

  print_vector(a, "string vector");

  print_ok("string type");
}

int main() {
  test_constructors();
  test_assignment();
  test_access();
  test_capacity();
  test_insert_push_pop_clear();
  test_swap();
  test_algorithms();
  test_string();

  std::cout << "ALL TESTS PASSED\n";
  return 0;
}
