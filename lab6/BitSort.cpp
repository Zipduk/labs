#include "BitSort.h"
#include <limits>

const unsigned int signMask = 1u << (std::numeric_limits<unsigned int>::digits - 1);

void bitSort(int* arr, int left, int right, unsigned int mask)
{
    if (left >= right || mask == 0) {
        return;
    }
    unsigned int leftBit = (mask == signMask) ? mask : 0u;
    int i = left;
    int j = right;

    while (i <= j) {
        while (i <= j && (static_cast<unsigned int>(arr[i]) & mask) == leftBit) {
            i++;
        }
        while (i <= j && (static_cast<unsigned int>(arr[j]) & mask) != leftBit) {
            j--;
        }
        if (i < j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    bitSort(arr, left, j, mask >> 1);
    bitSort(arr, i, right, mask >> 1);
}

void bitSort(int* arr, int n)
{
    if (arr == nullptr || n <= 1) {
        return;
    }
    bitSort(arr, 0, n - 1, signMask);
}

bool isSorted(const int* arr, int n)
{
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}