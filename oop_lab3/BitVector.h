#include <iostream>


class BitVector
{
public:
    BitVector();
    BitVector(int nBits, bool value = false);
    BitVector(const char* bitString);
    BitVector(const BitVector& other);
    ~BitVector();

    int getLength() const;
    int getWeight() const;
    void swap(BitVector& other);

    void invert();
    void invert(int index);

    void setBit(int index, bool value);
    void setBits(int startIndex, int count, bool value);
    void setAll(bool value);

    bool operator[](int index) const;

    BitVector& operator=(const BitVector& other);

    BitVector operator~() const;

    BitVector& operator&=(const BitVector& other);
    BitVector operator&(const BitVector& other) const;

    BitVector& operator|=(const BitVector& other);
    BitVector operator|(const BitVector& other) const;

    BitVector& operator^=(const BitVector& other);
    BitVector operator^(const BitVector& other) const;

    BitVector& operator<<=(int shift);
    BitVector operator<<(int shift) const;

    BitVector& operator>>=(int shift);
    BitVector operator>>(int shift) const;

    friend std::ostream& operator<<(std::ostream& os, const BitVector& vector);
    friend std::istream& operator>>(std::istream& is, BitVector& vector);

private:
    static const int BITS_PER_BYTE = 8;

    unsigned char* data_;
    int nBits_;
    int nBytes_;

    void allocateMemory(int nBits);
    void clearUnusedBits();
};
