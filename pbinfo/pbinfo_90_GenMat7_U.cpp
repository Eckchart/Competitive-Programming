#include <iostream>
unsigned n;  // 1 <= n <= 24
unsigned short A[25][25];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            // main and secondary diagonal's elements are 0.
            if (i == j || i + j == n + 1)
            {
                A[i][j] = 0;
            }
            // elements above the two diagonals are 1.
            else if (i + j <= n && i < j)
            {
                A[i][j] = 1;
            }
            // elements beneath the two diagonals are 2.
            else if (i + j > n + 1 && i > j)
            {
                A[i][j] = 2;
            }
            // elements beneath the main diagonal but above
            // the secondary one or vice-versa are 3.
            else
            {
                A[i][j] = 3;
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


// ID: #216.