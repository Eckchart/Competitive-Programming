#include <iostream>
unsigned n;  // 1 <= n <= 10
unsigned long cur_nr;  // 1 <= cur_nr <= 999.999.999


// Verifies if the number 'q' is a Fibonacci number.
bool is_fib_nr(unsigned long q)
{
    if (q <= 2)
    {
        return true;
    }
    else
    {
        unsigned long a = 1, b = 1, c = a + b;
        while (true)
        {
            a = b;
            b = c;
            c = a + b;
            if (c == q)
            {
                return true;
            }
            if (c > q)
            {
                return false;
            }
        }
    }
}


int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> cur_nr;
        if (is_fib_nr(cur_nr))
        {
            std::cout << "DA\n";
        }
        else
        {
            std::cout << "NU\n";
        }
    }
    return 0;
}


// ID: #256.