#include <iostream>
#include <math.h>  // pbinfo
#include <bitset>
unsigned long n;  // 1 <= n <= 1.000.000.000
unsigned Z = 0, U = 0;  // output variables

int main()
{
    std::cin >> n;
    std::bitset<64> res = std::bitset<64>(n);
    // We only go through the ACTUAL bits of the number 'n' and not through all
    // its 64 bits (or however many bits it has in its internal representation).
    // Not too hard to see that 'floor(log2(n))' represents the index of the last
    // significant bit of the number 'n', which is why it's '<=' and not '<'.
    for (unsigned i = 0; i <= floor(log2(n)); ++i)
    {
        if (res[i])
        {
            ++U;
        }
        else
        {
            ++Z;
        }
    }
    std::cout << Z << " " << U;
    return 0;
}



// ID: #429.