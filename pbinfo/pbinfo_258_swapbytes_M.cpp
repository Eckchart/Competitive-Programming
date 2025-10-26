#include <iostream>
// 00000000 11111111 in two's complement
constexpr unsigned short mask1 = (1 << 8) - 1;
// 11111111 00000000 in two's complement
constexpr unsigned short mask2 = -(1 << 8);
short n, q;  // -32.768 <= n <= 32.767

int main()
{
    std::cin >> n;
    short p = (n & mask1) << 8;
    short q = (n & mask2) >> 8;
    // Note: q + p also works.
    std::cout << (q | p);
}

// Note: Each variable's type is very important here
// and changing it would result in making the program
// incorrect (for certain inputs) (i.e. basically, not
// getting 100 points anymore).
// We need these particular types because their storage
// bits is 16 at max., which means their two's complement
// representation is also 16 bits long; if we had chosen
// a smaller/larger data type, the two's complement
// representation would have been smaller/larger as well,
// respectively.


// ID: #2587.