#include <iostream>
#include <math.h>
unsigned n, starting_point = 1;  // 1 <= n <= 30
unsigned A[31][31];

int main()
{   
    std::cin >> n;
    // Assigning the values.
    if (n % 2 != 0)
    {
        for (unsigned i = n / 2 + 1, j = 1; j <= n; ++j)
        {
            A[i][j] = j % 2 == 0 ? 0 : 1;
        }
    }

    for (unsigned i = 1; i <= n / 2; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (i == j)
            {
                starting_point = i;
            }
            if ((i == starting_point || j == starting_point) &&
                (j <= n - (starting_point - 1)))
            {
                A[i][j] = starting_point % 2;
                A[n - i + 1][j] = starting_point % 2;
            }
            else if (j > n - (starting_point - 1))
            {
                // i.e. if they have the same parity.
                if (starting_point % 2 == j % 2)
                {
                    A[i][j] = n % 2 ? starting_point % 2 : !(starting_point % 2);
                    A[n - i + 1][j] = n % 2 ? starting_point % 2 : !(starting_point % 2);
                }
                // different parities.
                else
                {
                    A[i][j] = n % 2 ? !(starting_point % 2) : starting_point % 2;
                    A[n - i + 1][j] = n % 2 ? !(starting_point % 2) : starting_point % 2;
                }
            }
            else
            {
                // Here, the values depend only on
                // the value of the column mod 2.
                A[i][j] = j % 2;
                A[n - i + 1][j] = j % 2;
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


// ID: #1585.
