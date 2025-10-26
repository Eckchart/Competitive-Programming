#include <iostream>
unsigned n;  // 2 <= n <= 20
unsigned A[21][21];

int main()
{
    std::cin >> n;
    // Assigning the values.
    // Again, we go column-by-column because it is
    // easier for us that way in this instance.
    for (unsigned j = 1; j <= n; ++j)
    {
        for (unsigned i = 1; i <= n; ++i)
        {
            if (j == 1)
            {
                A[i][j] = i;
            }
            else if (i == n)
            {
                // Note: 'A[i][j] = i' is also fine.
                A[i][j] = n;
            }
            else
            {
                A[i][j] = A[i][j - 1] + A[i + 1][j - 1];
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


// ID: #2822.