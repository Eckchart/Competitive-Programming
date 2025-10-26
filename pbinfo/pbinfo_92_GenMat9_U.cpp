#include <iostream>
unsigned n;  // 2 <= n <= 15
unsigned A[16][16];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (i == 1 || i == n || j == 1 || j == n)
            {
                A[i][j] = i + j;
            }
            else
            {
                A[i][j] = A[i - 1][j - 1] + A[i - 1][j] + A[i - 1][j + 1];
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


// ID: #218.