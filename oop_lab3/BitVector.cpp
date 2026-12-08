#include "BitVector.h"
#include <stdexcept>
#include <string>


BitVector::BitVector()
{
    data_ = nullptr;
    nBits_ = 0;
    nBytes_ = 0;
}


BitVector::BitVector(int nBits, bool value)
{
    allocateMemory(nBits);
    if (nBits_ > 0 && value) {
        setAll(true);
    }
}


BitVector::BitVector(const char* bitString)
{
    data_ = nullptr;
    nBits_ = 0;
    nBytes_ = 0;
    if (bitString == nullptr) {
        return;
    }

    int length = 0;
    while (bitString[length] != '\0') {
        length++;
    }

    allocateMemory(length);
    for (int i = 0; i < length; i++) {
        if (bitString[i] == '1') {
            setBit(i, true);
        }
    }
}


BitVector::BitVector(const BitVector& other)
{
    data_ = nullptr;
    nBits_ = other.nBits_;
    nBytes_ = other.nBytes_;
    if (nBytes_ > 0) {
        data_ = new unsigned char[nBytes_];
        for (int i = 0; i < nBytes_; i++) {
            data_[i] = other.data_[i];
        }
    }
}


BitVector::~BitVector()
{
    delete[] data_;
}


int BitVector::getLength() const
{
    return nBits_;
}


int BitVector::getWeight() const
{
    int weight = 0;
    for (int i = 0; i < nBytes_; i++) {
        unsigned char byte = data_[i];
        while (byte != 0) {
            weight += (byte & 1);
            byte >>= 1;
        }
    }
    return weight;
}


void BitVector::swap(BitVector& other)
{
    unsigned char* tempData = data_;
    data_ = other.data_;
    other.data_ = tempData;

    int tempBits = nBits_;
    nBits_ = other.nBits_;
    other.nBits_ = tempBits;

    int tempBytes = nBytes_;
    nBytes_ = other.nBytes_;
    other.nBytes_ = tempBytes;
}


void BitVector::invert()
{
    for (int i = 0; i < nBytes_; i++) {
        data_[i] = static_cast<unsigned char>(~data_[i]);
    }
    clearUnusedBits();
}


void BitVector::invert(int index)
{
    if (index < 0 || index >= nBits_) {
        throw std::out_of_range("BitVector index out of range");
    }
    int byteIndex = index / BITS_PER_BYTE;
    int bitOffset = index % BITS_PER_BYTE;
    unsigned char mask = static_cast<unsigned char>(1 << (BITS_PER_BYTE - 1 - bitOffset));
    data_[byteIndex] ^= mask;
}


void BitVector::setBit(int index, bool value)
{
    if (index < 0 || index >= nBits_) {
        throw std::out_of_range("BitVector index out of range");
    }
    int byteIndex = index / BITS_PER_BYTE;
    int bitOffset = index % BITS_PER_BYTE;
    unsigned char mask = static_cast<unsigned char>(1 << (BITS_PER_BYTE - 1 - bitOffset));

    if (value) {
        data_[byteIndex] |= mask;
    }
    else {
        data_[byteIndex] &= static_cast<unsigned char>(~mask);
    }
}


void BitVector::setBits(int startIndex, int count, bool value)
{
    if (startIndex < 0 || count <= 0 || startIndex >= nBits_) {
        return;
    }

    int endIndex = startIndex + count;
    if (endIndex > nBits_) {
        endIndex = nBits_;
    }

    for (int i = startIndex; i < endIndex; i++) {
        setBit(i, value);
    }
}


void BitVector::setAll(bool value)
{
    unsigned char fillByte = value ? 0xFF : 0x00;
    for (int i = 0; i < nBytes_; i++) {
        data_[i] = fillByte;
    }
    clearUnusedBits();
}


bool BitVector::operator[](int index) const
{
    if (index < 0 || index >= nBits_) {
        throw std::out_of_range("BitVector index out of range");
    }
    int byteIndex = index / BITS_PER_BYTE;
    int bitOffset = index % BITS_PER_BYTE;
    unsigned char mask = static_cast<unsigned char>(1 << (BITS_PER_BYTE - 1 - bitOffset));
    return (data_[byteIndex] & mask) != 0;
}


BitVector& BitVector::operator=(const BitVector& other)
{
    if (this != &other) {
        BitVector copy(other);
        swap(copy);
    }
    return *this;
}


BitVector BitVector::operator~() const
{
    BitVector result(*this);
    result.invert();
    return result;
}


BitVector& BitVector::operator&=(const BitVector& other)
{
    int minBytes = (nBytes_ < other.nBytes_) ? nBytes_ : other.nBytes_;
    for (int i = 0; i < minBytes; i++) {
        data_[i] &= other.data_[i];
    }
    for (int i = minBytes; i < nBytes_; i++) {
        data_[i] = 0;
    }
    clearUnusedBits();
    return *this;
}


