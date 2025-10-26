#include <iostream>
unsigned n, cur_number;  // 2 <= n <= 100
// The 'sequence' vector's elements are between 0 and 10^4 (inclusive).
unsigned A[100][100], sequence[100];

int main()
{
    std::cin >> n;
    // Assigning the sequence values to the vector.
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> cur_number;
        sequence[i] = cur_number;
    }

    // Assigning the values to the matrix.
    // We're doing it column-by-column instead of row-by-row,
    // because it is easier that way for us for this problem.
    for (unsigned j = 0; j < n; ++j)
    {
        for (unsigned i = 0; i < n; ++i)
        {
            // '- 1' (for both occurrences) because we begin from 0.
            A[i][j] = j % 2 ? sequence[i] : sequence[n - i - 1];
        }
    }

    // Displaying the matrix.
    for (unsigned i = 0; i < n; ++i)
    {
        for (unsigned j = 0; j < n; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}

// Note: The problem requested that we begin indexing from 0.


// ID: #2791.