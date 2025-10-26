#include <iostream>
unsigned n;  // 1 <= 2.000.000.000

int main()
{
    std::cin >> n;
    // iff n is a power of 2, it is of the form:
    // 10000....000, and n - 1 is of the form:
    // 01111...1111, where the 0 is an insignificant bit.
    if ((n & (n - 1)) == 0)
    {
        std::cout << "DA";
    }
    else
    {
        std::cout << "NU";
    }
}


// ID: #2677.