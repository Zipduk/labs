#include <iostream>
#include <string>
#include <utility>

#include "DynamicArray.cpp"


int main()
{
    try {
        int raw[] = { 5, 3, 8, 3, 1 };
        DynamicArray<int> a(raw, 5);
        DynamicArray<int> b(a);

        std::cout << "a = " << a << ", size = " << a.getSize() << "\n";
        std::cout << "a == b: " << (a == b) << "\n";
        std::cout << "find(3) = " << a.find(3)
            << ", find(42) = " << a.find(42) << "\n";
        std::cout << "a[2] = " << a[2] << "\n";

        a.sort();
        std::cout << "sort: " << a << "\n";
        std::cout << "max index = " << a.findMax()
            << ", min index = " << a.findMin() << "\n";

        a.insert(1, 100);
        std::cout << "insert(1, 100): " << a << "\n";
        a.removeAt(0);
        std::cout << "removeAt(0): " << a << "\n";
        a.removeValue(100);
        std::cout << "removeValue(100): " << a << "\n";
        a.removeAll(3);
        std::cout << "removeAll(3): " << a << "\n";
        std::cout << "removeAt(99): " << a.removeAt(99) << "\n";

        DynamicArray<int> c = b + 7;
        c += 9;
        std::cout << "b + 7, += 9: " << c << "\n";
        std::cout << "b + c: " << (b + c) << "\n";
        std::cout << "b != c: " << (b != c) << "\n";

        b.swap(c);
        std::cout << "swap: b = " << b << ", c = " << c << "\n";

        DynamicArray<int> d;
        d = c;
        DynamicArray<int> e(std::move(d));
        DynamicArray<int> f;
        f = std::move(e);
        std::cout << "copy/move: " << f << "\n";

        for (DynamicArray<int>::Iterator it = f.begin(); it != f.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";

        const DynamicArray<int>& constF = f;
        for (DynamicArray<int>::ConstIterator it = constF.begin();
            it != constF.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";

        f.insert(f.begin() + 1, 77);
        std::cout << "insert before iterator: " << f << "\n";
        f.remove(f.begin());
        std::cout << "remove(begin): " << f << "\n";
        f.remove(f.begin() + 1, f.end());
        std::cout << "remove range: " << f << "\n";

        DynamicArray<std::string> words;
        words += std::string("pear");
        words += std::string("apple");
        words.sort();
        std::cout << "strings: " << words << "\n";

        DynamicArray<int> input;
        std::cout << "enter count and elements: ";
        std::cin >> input;
        std::cout << "you entered: " << input << "\n";

        try {
            std::cout << "input[100] = " << input[100] << "\n";
        }
        catch (IndexException) {
            std::cout << "caught: index out of range\n";
        }
    }
    catch (...) {
        std::cout << "caught unknown exception\n";
        return 1;
    }
    return 0;
}