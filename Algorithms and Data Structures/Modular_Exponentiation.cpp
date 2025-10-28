// An algorithm for doing modular exponentiation (in a logarithmic time) in C++,
#include <iostream>
using ULL = unsigned long long;


ULL mod_exp(ULL base, ULL exponent, ULL modulus)
{
    ULL result = 1;
    base %= modulus;  // base = base % modulus
    while (exponent > 0)
    {
        if (exponent % 2 != 0)
        {
            result = (result * base) % modulus;
        }
        // i.e. exponent = exponent / 2 (i.e.
        // exponent = floor(exponent / 2))
        exponent >>= 1; // exponent = exponent >> 1
        base = (base * base) % modulus;
    }
    return result;
}


int main()
{
    std::cout << mod_exp(8, 35, 37);
}