#include <iostream>
/* 2 <= n <= 24;
 * 0 < k < n.
 */
unsigned n, k;
unsigned A[25][25];

int main()
{
    std::cin >> n >> k;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (i <= k && j <= k)
            {
                A[i][j] = 1;
            }
            else if (i <= k && j > k)
            {
                A[i][j] = 2;
            }
            else if (i > k && j <= k)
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


// ID: #225.