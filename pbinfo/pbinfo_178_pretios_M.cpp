#include <iostream>
#include <algorithm>  // std::min(), std::max()
#include <math.h>  // floor(), log2()
using ULL = unsigned long long;
ULL a, b, i;  // 1 <= a, b <= 10^18
ULL x = 0;  // output variable


// Correctly returns a^b, for integers a and b.
ULL my_pow(ULL a, ULL b)
{
    for (ULL i = 0, nr = a; i < b - 1; ++i, a *= nr);
    return a;
}


bool is_prime(ULL n)
{
    if (n == 2)
    {
        return true;
    }
    if (!(n % 2) || n < 2)
    {
        return false;
    }
    for (ULL i = 3; i < n / 2; i += 2)
    {
        if (!(n % i))
        {
            return false;
        }
    }
    return true;
}


int main()
{
    std::cin >> a >> b;
    a = std::min(a, b), b = std::max(a, b);
    for (i = floor(log2(a)) + 1; i <= floor(log2(b)) + 1; ++i)
    {
        if (is_prime(i))
        {
            if (i == floor(log2(a)) + 1 && my_pow(2, i) <= b)
            {
                x += my_pow(2, i) - a;
            }
            else if (i == floor(log2(b)) + 1)
            {
                x += b - my_pow(2, i - 1) + 1;
            }
            else
            {
                x += my_pow(2, i) - my_pow(2, i - 1);
            }
        }
    }
    std::cout << x;
    return 0;
}

// Note: the whole problem was the accuracy of the (standard)
// pow() function, so I made an own pow() function that does
// take whole numbers and does return the result as a whole
// number type.


// ID: #1479.