#include "DynamicArrayInt.h"


DynamicArrayInt::DynamicArrayInt()
{
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}


DynamicArrayInt::DynamicArrayInt(const int* array, int nElements)
{
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
    if (array != nullptr && nElements > 0) {
        data_ = new int[nElements];
        size_ = nElements;
        capacity_ = nElements;
        for (int i = 0; i < nElements; i++) {
            data_[i] = array[i];
        }
    }
}


DynamicArrayInt::DynamicArrayInt(const DynamicArrayInt& other)
{
    data_ = nullptr;
    size_ = other.size_;
    capacity_ = other.size_;
    if (size_ > 0) {
        data_ = new int[capacity_];
        for (int i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }
}


DynamicArrayInt::DynamicArrayInt(DynamicArrayInt&& other)
{
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}


DynamicArrayInt::~DynamicArrayInt()
{
    delete[] data_;
}


int DynamicArrayInt::getSize() const
{
    return size_;
}


void DynamicArrayInt::swap(DynamicArrayInt& other)
{
    int* tempData = data_;
    data_ = other.data_;
    other.data_ = tempData;

    int tempSize = size_;
    size_ = other.size_;
    other.size_ = tempSize;

    int tempCapacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tempCapacity;
}


int DynamicArrayInt::find(int value) const
{
    for (int i = 0; i < size_; i++) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}


void DynamicArrayInt::sort()
{
    for (int i = 0; i < size_ - 1; i++) {
        for (int j = 0; j < size_ - 1 - i; j++) {
            if (data_[j + 1] < data_[j]) {
                int temp = data_[j];
                data_[j] = data_[j + 1];
                data_[j + 1] = temp;
            }
        }
    }
}


bool DynamicArrayInt::insert(int index, int value)
{
    if (index < 0 || index > size_) {
        return false;
    }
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
    data_[index] = value;
    size_++;
    return true;
}


bool DynamicArrayInt::removeAt(int index)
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


bool DynamicArrayInt::removeValue(int value)
{
    int index = find(value);
    if (index == -1) {
        return false;
    }
    return removeAt(index);
}


void DynamicArrayInt::removeAll(int value)
{
    int nKept = 0;
    for (int i = 0; i < size_; i++) {
        if (data_[i] != value) {
            data_[nKept] = data_[i];
            nKept++;
        }
    }
    size_ = nKept;
    if (capacity_ > MIN_CAPACITY && size_ < capacity_ / 4) {
        changeCapacity(capacity_ / 2);
    }
}


int DynamicArrayInt::findMax() const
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


int DynamicArrayInt::findMin() const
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


DynamicArrayInt::Iterator DynamicArrayInt::begin()
{
    return data_;
}


DynamicArrayInt::Iterator DynamicArrayInt::end()
{
    return data_ + size_;
}


DynamicArrayInt::ConstIterator DynamicArrayInt::begin() const
{
    return data_;
}


DynamicArrayInt::ConstIterator DynamicArrayInt::end() const
{
    return data_ + size_;
}


void DynamicArrayInt::insert(Iterator position, int value)
{
    insert(static_cast<int>(position - data_), value);
}


void DynamicArrayInt::remove(Iterator position)
{
    removeAt(static_cast<int>(position - data_));
}


void DynamicArrayInt::remove(Iterator first, Iterator last)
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


int& DynamicArrayInt::operator[](int index)
{
    if (index < 0 || index >= size_) {
        throw IndexException();
    }
    return data_[index];
}


const int& DynamicArrayInt::operator[](int index) const
{
    if (index < 0 || index >= size_) {
        throw IndexException();
    }
    return data_[index];
}


DynamicArrayInt& DynamicArrayInt::operator=(const DynamicArrayInt& other)
{
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.size_;
        data_ = nullptr;
        if (size_ > 0) {
            data_ = new int[capacity_];
            for (int i = 0; i < size_; i++) {
                data_[i] = other.data_[i];
            }
        }
    }
    return *this;
}


DynamicArrayInt& DynamicArrayInt::operator=(DynamicArrayInt&& other)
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


DynamicArrayInt& DynamicArrayInt::operator+=(int value)
{
    insert(size_, value);
    return *this;
}


DynamicArrayInt DynamicArrayInt::operator+(int value) const
{
    DynamicArrayInt result(*this);
    result += value;
    return result;
}


DynamicArrayInt& DynamicArrayInt::operator+=(const DynamicArrayInt& other)
{
    int nElements = other.size_;
    for (int i = 0; i < nElements; i++) {
        insert(size_, other.data_[i]);
    }
    return *this;
}


DynamicArrayInt DynamicArrayInt::operator+(const DynamicArrayInt& other) const
{
    DynamicArrayInt result(*this);
    result += other;
    return result;
}


bool DynamicArrayInt::operator==(const DynamicArrayInt& other) const
{
    if (size_ != other.size_) {
        return false;
    }
    for (int i = 0; i < size_; i++) {
        if (data_[i] != other.data_[i]) {
            return false;
        }
    }
    return true;
}


bool DynamicArrayInt::operator!=(const DynamicArrayInt& other) const
{
    return !(*this == other);
}


void DynamicArrayInt::changeCapacity(int newCapacity)
{
    int* newData = new int[newCapacity];
    for (int i = 0; i < size_; i++) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}