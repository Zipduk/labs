#include <iostream>
#include <sstream>
#include <stdexcept>
#include "BitVector.h"


int main()
{
    try {
       
        BitVector emptyBv;
        BitVector onesBv(10, true);
        BitVector zerosBv(6, false);
        BitVector strBv("1011001101");
        BitVector copyBv(strBv);

        std::cout << "emptyBv (len=" << emptyBv.getLength() << "): [" << emptyBv << "]" << std::endl;
        std::cout << "onesBv  (len=" << onesBv.getLength() << ", weight=" << onesBv.getWeight() << "): " << onesBv << std::endl;
        std::cout << "zerosBv (len=" << zerosBv.getLength() << ", weight=" << zerosBv.getWeight() << "): " << zerosBv << std::endl;
        std::cout << "strBv   (len=" << strBv.getLength() << ", weight=" << strBv.getWeight() << "): " << strBv << std::endl;
        std::cout << "copyBv: " << copyBv << std::endl;

        std::istringstream iss("110010");
        BitVector streamBv;
        iss >> streamBv;
        std::cout << "streamBv after >>: " << streamBv << std::endl;

        BitVector a("111000");
        BitVector b("001111");
        a.swap(b);
        std::cout << "after swap -> a: " << a << ", b: " << b << std::endl;
        b = a;
        std::cout << "after b = a -> b: " << b << std::endl;

        std::cout << "strBv[0]=" << strBv[0] << ", strBv[1]=" << strBv[1] << std::endl;

        BitVector mod("0000000000");
        mod.setBit(2, true);
        mod.setBits(5, 3, true);
        std::cout << "setBit(2) + setBits(5, 3): " << mod << std::endl;
        mod.invert(0);
        std::cout << "invert(0):                 " << mod << std::endl;
        mod.invert();
        std::cout << "invert() all:              " << mod << " (weight=" << mod.getWeight() << ")" << std::endl;
        mod.setAll(true);
        std::cout << "setAll(true):              " << mod << " (weight=" << mod.getWeight() << ")" << std::endl;

        BitVector v1("1011001100");
        BitVector v2("1100110011");

        std::cout << "~v1:      " << (~v1) << std::endl;
        std::cout << "v1 & v2:  " << (v1 & v2) << std::endl;
        std::cout << "v1 | v2:  " << (v1 | v2) << std::endl;
        std::cout << "v1 ^ v2:  " << (v1 ^ v2) << std::endl;
        std::cout << "v1 << 3:  " << (v1 << 3) << std::endl;
        std::cout << "v1 >> 3:  " << (v1 >> 3) << std::endl;

        BitVector vOp(v1);
        vOp &= v2;
        std::cout << "v1 &= v2: " << vOp << std::endl;
        vOp = v1;
        vOp |= v2;
        std::cout << "v1 |= v2: " << vOp << std::endl;
        vOp = v1;
        vOp ^= v2;
        std::cout << "v1 ^= v2: " << vOp << std::endl;

        vOp = v1;
        vOp <<= 9;
        std::cout << "v1 <<= 9: " << vOp << std::endl;
        vOp = v1;
        vOp >>= 9;
        std::cout << "v1 >>= 9: " << vOp << std::endl;

        try {
            bool x = strBv[100];
            std::cout << x << std::endl;
        }
        catch (const std::out_of_range& ex) {
            std::cout << "Caught exception as expected: " << ex.what() << std::endl;
        }

        BitVector userBv;
        std::cout << "Enter bit vector (e.g. 101101): ";
        if (std::cin >> userBv) {
            std::cout << "You entered: " << userBv
                << " (length=" << userBv.getLength()
                << ", weight=" << userBv.getWeight() << ")" << std::endl;
        }
        else {
            std::cout << "Invalid input." << std::endl;
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}