#include <iostream>
unsigned n, step = 2;  // 2 <= n <= 20
unsigned A[21][21];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; step += 2, ++j)
        {
            if (step % 3 == 0)
            {
                step += 2;
            }
            A[i][j] = step;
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


// ID: #221.