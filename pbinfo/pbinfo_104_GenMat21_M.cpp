#include <iostream>
unsigned n, step = 1, i = true, j = true;  // 1 <= n <= 30
unsigned A[31][31];

int main()
{
    std::cin >> n;
    // Assigning the values.
    // Secondary diagonal.
    for (unsigned i = 1, j = n; i <= n; ++i, --j)
    {
        A[i][j] = n;
    }

    // If the condition of the 'for' below is broken, 'i' is not
    // incremented anymore, though 'j' STILL gets decremented!
    while (!(i == 1 && j == 0))
    {
        i = 1, j = n - step;
        for (; j >= 1; --j, ++i)
        {
            A[i][j] = n - step;
            // Increasing only once per iteration.
            A[i + step][j + step] = n - step;
        }
        ++step;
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


// ID: #1429.