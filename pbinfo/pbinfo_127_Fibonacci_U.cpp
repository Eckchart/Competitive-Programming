#include <iostream>
unsigned n;  // 1 <= n <= 40


// Displays the first 'p' Fibonacci numbers.
void fib(unsigned p)
{
    unsigned long a = 1, b = 1, c = a + b;
    if (p <= 3)
    {
        if (p == 1)
        {
            std::cout << 1;
        }
        else if (p == 2)
        {
            std::cout << "1 1";
        }
        else
        {
            std::cout << "1 1 2";
        }
    }
    else
    {
        std::cout << "1 1 ";
        for (unsigned i = 3; i <= p; ++i)
        {
            std::cout << c << " ";
            a = b;
            b = c;
            c = a + b;
        }
    }
}


int main()
{
    std::cin >> n;
    fib(n);
    return 0;
}


// ID: #255.