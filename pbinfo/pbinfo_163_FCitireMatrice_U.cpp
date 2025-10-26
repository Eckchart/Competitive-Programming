#include <iostream>


void citmat(int a[][100], int &n, int &m)
{
    std::cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            std::cin >> a[i][j];
        }
    }
}


// ID: #78.