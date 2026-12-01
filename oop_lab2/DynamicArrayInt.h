#ifndef DYNAMIC_ARRAY_INT_H
#define DYNAMIC_ARRAY_INT_H

#include <iostream>


class IndexException
{
};


class DynamicArrayInt
{
public:
    typedef int* Iterator;
    typedef const int* ConstIterator;

    DynamicArrayInt();
    DynamicArrayInt(const int* array, int nElements);
    DynamicArrayInt(const DynamicArrayInt& other);
    DynamicArrayInt(DynamicArrayInt&& other);
    ~DynamicArrayInt();

    int getSize() const;
    void swap(DynamicArrayInt& other);
    int find(int value) const;
    void sort();

    bool insert(int index, int value);
    bool removeAt(int index);
    bool removeValue(int value);
    void removeAll(int value);

    int findMax() const;
    int findMin() const;

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

    void insert(Iterator position, int value);
    void remove(Iterator position);
    void remove(Iterator first, Iterator last);

    int& operator[](int index);
    const int& operator[](int index) const;

    DynamicArrayInt& operator=(const DynamicArrayInt& other);
    DynamicArrayInt& operator=(DynamicArrayInt&& other);

    DynamicArrayInt& operator+=(int value);
    DynamicArrayInt operator+(int value) const;
    DynamicArrayInt& operator+=(const DynamicArrayInt& other);
    DynamicArrayInt operator+(const DynamicArrayInt& other) const;

    bool operator==(const DynamicArrayInt& other) const;
    bool operator!=(const DynamicArrayInt& other) const;

    friend std::ostream& operator<<(std::ostream& os,
        const DynamicArrayInt& array)
    {
        for (int i = 0; i < array.size_; i++) {
            if (i > 0) {
                os << ' ';
            }
            os << array.data_[i];
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, DynamicArrayInt& array)
    {
        int nElements = 0;
        is >> nElements;
        DynamicArrayInt result;
        for (int i = 0; i < nElements; i++) {
            int value;
            if (!(is >> value)) {
                break;
            }
            result += value;
        }
        array = result;
        return is;
    }

private:
    static const int MIN_CAPACITY = 4;

    int* data_;
    int size_;
    int capacity_;

    void changeCapacity(int newCapacity);
};

#endif