#include <iostream>
unsigned short n, A[25][25];  // 2 <= n <= 24

int main()
{
    std::cin >> n;
    // The rest.
    for (int i = 1, x = 0; i <= n; ++i, ++x)
    {
        for (int j = 1; j <= n; ++j)
        {
            // Going from column to column.
            if (i != j) A[j][i] = n - x; 
            else A[i][j] = 0;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            std::cout << A[i][j] << " ";
        std::cout << "\n";
    }
    return 0;
}


// ID: #207.