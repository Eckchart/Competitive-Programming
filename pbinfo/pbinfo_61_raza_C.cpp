#include <iostream>
/* 1 <= a <= 2.000.000.000;
 * 1 <= b <= 2.000.000.000.
*/
unsigned long long a, b, M;  // 'M' = L.C.M.


// Implementation of Euclid's algorithm.
unsigned long long gcd(unsigned long long x, unsigned long long y)
{
    if (y == 0)
        { return x; }
    else { return gcd(y, x % y); }
}


int main()
{
    std::cin >> a >> b;
    M = (a * b) / (gcd(a, b));
    std::cout << (M / a) - 1 + (M / b) - 1;
    return 0;
}


// ID: #2611.