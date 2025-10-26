#include <iostream>
// 0 < n <= 100.000
unsigned long n, nr = 1, max_nr_divs = 1;


unsigned long factors(unsigned long n)
{
    unsigned long cnt = 2;
    if (n == 1)
    {
        return 1;
    }
    if (n == 2)
    {
        return 2;
    }
    for (unsigned long factor = 3; factor * factor <= n; ++factor)
    {
        if (n % factor == 0)
        {
            if (factor * factor != n)
            {
                cnt += 2;
            }
            else
            {
                ++cnt;
            }
        }
    }
    return cnt;
}


int main()
{
    std::cin >> n;
    for (unsigned long i = 1; i <= n; ++i)
    {
        if (factors(i) > max_nr_divs)
        {
            max_nr_divs = factors(i);
            nr = i;
        }
    }
    std::cout << nr;
    return 0;
}


// ID: #245.