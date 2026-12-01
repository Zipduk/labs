#include "DynamicArray.h"


template<class T>
DynamicArray<T>::DynamicArray()
{
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}


template<class T>
DynamicArray<T>::DynamicArray(const T* array, int nElements)
{
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
    if (array != nullptr && nElements > 0) {
        data_ = new T[nElements];
        size_ = nElements;
        capacity_ = nElements;
        for (int i = 0; i < nElements; i++) {
            data_[i] = array[i];
        }
    }
}


template<class T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
{
    data_ = nullptr;
    size_ = other.size_;
    capacity_ = other.size_;
    if (size_ > 0) {
        data_ = new T[capacity_];
        for (int i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }
}


template<class T>
DynamicArray<T>::DynamicArray(DynamicArray&& other)
{
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}


template<class T>
DynamicArray<T>::~DynamicArray()
{
    delete[] data_;
}


template<class T>
int DynamicArray<T>::getSize() const
{
    return size_;
}


template<class T>
void DynamicArray<T>::swap(DynamicArray& other)
{
    T* tempData = data_;
    data_ = other.data_;
    other.data_ = tempData;

    int tempSize = size_;
    size_ = other.size_;
    other.size_ = tempSize;

    int tempCapacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tempCapacity;
}


template<class T>
int DynamicArray<T>::find(const T& value) const
{
    for (int i = 0; i < size_; i++) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}


template<class T>
void DynamicArray<T>::sort()
{
    for (int i = 0; i < size_ - 1; i++) {
        for (int j = 0; j < size_ - 1 - i; j++) {
            if (data_[j + 1] < data_[j]) {
                T temp = data_[j];
                data_[j] = data_[j + 1];
                data_[j + 1] = temp;
            }
        }
    }
}


template<class T>
bool DynamicArray<T>::insert(int index, const T& value)
{
    if (index < 0 || index > size_) {
        return false;
    }
    T copy = value;
    if (size_ == capacity_) {
        if (capacity_ == 0) {
            changeCapacity(MIN_CAPACITY);
        }
        else {
            changeCapacity(capacity_ * 2);
        }
    }
    for (int i = size_; i > index; i--) {
        data_[i] = data_[i - 1];
    }
    data_[index] = copy;
    size_++;
    return true;
}


template<class T>
bool DynamicArray<T>::removeAt(int index)
{
    if (index < 0 || index >= size_) {
        return false;
    }
    for (int i = index; i < size_ - 1; i++) {
        data_[i] = data_[i + 1];
    }
    size_--;
    if (capacity_ > MIN_CAPACITY && size_ < capacity_ / 4) {
        changeCapacity(capacity_ / 2);
    }
    return true;
}


template<class T>
bool DynamicArray<T>::removeValue(const T& value)
{
    int index = find(value);
    if (index == -1) {
        return false;
    }
    return removeAt(index);
}


template<class T>
void DynamicArray<T>::removeAll(const T& value)
{
    int nKept = 0;
    for (int i = 0; i < size_; i++) {
        if (!(data_[i] == value)) {
            data_[nKept] = data_[i];
            nKept++;
        }
    }
    size_ = nKept;
    if (capacity_ > MIN_CAPACITY && size_ < capacity_ / 4) {
        changeCapacity(capacity_ / 2);
    }
}


template<class T>
int DynamicArray<T>::findMax() const
{
    if (size_ == 0) {
        return -1;
    }
    int maxIndex = 0;
    for (int i = 1; i < size_; i++) {
        if (data_[maxIndex] < data_[i]) {
            maxIndex = i;
        }
    }
    return maxIndex;
}


template<class T>
int DynamicArray<T>::findMin() const
{
    if (size_ == 0) {
        return -1;
    }
    int minIndex = 0;
    for (int i = 1; i < size_; i++) {
        if (data_[i] < data_[minIndex]) {
            minIndex = i;
        }
    }
    return minIndex;
}


template<class T>
typename DynamicArray<T>::Iterator
DynamicArray<T>::begin()
{
    return data_;
}


template<class T>
typename DynamicArray<T>::Iterator
DynamicArray<T>::end()
{
    return data_ + size_;
}


template<class T>
typename DynamicArray<T>::ConstIterator
DynamicArray<T>::begin() const
{
    return data_;
}


template<class T>
typename DynamicArray<T>::ConstIterator
DynamicArray<T>::end() const
{
    return data_ + size_;
}


template<class T>
void DynamicArray<T>::insert(Iterator position, const T& value)
{
    insert(static_cast<int>(position - data_), value);
}


template<class T>
void DynamicArray<T>::remove(Iterator position)
{
    removeAt(static_cast<int>(position - data_));
}


template<class T>
void DynamicArray<T>::remove(Iterator first, Iterator last)
{
    int from = static_cast<int>(first - data_);
    int to = static_cast<int>(last - data_);
    if (from < 0 || from >= to || to > size_) {
        return;
    }
    int nRemoved = to - from;
    for (int i = to; i < size_; i++) {
        data_[i - nRemoved] = data_[i];
    }
    size_ = size_ - nRemoved;
    if (capacity_ > MIN_CAPACITY && size_ < capacity_ / 4) {
        changeCapacity(capacity_ / 2);
    }
}


template<class T>
T& DynamicArray<T>::operator[](int index)
{
    if (index < 0 || index >= size_) {
        throw IndexException();
    }
    return data_[index];
}


template<class T>
const T& DynamicArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size_) {
        throw IndexException();
    }
    return data_[index];
}


template<class T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other)
{
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.size_;
        data_ = nullptr;
        if (size_ > 0) {
            data_ = new T[capacity_];
            for (int i = 0; i < size_; i++) {
                data_[i] = other.data_[i];
            }
        }
    }
    return *this;
}


template<class T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& other)
{
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}


template<class T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& value)
{
    insert(size_, value);
    return *this;
}


template<class T>
DynamicArray<T> DynamicArray<T>::operator+(const T& value) const
{
    DynamicArray result(*this);
    result += value;
    return result;
}


template<class T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& other)
{
    int nElements = other.size_;
    for (int i = 0; i < nElements; i++) {
        insert(size_, other.data_[i]);
    }
    return *this;
}


template<class T>
DynamicArray<T> DynamicArray<T>::operator+(const DynamicArray& other) const
{
    DynamicArray result(*this);
    result += other;
    return result;
}


template<class T>
bool DynamicArray<T>::operator==(const DynamicArray& other) const
{
    if (size_ != other.size_) {
        return false;
    }
    for (int i = 0; i < size_; i++) {
        if (!(data_[i] == other.data_[i])) {
            return false;
        }
    }
    return true;
}


template<class T>
bool DynamicArray<T>::operator!=(const DynamicArray& other) const
{
    return !(*this == other);
}


template<class T>
void DynamicArray<T>::changeCapacity(int newCapacity)
{
    T* newData = new T[newCapacity];
    for (int i = 0; i < size_; i++) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

#endif