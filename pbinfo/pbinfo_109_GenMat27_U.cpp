#include <iostream>
unsigned n, m, step = 2;  // 2 <= n, m <= 20
unsigned A[21][21];

int main()
{
    std::cin >> m >> n;
    // Assigning the values to the matrix.
    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j, step += 2)
        {
            if (step % 5 == 0)
            {
                step += 2;
            }
            A[i][j] = step;
        }
    }

    // Displaying the matrix.
    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #2841.