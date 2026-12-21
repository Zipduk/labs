#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include "BitSort.h"

int main()
{
    const std::string files[9] = {
        "data/arr_10000_10.txt",
        "data/arr_10000_1000.txt",
        "data/arr_10000_100000.txt",
        "data/arr_100000_10.txt",
        "data/arr_100000_1000.txt",
        "data/arr_100000_100000.txt",
        "data/arr_1000000_10.txt",
        "data/arr_1000000_1000.txt",
        "data/arr_1000000_100000.txt"
    };
    const int runs = 3;

    std::ofstream report("report.txt");
    if (!report.is_open()) {
        std::cout << "Cannot create report.txt\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(3);
    report << std::fixed << std::setprecision(3);
    report << "Bit sort | Time in milliseconds\n\n";
    report << "File | Size | Run 1 | Run 2 | Run 3 | Average | Check\n\n";

    bool allPassed = true;
    for (int f = 0; f < 9; f++) {
        std::ifstream in(files[f]);
        if (!in.is_open()) {
            std::cout << "Cannot open: " << files[f] << "\n";
            report << files[f] << " | Cannot open file\n";
            allPassed = false;
            continue;
        }

        std::vector<int> original;
        int val;
        bool valid = true;
        while (in >> std::ws && !in.eof()) {
            if (!(in >> val)) {
                valid = false;
                break;
            }
            original.push_back(val);
        }
        if (!valid || in.bad() || original.empty()) {
            std::cout << "Invalid or empty file: " << files[f] << "\n";
            report << files[f] << " | Invalid or empty file\n";
            allPassed = false;
            continue;
        }

        int n = static_cast<int>(original.size());
        double totalMs = 0.0;
        bool sorted = true;
        report << files[f] << " | " << n;

        for (int run = 0; run < runs; run++) {
            std::vector<int> copy = original;
            auto start = std::chrono::steady_clock::now();
            bitSort(copy.data(), n);
            auto end = std::chrono::steady_clock::now();

            std::chrono::duration<double, std::milli> elapsed = end - start;
            totalMs += elapsed.count();
            report << " | " << elapsed.count();
            if (!isSorted(copy.data(), n)) {
                sorted = false;
                allPassed = false;
            }
        }

        double average = totalMs / runs;
        std::cout << files[f] << " | avg: " << average << " ms | "
            << (sorted ? "OK" : "FAIL") << "\n";
        report << " | " << average << " | " << (sorted ? "OK" : "FAIL") << "\n";
    }

    report.close();
    if (!report) {
        std::cout << "Cannot write report.txt\n";
        return 1;
    }
    return allPassed ? 0 : 1;
}