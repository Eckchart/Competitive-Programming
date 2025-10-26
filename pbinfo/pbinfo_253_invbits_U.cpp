#include <iostream>
#include <math.h>
unsigned n;  // 0 <= n <= 1.000.000.000

int main()
{
    std::cin >> n;
    if (n == 0)
    {
        std::cout << 1;
        return 0;
    }
    unsigned short nr_bin_digits = log2(n) + 1;
    n ^= (1 << nr_bin_digits) - 1;
    std::cout << n;
}

// Note: the official solution is the same, i.e.
// it's based on the same idea :)


// ID: #2624.