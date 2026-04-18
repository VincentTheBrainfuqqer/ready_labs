#include "car.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <vector>

template <typename T>
void print(const T& stl, std::ostream& out, char del = '\n') {
    for (const auto& i : stl) {
        out << i << del;
    }
}

int main() {
    std::list<Car> cars;

    std::ifstream in("input.txt");
    if (!in) {
        in.open("../input.txt");
    }
    if (!in) {
        in.open("../../input.txt");
    }
    if (!in) {
        std::cerr << "error opening input.txt" << std::endl;
        return 52;
    }

    Car temp("temp", 0, 0, 0, 0, 0);
    while (in >> temp) {
        cars.push_back(temp);
    }
    in.close();

    std::cout << "Source list:" << std::endl;
    print(cars, std::cout);

    std::vector<Car> copied;
    std::copy(cars.begin(), cars.end(), std::back_inserter(copied));

    std::cout << std::endl;
    std::cout << "Copied vector:" << std::endl;
    print(copied, std::cout);

    std::list<Car> sortedCars = cars;
    sortedCars.sort();

    std::cout << std::endl;
    std::cout << "Sorted list by model:" << std::endl;
    print(sortedCars, std::cout);

    std::ofstream out("output.txt");
    if (!out) {
        out.open("../output.txt");
    }
    if (!out) {
        out.open("../../output.txt");
    }
    if (!out) {
        std::cerr << "error opening output.txt" << std::endl;
        return 52;
    }

    out << "Source list:" << '\n';
    print(cars, out);
    out << '\n';

    out << '\n' << "Copied vector:" << '\n';
    print(copied, out);
    out << '\n';

    out << '\n' << "Sorted list by model:" << '\n';
    print(sortedCars, out);

    out.close();
    return 0;
}
