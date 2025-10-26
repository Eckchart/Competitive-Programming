#include <iostream>
unsigned long n;  // 1 <= n <= 2.000.000.022


unsigned long phi(unsigned long n)
{
    // Initialise result as n.
    unsigned long result = n;
    // Consider all prime factors of n and
    // subtract their multiples from 'result'.
    unsigned long p = 2;
    while (p * p <= n)
    {
        // Check if p is a (prime) factor:
        if (n % p == 0)
        {
            while (n % p == 0)
            {
                n /= p;
            }
            result -= result / p;
        }
        ++p;
    }

    // If 'n' has a prime factor greater than sqrt(n)
    // (there can be at most one such prime factor)
    if (n > 1)
    {
        result -= result / n;
    }
    return result;
}


int main()
{
    std::cin >> n;
    std::cout << phi(n);
    return 0;
}


// ID: #1908.