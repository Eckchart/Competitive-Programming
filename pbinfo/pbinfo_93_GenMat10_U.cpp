#include <iostream>
unsigned n, m, starting_point;  // 2 <= n, m <= 24
unsigned A[25][25];

int main()
{
    std::cin >> n >> m;
    starting_point = n * m;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            A[i][j] = starting_point;
            --starting_point;
        }
    }

    // Displaying the matrix.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}


// ID: #219.