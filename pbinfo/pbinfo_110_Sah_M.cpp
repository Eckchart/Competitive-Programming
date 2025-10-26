#include <iostream>
/* 1 <= n, m <= 1000;
 * 1 <= k <= min(n, m);
 * 'k' a common divisor of 'n' and 'm'.
 */
unsigned n, m, k, A[1001][1001];

int main()
{
    std::cin >> n >> m >> k;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            if (i % (2 * k) <= k && j % (2 * k) <= k &&
                i % (2 * k) && j % (2 * k))
            {
                if ((i % (2 * k) <= k && i % (2 * k)) ||
                    (j % (2 * k) <= k && j % (2 * k)))
                {
                    A[i][j] = 0;
                }
                else
                {
                    A[i][j] = 1;
                }
            }
            else
            {
                if ((i % (2 * k) <= k && i % (2 * k)) ||
                    (j % (2 * k) <= k && j % (2 * k)))
                {
                    A[i][j] = 1;
                }
                else
                {
                    A[i][j] = 0;
                }
            }
        }
    }

    // Displaying the matrix.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            std::cout << A[i][j];
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #571.