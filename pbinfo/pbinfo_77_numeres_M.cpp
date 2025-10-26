#include <iostream>
#include <math.h>
// 1 <= n <= 7;
// 1 <= s <= 63.
unsigned short n, s;
long nr_of_nrs = 0;


// Calculates the sum of the digits of a number 'q'.
unsigned short digit_sum(long q)
{
    long sum = 0;
    while (q != 0)
    {
        sum += q % 10;
        q /= 10;
    }
    return sum;
}


int main()
{
    std::cin >> n >> s;
    for (long nr = pow(10, n - 1); nr < pow(10, n); ++nr)
    {
        if (digit_sum(nr) == s)
        {
            std::cout << nr << " ";
            // How many numbers there are in total that only have 'n' digits
            // and whose digit-sum is equal to 's'.
            ++nr_of_nrs;
        }
    }
    if (!nr_of_nrs)
    {
        std::cout << 0;
    }
    else
    {
        std::cout << "\n" << nr_of_nrs;
    }
    return 0;
}


// ID: #3074.