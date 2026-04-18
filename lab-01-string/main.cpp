#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include "string.hpp"

namespace {
int g_total_checks = 0;
int g_failed_checks = 0;

void printHeader(const std::string& name) {
  std::cout << "\n=== " << name << " ===\n";
}

void printSummary() {
  std::cout << "\nTotal: " << g_total_checks << ", failed: " << g_failed_checks
            << '\n';
  std::cout << (g_failed_checks == 0 ? "ALL OK\n" : "SOME TESTS FAILED\n");
}

void printResult(const std::string& label, bool ok) {
  ++g_total_checks;
  if (!ok) {
    ++g_failed_checks;
  }
  std::cout << label << " -> " << (ok ? "OK" : "NOT OK") << '\n';
}

void checkString(const std::string& label, const String& before,
                 const String& after, const String& expected) {
  std::cout << label << ": [" << before << "] -> [" << after << "]\n";
  printResult("result", after == expected);
}

void checkValue(const std::string& label, long long before, long long after,
                long long expected) {
  std::cout << label << ": " << before << " -> " << after << '\n';
  printResult("result", after == expected);
}

void checkBool(const std::string& label, bool before, bool after,
               bool expected) {
  std::cout << label << ": " << (before ? "true" : "false") << " -> "
            << (after ? "true" : "false") << '\n';
  printResult("result", after == expected);
}

void testConstructAssign() {
  printHeader("Construct / Copy / Assign");

  const char* data = "some string";
  String s0(data);
  String before_s0 = s0;
  s0[0] = 'S';
  checkString("s0", before_s0, s0, String("Some string"));

  String s1(s0);
  String before_s1 = s1;
  s1[5] = 'S';
  checkString("s1", before_s1, s1, String("Some String"));

  String s2;
  s2 = s1;
  String before_s2 = s2;
  s2[0] = 's';
  checkString("s2", before_s2, s2, String("some String"));

  checkString("String(data)", String(data), String(data), String("some string"));
}

void testGetByIndex() {
  printHeader("Index access");

  const String s1("some string");
  checkValue("s1[0]", -1, s1[0], 's');
  checkValue("s1[2]", -1, s1[2], 'm');
  checkValue("s1[5]", -1, s1[5], 's');

  String s2("some string");
  String before = s2;
  s2[2] = 'M';
  s2[5] = s2[0] = 'S';
  checkString("s2", before, s2, String("SoMe String"));
}

void testAppend() {
  printHeader("Append");

  String s1("some");
  String before = s1;
  s1 += " ";
  s1 += String("string");
  checkString("s1", before, s1, String("some string"));

  String s2 = String("some ") + String("string");
  checkString("s2", String("some "), s2, String("some string"));
}

void testReplace() {
  printHeader("Replace");

  String s1("some string");
  String before = s1;
  s1.Replace('s', 'S');
  checkString("s1", before, s1, String("Some String"));
}

void testSizeEmpty() {
  printHeader("Size / Empty");

  String s1("some");
  String s2;

  checkValue("s1.Size()", -1, static_cast<long long>(s1.Size()), 4);
  checkBool("s1.Empty()", true, s1.Empty(), false);
  checkValue("s2.Size()", -1, static_cast<long long>(s2.Size()), 0);
  checkBool("s2.Empty()", false, s2.Empty(), true);
}

void testMultiply() {
  printHeader("Multiply");

  String s1("ABC");
  String before_s1 = s1;
  s1 *= 2;
  checkString("s1", before_s1, s1, String("ABCABC"));

  String base = s1;
  String s2 = s1 * 3;
  checkString("s2", base, s2, String("ABCABCABCABCABCABC"));

  String s3("test");
  String before_s3 = s3;
  s3 *= 0;
  checkString("s3", before_s3, s3, String(""));
}

void testTrim() {
  printHeader("Trim");

  String s(" abc ____");

  String before1 = s;
  s.RTrim('_');
  checkString("RTrim('_')", before1, s, String(" abc "));

  String before2 = s;
  s.LTrim(' ');
  checkString("LTrim(' ')", before2, s, String("abc "));

  String before3 = s;
  s.RTrim(' ');
  checkString("RTrim(' ')", before3, s, String("abc"));
}

void testFind() {
  printHeader("Find");

  String s1("some string");
  checkValue("Find(\" \" )", -1, static_cast<long long>(s1.Find(" ")), 4);
  checkValue("Find(\"str\")", -1, static_cast<long long>(s1.Find("str")), 5);
  checkValue("Find(\"some\")", -1, static_cast<long long>(s1.Find("some")), 0);
  checkValue("Find in 'str stri string'", -1,
             static_cast<long long>(String("str stri string").Find(String("string"))), 9);
  checkValue("Find in 'strinsstring'", -1,
             static_cast<long long>(String("strinsstring").Find(String("string"))), 6);
  checkValue("Find not found", -1,
             static_cast<long long>(s1.Find("not found")),
             static_cast<long long>(static_cast<size_t>(-1)));
}

void testStream() {
  printHeader("Stream");

  std::stringstream stream;
  stream << String("some string") << " and " << String("stream");
  std::string result = stream.str();
  std::cout << "stream: [] -> [" << result << "]\n";
  printResult("result", result == "some string and stream");
}

void testSwap() {
  printHeader("Swap");

  String s0("some string");
  String s1("other string");
  std::cout << "before: s0=[" << s0 << "], s1=[" << s1 << "]\n";
  s0.swap(s1);
  std::cout << "after:  s0=[" << s0 << "], s1=[" << s1 << "]\n";
  printResult("s0", s0 == String("other string"));
  printResult("s1", s1 == String("some string"));
}

void testMoveConstructor() {
  printHeader("Move constructor");

  String source("move me");
  std::cout << "before: source=[" << source << "]\n";
  String moved(std::move(source));
  std::cout << "after:  moved=[" << moved << "], source=[" << source << "]\n";
  printResult("moved", moved == String("move me"));
  printResult("source empty", source.Empty());
}

void testMoveAssignment() {
  printHeader("Move assignment");

  String source("assignment move");
  String target("old value");
  std::cout << "before: source=[" << source << "], target=[" << target << "]\n";
  target = std::move(source);
  std::cout << "after:  source=[" << source << "], target=[" << target << "]\n";
  printResult("target", target == String("assignment move"));
  printResult("source empty", source.Empty());
}

}  // namespace

int main() {
  std::cout << "Running String tests...\n";

  testConstructAssign();
  testGetByIndex();
  testAppend();
  testReplace();
  testSizeEmpty();
  testMultiply();
  testTrim();
  testFind();
  testStream();
  testSwap();
  testMoveConstructor();
  testMoveAssignment();

  printSummary();
  return g_failed_checks == 0 ? 0 : 1;
}
