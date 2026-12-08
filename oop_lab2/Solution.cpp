#include <iostream>
#include <string>
#include <utility>
#include <random>

#include "DynamicArray.cpp"


int main()
{
    DynamicArray<int> arr;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-50, 50);

    int len, k ;
    std::cin >> len;
    for (int i = 0; i < len; i++) {
        arr += dist(gen);
    }

    std::cout << arr<< '\n';

    std::cin >> k;
    std::cout << arr[k] << '\n';
    
    return 0;
}