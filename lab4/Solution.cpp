#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <exception>
#include "HeapSort.h"


const int N_RUNS = 3;
const int N_FILES = 9;


int main()
{
    try {
        const std::string fileNames[N_FILES] = {
            "arr_10000_10.txt",
            "arr_10000_1000.txt",
            "arr_10000_100000.txt",
            "arr_100000_10.txt",
            "arr_100000_1000.txt",
            "arr_100000_100000.txt",
            "arr_1000000_10.txt",
            "arr_1000000_1000.txt",
            "arr_1000000_100000.txt"
        };

        for (int i = 0; i < N_FILES; i++) {
            std::ifstream inputFile("data/" + fileNames[i]);
            if (!inputFile.is_open()) {
                std::cout << fileNames[i] << ": file open error" << std::endl;
                continue;
            }

            std::vector<int> originalData;
            int value = 0;
            while (inputFile >> value) {
                originalData.push_back(value);
            }

            int nElements = static_cast<int>(originalData.size());
            double totalTimeMs = 0.0;
            bool isOk = true;

            for (int run = 0; run < N_RUNS; run++) {
                std::vector<int> workingData = originalData;

                auto startTime = std::chrono::steady_clock::now();
                heapSort(workingData.data(), nElements);
                auto endTime = std::chrono::steady_clock::now();

                std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
                totalTimeMs += elapsed.count();

                if (!isSorted(workingData.data(), nElements)) {
                    isOk = false;
                }
            }

            std::cout << fileNames[i] << " | elements: " << nElements
                << " | avg time: " << (totalTimeMs / N_RUNS) << " ms"
                << " | " << (isOk ? "SORTED" : "FAIL") << std::endl;
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Unknown error" << std::endl;
        return 1;
    }

    return 0;
}