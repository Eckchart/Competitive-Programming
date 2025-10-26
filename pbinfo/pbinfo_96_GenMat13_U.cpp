#include <iostream>
/* 2 <= n <= 24;
 * 1 < a, b < n.
 */
unsigned n, a, b;
unsigned A[25][25];

int main()
{
    std::cin >> n >> a >> b;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (i == a || j == b)
            {
                A[i][j] = 0;
            }
            else if (i < a && j < b)
            {
                A[i][j] = 1;
            }
            else if (i < a && j > b)
            {
                A[i][j] = 2;
            }
            else if (i > a && j < b)
            {
                A[i][j] = 3;
            }
            else
            {
                A[i][j] = 4;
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


// ID: #226.