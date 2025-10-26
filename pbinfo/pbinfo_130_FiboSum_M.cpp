#include <iostream>
unsigned long n;  // 1 <= n <= 1.000.000.000


// Returns the highest Fibonacci number, lower or equal to 'q'.
unsigned long highest_fib(unsigned long q)
{
    if (q == 1)
    {
        return 1;
    }
    else if (q == 2)
    {
        return 2;
    }
    else
    {
        unsigned long a = 1, b = 1, c = a + b;
        while (true)
        {
            a = b;
            b = c;
            if (a + b > q)
            {
                return c;
            }
            else
            {
                c = a + b;
            }
        }
    }
}


// Basically does what the problem asks.
void fib_sum(unsigned long p)
{
    unsigned long sum = highest_fib(p), fib_nr;
    // i.e. 'p' is already a Fibonacci number.
    if (sum == p)
    {
        std::cout << sum;
    }
    else if (p == 1)
    {
        std::cout << 1;
    }
    else if (p == 2)
    {
        std::cout << 2;
    }
    else
    {
        // The terms can repeat!
        fib_nr = highest_fib(sum);
        // kind of obvious the biggest fib nr lower than
        // the given number should always be shown.
        std::cout << fib_nr << " ";
        while (sum != p)
        {
            if (fib_nr + sum <= p)
            {
                sum += fib_nr;
                std::cout << fib_nr << " ";
            }
            // So that we'll find the next Fibonacci number that was
            // lower than the previous one the 'fib_nr' variable had.
            fib_nr = highest_fib(fib_nr - 1);
        }
    }
}


int main()
{
    std::cin >> n;
    fib_sum(n);
    return 0;
}


// ID: #257.