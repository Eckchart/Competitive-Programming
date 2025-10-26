#include <iostream>
#include <cmath>
#include <algorithm>
unsigned long n;  // 10.000 <= n < 100.000
unsigned short A[7][7];


// Returns the digit with the position 'i' of a number 'b',
// i.e. if i = 1, it returns the last digit, if = 2, it
// returns the second-to-last digit and so on.
unsigned short digit(unsigned long b, unsigned short i)
{
    unsigned long x = pow(10, i - 1);
    return (b / x) % 10;
}


int main()
{
    std::cin >> n;
    // Assigning the requested values.
    for (unsigned short i = 1; i <= 6; ++i)
    {
        for (unsigned short j = 1; j <= 6; ++j)
        {
            // main diagonal's elements are 0.
            if (i == j)
            {
                A[i][j] = 0;
            }
            else
            {
                A[i][j] = digit(n, std::min(i, j));
            }
        }
    }
    
    // Displaying it.
    for (unsigned short i = 1; i <= 6; ++i)
    {
        for (unsigned short j = 1; j <= 6; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #215.