#include <iostream>


// Also works if you pass 'n' and 'm' by reference.
void afismat(int a[][100], int n, int m)
{
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            std::cout << a[i][j];
        }
        std::cout << "\n";
    }
}


// ID: #79.