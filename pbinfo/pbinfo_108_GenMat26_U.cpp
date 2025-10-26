#include <iostream>
unsigned n, cur_number;  // 2 <= n <= 20
// The 'sequence' vector's elements are between 0 and 10^4 (inclusive).
unsigned A[21][21], sequence[21];

int main()
{
    std::cin >> n;
    // Assigning the sequence values to the vector.
    for (unsigned i = 1; i <= n; ++i)
    {
        std::cin >> cur_number;
        sequence[i] = cur_number;
    }

    // Assigning the values to the matrix.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            // i.e. if 'i' != 1.
            if (i - 1)
            {
                A[i][j] = j >= i ? sequence[j - (i - 1)] : sequence[j + n - i + 1];
            }
            else
            {
                A[i][j] = sequence[j];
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


// ID: #2835.