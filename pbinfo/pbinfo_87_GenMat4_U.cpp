#include <iostream>
unsigned n;  // 2 <= n <= 24
unsigned A[25][25];

int main()
{
    std::cin >> n;
    // Do the calculations.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            // element on the 'i'th row and 'j'th column is equal to
            // the last digit of the product between 'i' and 'j'.
            A[i][j] = (i * j) % 10;
        }
    }

    // Display the matrix per se.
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


// ID: #213.