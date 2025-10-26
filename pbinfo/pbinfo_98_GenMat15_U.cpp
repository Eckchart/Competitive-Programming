#include <iostream>
unsigned n, m, start_point, end_point;  // 3 <= n, m <= 15
unsigned A[16][16];

int main()
{
    std::cin >> n >> m;
    // Assigning the values.
    for (unsigned i = 1, increase = 0; i <= n; ++i, ++increase)
    {
        // So that they get updated every row.
        start_point = increase * m + 1, end_point = (increase + 1) * m;
        for (unsigned j = 1; j <= m; ++j)
        {
            if (i % 2 != 0)
            {
                // '- 1' because the first value of 'start_point'
                // is basically the value of the first column 
                // in every row with an odd digit.
                A[i][j] = start_point + (j - 1);
            }
            else
            {
                // '- 1' because the first value of 'end_point'
                // is basically the value of the first column 
                // in every row with an even digit.
                A[i][j] = end_point - (j - 1);
            }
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


// ID: #228.