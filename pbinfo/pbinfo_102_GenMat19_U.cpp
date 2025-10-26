#include <iostream>
unsigned n;  // 3 <= n <= 15
unsigned long long A[16][16];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        A[i][1] = 1;
    }
    for (unsigned j = 1; j <= n; ++j)
    {
        A[n][j] = j;
    }

    for (unsigned i = n - 1; i >= 1; --i)
    {
        for (unsigned j = 2; j <= n; ++j)
        {
            A[i][j] = A[i + 1][j] + A[i][j - 1];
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


// ID: #812.