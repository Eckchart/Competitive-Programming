#include <iostream>
unsigned n, cur_nr = 1;  // 3 <= n <= 15
unsigned A[16][16];

int main()
{
    std::cin >> n;
    // Assigning the values.
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= n;)
        {
            if (cur_nr <= n)
            {
                A[i][j] = cur_nr++;
                ++j;
            }
            else
            {
                cur_nr = 1;
            }
        }
        // '+ 1' because we already assigned the 
        // values for 'cur_nr' starting as 1.
        cur_nr = i + 1;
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


// ID: #993.