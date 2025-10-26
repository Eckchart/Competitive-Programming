#include <iostream>
unsigned n;  // 2 <= n <= 24
unsigned A[25][25];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (i % 2 == 0)
            {
                A[i][j] = j;
            }
            else
            {
                A[i][j] = i;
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


// ID: #217.