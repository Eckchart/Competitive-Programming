#include <iostream>
#include <algorithm>
/* 2 <= m <= 20;
 * 2 <= n <= 20.
 */
unsigned short n, m, A[21][21];

int main()
{
    std::cin >> n >> m;
    for (unsigned short i = 1; i <= n; ++i)
    {
        for (unsigned short j = 1; j <= m; ++j)
            std::cout << std::min(i, j) << " ";
        std::cout << "\n";
    }
    return 0;
}


// ID: #206.