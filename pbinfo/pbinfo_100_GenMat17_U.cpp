#include <iostream>
unsigned n, odd_step = 1, even_step = 2;  // 2 <= n <= 10
// 2 * n rows and 2 * n columns.
unsigned A[21][21];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= 2 * n; ++i)
    {
        if (i % 2 == 0)
        {
            for (unsigned j = 2 * n; j >= 1; --j)
            {
                A[i][j] = even_step;
                even_step += 2;
            }
        }
        else
        {
            for (unsigned j = 1; j <= 2 * n; ++j)
            {
                A[i][j] = odd_step;
                odd_step += 2;
            }
        }
    }

    // Displaying the matrix.
    for (unsigned i = 1; i <= 2 * n; ++i)
    {
        for (unsigned j = 1; j <= 2 * n; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #233.