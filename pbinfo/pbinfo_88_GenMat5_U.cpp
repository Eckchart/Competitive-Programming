#include <iostream>
#include <math.h>
unsigned long long n;  // 1 <= n <= 1.000.000.000
unsigned short A[11][11];


unsigned short nr_digits(unsigned long long a)
{
    if (log10(a) == floor(log10(a)))
    {
        return ceil(log10(a)) + 1;
    }
    else
    {
        return ceil(log10(a));
    }
}


// Returns the digit with the position 'i' of a number 'b',
// i.e. if i = 1, it returns the last digit, if = 2, it
// returns the second-to-last digit and so on.
unsigned short digit(unsigned long long b, unsigned short i)
{
    unsigned long long x = pow(10, i - 1);
    return (b / x) % 10;
}


int main()
{
    std::cin >> n;
    // Assigning values.
    for (unsigned short i = 1; i <= nr_digits(n); ++i)
    {
        for (unsigned short j = 1; j <= nr_digits(n); ++j)
        {
            A[i][j] = digit(n, j);
        }
    }

    // Displaying it.
    for (unsigned short i = 1; i <= nr_digits(n); ++i)
    {
        for (unsigned j = 1; j <= nr_digits(n); ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #214.