#include "HeapSort.h"


void siftDown(int* array, int nElements, int rootIndex)
{
    if (array == nullptr || nElements <= 1 || rootIndex < 0 || rootIndex >= nElements) {
        return;
    }

    int currentIndex = rootIndex;
    int childIndex = 2 * currentIndex + 1;
    int savedValue = array[currentIndex];
    bool isDone = false;

    while (childIndex < nElements && !isDone) {
        if (childIndex + 1 < nElements && array[childIndex + 1] > array[childIndex]) {
            childIndex++;
        }

        if (array[childIndex] > savedValue) {
            array[currentIndex] = array[childIndex];
            currentIndex = childIndex;
            childIndex = 2 * currentIndex + 1;
        }
        else {
            isDone = true;
        }
    }

    array[currentIndex] = savedValue;
}


void heapSort(int* array, int nElements)
{
    if (array == nullptr || nElements <= 1) {
        return;
    }

    for (int i = nElements / 2 - 1; i >= 0; i--) {
        siftDown(array, nElements, i);
    }

    for (int i = nElements - 1; i >= 1; i--) {
        int temp = array[0];
        array[0] = array[i];
        array[i] = temp;

        siftDown(array, i, 0);
    }
}


bool isSorted(const int* array, int nElements)
{
    if (array == nullptr || nElements < 0) {
        return false;
    }

    for (int i = 0; i < nElements - 1; i++) {
        if (array[i] > array[i + 1]) {
            return false;
        }
    }

    return true;
}