#include <iostream>


class IndexException
{
};


template<class T>
class DynamicArray
{
public:
    typedef T* Iterator;
    typedef const T* ConstIterator;

    DynamicArray();
    DynamicArray(const T* array, int nElements);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other);
    ~DynamicArray();

    int getSize() const;
    void swap(DynamicArray& other);
    int find(const T& value) const;
    void sort();

    bool insert(int index, const T& value);
    bool removeAt(int index);
    bool removeValue(const T& value);
    void removeAll(const T& value);

    int findMax() const;
    int findMin() const;

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

    void insert(Iterator position, const T& value);
    void remove(Iterator position);
    void remove(Iterator first, Iterator last);

    T& operator[](int index);
    const T& operator[](int index) const;

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other);

    DynamicArray& operator+=(const T& value);
    DynamicArray operator+(const T& value) const;
    DynamicArray& operator+=(const DynamicArray& other);
    DynamicArray operator+(const DynamicArray& other) const;

    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    friend std::ostream& operator<<(std::ostream& os,
        const DynamicArray& array)
    {
        for (int i = 0; i < array.size_; i++) {
            if (i > 0) {
                os << ' ';
            }
            os << array.data_[i];
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, DynamicArray& array)
    {
        int nElements = 0;
        is >> nElements;
        DynamicArray result;
        for (int i = 0; i < nElements; i++) {
            T value;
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

    T* data_;
    int size_;
    int capacity_;

    void changeCapacity(int newCapacity);
};


#include "DynamicArray.cpp"

#endif