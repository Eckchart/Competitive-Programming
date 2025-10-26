#include <iostream>
unsigned long n;  // 1 <= n <= 500.000.000


// Displays (in order) the Fibonacci numbers lower or equal to p.
void fib1(unsigned long p)
{
    unsigned long a = 1, b = 1, c = a + b;
    if (p == 1)
    {
        std::cout << "1 1";
    }
    else
    {
        std::cout << "1 1 ";
        for (;c <= p;)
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
    fib1(n);
    return 0;
}


// ID: #423.