BitVector BitVector::operator&(const BitVector& other) const
{
    if (nBits_ >= other.nBits_) {
        BitVector result(*this);
        result &= other;
        return result;
    }
    BitVector result(other);
    result &= *this;
    return result;
}


BitVector& BitVector::operator|=(const BitVector& other)
{
    int minBytes = (nBytes_ < other.nBytes_) ? nBytes_ : other.nBytes_;
    for (int i = 0; i < minBytes; i++) {
        data_[i] |= other.data_[i];
    }
    clearUnusedBits();
    return *this;
}


BitVector BitVector::operator|(const BitVector& other) const
{
    if (nBits_ >= other.nBits_) {
        BitVector result(*this);
        result |= other;
        return result;
    }
    BitVector result(other);
    result |= *this;
    return result;
}


BitVector& BitVector::operator^=(const BitVector& other)
{
    int minBytes = (nBytes_ < other.nBytes_) ? nBytes_ : other.nBytes_;
    for (int i = 0; i < minBytes; i++) {
        data_[i] ^= other.data_[i];
    }
    clearUnusedBits();
    return *this;
}


BitVector BitVector::operator^(const BitVector& other) const
{
    if (nBits_ >= other.nBits_) {
        BitVector result(*this);
        result ^= other;
        return result;
    }
    BitVector result(other);
    result ^= *this;
    return result;
}


BitVector& BitVector::operator<<=(int shift)
{
    if (shift <= 0 || nBits_ == 0) {
        return *this;
    }
    if (shift >= nBits_) {
        setAll(false);
        return *this;
    }

    int byteShift = shift / BITS_PER_BYTE;
    int bitShift = shift % BITS_PER_BYTE;

    for (int i = 0; i < nBytes_; i++) {
        int src1 = i + byteShift;
        int src2 = i + byteShift + 1;

        if (bitShift == 0) {
            data_[i] = (src1 < nBytes_) ? data_[src1] : 0;
        }
        else {
            unsigned char high = (src1 < nBytes_)
                ? static_cast<unsigned char>(data_[src1] << bitShift)
                : 0;
            unsigned char low = (src2 < nBytes_)
                ? static_cast<unsigned char>(data_[src2] >> (BITS_PER_BYTE - bitShift))
                : 0;
            data_[i] = static_cast<unsigned char>(high | low);
        }
    }

    clearUnusedBits();
    return *this;
}


BitVector BitVector::operator<<(int shift) const
{
    BitVector result(*this);
    result <<= shift;
    return result;
}


BitVector& BitVector::operator>>=(int shift)
{
    if (shift <= 0 || nBits_ == 0) {
        return *this;
    }
    if (shift >= nBits_) {
        setAll(false);
        return *this;
    }

    int byteShift = shift / BITS_PER_BYTE;
    int bitShift = shift % BITS_PER_BYTE;

    for (int i = nBytes_ - 1; i >= 0; i--) {
        int src1 = i - byteShift;
        int src2 = i - byteShift - 1;

        if (bitShift == 0) {
            data_[i] = (src1 >= 0) ? data_[src1] : 0;
        }
        else {
            unsigned char low = (src1 >= 0)
                ? static_cast<unsigned char>(data_[src1] >> bitShift)
                : 0;
            unsigned char high = (src2 >= 0)
                ? static_cast<unsigned char>(data_[src2] << (BITS_PER_BYTE - bitShift))
                : 0;
            data_[i] = static_cast<unsigned char>(high | low);
        }
    }

    clearUnusedBits();
    return *this;
}


BitVector BitVector::operator>>(int shift) const
{
    BitVector result(*this);
    result >>= shift;
    return result;
}


std::ostream& operator<<(std::ostream& os, const BitVector& vector)
{
    for (int i = 0; i < vector.nBits_; i++) {
        os << (vector[i] ? '1' : '0');
    }
    return os;
}


std::istream& operator>>(std::istream& is, BitVector& vector)
{
    std::string input;
    if (!(is >> input)) {
        return is;
    }

    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] != '0' && input[i] != '1') {
            is.setstate(std::ios::failbit);
            return is;
        }
    }

    BitVector temp(input.c_str());
    vector = temp;
    return is;
}


void BitVector::allocateMemory(int nBits)
{
    data_ = nullptr;
    nBits_ = 0;
    nBytes_ = 0;
    if (nBits > 0) {
        nBits_ = nBits;
        nBytes_ = (nBits_ + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
        data_ = new unsigned char[nBytes_];
        for (int i = 0; i < nBytes_; i++) {
            data_[i] = 0;
        }
    }
}


void BitVector::clearUnusedBits()
{
    if (data_ == nullptr || nBits_ <= 0) {
        return;
    }
    int usedInLastByte = nBits_ % BITS_PER_BYTE;
    if (usedInLastByte != 0) {
        unsigned char mask = static_cast<unsigned char>(0xFFu << (BITS_PER_BYTE - usedInLastByte));
        data_[nBytes_ - 1] &= mask;
    }
}