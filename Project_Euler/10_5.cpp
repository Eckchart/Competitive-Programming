#include <iostream>
#include <math.h>

bool is_prime(unsigned long long int a)
{
    if (a == 2)
        return true;
    else if (a % 2 == 0 || a % 3 == 0 || a < 2)
        return false;
    else if (a < 10)
        return true;
    else
    {
        unsigned long long i = 5;
        while (i <= floor(sqrt(a)))
        {
            if (a % i == 0 || a % (i + 2) == 0)
                return false;
            i += 6;
        }
        return true;
    }
}


unsigned long long sum_of_primes(unsigned long long n)
{
    unsigned long long s = 5;
    unsigned long long x = 5;
    while (x < n)
    {
        if (is_prime(x))
            s += x;
        if (is_prime(x + 2))
            s += x + 2;
        x += 6;
    }
    return s;
}


int main()
{
    std::cout << sum_of_primes(2 * pow(10, 6));
    return 0;
}


/*
 * Answer: 142.913.828.922.
*/