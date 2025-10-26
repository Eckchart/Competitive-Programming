#include <iostream>
unsigned n;  // 1 <= n <= 6
unsigned long long A[7][7], _index = 1;


// Returns the 'i'th Fibonacci number.
unsigned long long fib(unsigned i)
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
            a_aux = b;
            b = a + b;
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
        if (i % 2 == 0)
        {
            for (unsigned j = n; j >= 1; --j)
            {
                A[i][j] = fib(_index++);
            }
        }
        else
        {
            for (unsigned j = 1; j <= n; ++j)
            {
                A[i][j] = fib(_index++);
            }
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


// ID: #235.