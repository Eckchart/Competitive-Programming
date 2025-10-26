#include <iostream>
unsigned n;  // 3 <= n <= 15
unsigned A[16][16];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = n; i >= 1; --i)
    {
        for (unsigned j = n; j >= 1; --j)
        {
            if (i == n)
            {
                A[i][j] = j;
            }
            // elements above the main diagonal.
            else if (i < j)
            {
                A[i][j] = 0;
            }
            else
            {
                // so that we don't try to access an
                // index that the matrix doesn't have.
                if (j >= 2)
                {
                    A[i][j] = A[i + 1][j - 1] + A[i + 1][j] + A[i + 1][j + 1];
                }
                else
                {
                    A[i][j] = A[i + 1][j] + A[i + 1][j + 1];
                }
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


// ID: #227.