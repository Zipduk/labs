#include <iostream>
#include <string>
#include <utility>
#include <random>

#include "DynamicArray.cpp"


int main()
{
    DynamicArray<int> arr,arr2;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-50, 50);

    int len,len2, k ;
    std::cin >> len;
    for (int i = 0; i < len; i++) {
        arr += dist(gen);
    }
    std::cout << arr << '\n';

    std::cin >> len2;
    for (int i = 0; i < len2; i++) {
        arr2 += dist(gen);
    }

    std::cout << arr2<< '\n';

    int lenc = len;
    if (len > len2) lenc = len2;

    for (int i=0; i < len;i++) {
        int a = arr[i];
        for (int j = 0; j < len2; j++) {
            if (a == arr2[j]) {
                std::cout << arr[i] << ' ';
                break;
            }
       }
    }
    
    return 0;
}