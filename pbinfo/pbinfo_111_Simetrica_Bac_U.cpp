#include <iostream>
// Note: 'n' is always odd.
unsigned m, n;  // 3 <= m, n <= 21
// The input numbers will be smaller than 10^4.
unsigned A[22][22];
// Assume our matrix IS symmetrical, at first.
bool matrix_is_symmetrical = true;

int main()
{
    std::cin >> m >> n;
    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            std::cin >> A[i][j];
        }
    }

    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n / 2; ++j)
        {
            if (A[i][j] != A[i][n - (j - 1)])
            {
                matrix_is_symmetrical = false;
            }
        }
    }

    if (matrix_is_symmetrical)
    {
        std::cout << "DA";
    }
    else
    {
        std::cout << "NU";
    }
    return 0;
}


// ID: #3120.