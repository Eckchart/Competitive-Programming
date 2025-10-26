#include <iostream>
unsigned n, index = 1;  // 3 <= n <= 24
unsigned A[25][25];


// Returns the last digit of the 'i'th Fibonacci number.
unsigned fib(unsigned i)
{
    if (i <= 3)
    {
        return i != 3 ? 1 : 2;
    }
    else
    {
        unsigned a = 1, b = 2, a_aux;
        for (unsigned j = 3; j < i; ++j)
        {
            a_aux = b % 10;
            // We don't do (a % 10 + b % 10) % 10 because the numbers
            // won't get big enough in order to need that.
            b = (a + b) % 10;
            a = a_aux;
        }
        return b;
    }
}


int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
           A[i][j] = fib(index++);
        }
    }

    // Displaying the matrix.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;    
}

// Note: Recursion would be too slow for this.


// ID: #229.