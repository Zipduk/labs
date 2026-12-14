#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include "QuickSort.h"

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

    for (int f = 0; f < 9; f++) {
        std::ifstream in(files[f]);
        if (!in.is_open()) {
            std::cout << "Cannot open: " << files[f] << "\n";
            continue;
        }

        std::vector<int> original;
        int val = 0;
        while (in >> val) {
            original.push_back(val);
        }
        in.close();

        double totalMs = 0.0;
        bool sorted = true;

        for (int run = 0; run < 3; run++) {
            std::vector<int> copy = original;
            auto start = std::chrono::high_resolution_clock::now();
            quickSort(copy.data(), static_cast<int>(copy.size()));
            auto end = std::chrono::high_resolution_clock::now();

            std::chrono::duration<double, std::milli> elapsed = end - start;
            totalMs += elapsed.count();

            if (!isSorted(copy.data(), static_cast<int>(copy.size()))) {
                sorted = false;
            }
        }

        std::cout << files[f] << " | avg: " << (totalMs / 3.0) << " ms | "
            << (sorted ? "OK" : "FAIL") << "\n";
    }

    return 0;
}