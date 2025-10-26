#include <iostream>
#include <math.h>
unsigned short n, m;
unsigned A[20];
unsigned long odd_square_contestant, last_contestant = 1;

// Checks if an integer is a(n) (odd) square.
bool is_odd_square(unsigned n)
{
    return sqrt(n) == floor(sqrt(n));
}


int main()
{
    std::cin >> n >> m;
    for (unsigned i = 0; i < n; ++i)
    {
        for (unsigned j = 0, odd_square_contestant = last_contestant;
            j < m; odd_square_contestant += 2)
        {
            if (is_odd_square(odd_square_contestant))
            {
                std::cout << odd_square_contestant << " ";
                last_contestant = odd_square_contestant;
                ++j;
            }
        }
        std::cout << "\n";
        // Because, if we increased it by 1, we wouldn't 
        // be able to increase it by 2 anymore,
        // since we would get an even number.
        last_contestant += 2;
    }
}


// ID: #208.