#include "QuickSort.h"


void quickSort(int* arr, int left, int right)
{
    if (left >= right) {
        return;
    }
    int i = left;
    int j = right;
    int pivot = arr[(left + right) / 2];
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) {
        quickSort(arr, left, j);
    }
    if (i < right) {
        quickSort(arr, i, right);
    }
}


void quickSort(int* arr, int n)
{
    if (arr == nullptr || n <= 1) {
        return;
    }
    quickSort(arr, 0, n - 1);
}


bool isSorted(const int* arr, int n)
{
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}