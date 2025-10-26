#include <iostream>
unsigned short n;  // 2 <= n <= 15.
long A[16][16];

int main()
{
    std::cin >> n;
    // FIRST ROW.
    for (int q = 2, i = 1; q <= n + 1; ++q, ++i)
    {
        A[1][i] = q;
    }
    // FIRST COLUMN.
    for (int q = 3, i = 2; q <= n + 1; ++q, ++i)
    {
        A[i][1] = q;
    }
    // LAST ROW.
    for (int q = 1, i = 2; q <= n - 1; ++q, ++i)
    {
        A[n][i] = A[n][1] + q;
    }
    // LAST COLUMN.
    for (int q = 1, i = 2; q <= n - 2; ++q, ++i)
    {
        A[i][n] = A[1][n] + q;
    }
    // REST OF SHIT.
    for (int a = 1, q = 1, k = 0; a <= n - 2; ++a, ++q, ++k)  // COLUMNS.
        for (int i = 1, b = 2; i <= n - 2; ++i, ++b)  // ROWS.
            A[b][n - q] = A[b - 1][n - k] + A[b][n - k] + A[b + 1][n - k];

    for (int i = 1; i <= n; ++i) 
    {
        for (int j = 1; j <= n; ++j) 
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #2541.