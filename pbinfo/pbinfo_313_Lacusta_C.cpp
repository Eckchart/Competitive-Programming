#include <fstream>
#include <iostream>
#include <algorithm>
#include <climits>
typedef unsigned short US;
typedef unsigned long UL;
/* 1 <= m, n <= 100;
 * 1 <= element of (2d) array <= 255.
 */
US m, n;  // m lines, n columns
UL A[101][101];
UL dp[101][101];


int main()
{
    std::ifstream fisierIN("lacusta.in");
    fisierIN >> m >> n;
    for (US i = 1; i <= m; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            dp[i][j] = ULONG_MAX;
            fisierIN >> A[i][j];
        }
    }
    
    dp[1][1] = A[1][1];
    for (US j = 2; j <= n; ++j)
    {
        dp[1][j] = A[1][1] + A[1][j];
    }

    for (US i = 2; i <= m; ++i)
    {
        for (US j = 1 + (i == 2); j <= n; ++j)
        {
            for (US k = 1; k <= n; ++k)
            {
                if (k != j)
                {
                    dp[i][k] = std::min(dp[i][k], A[i][k] + A[i][j] + dp[i - 1][j]);
                }
            }
        }
    }
    for (US i = 1; i <= m; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            std::cout << dp[i][j] << " ";
        }
        std::cout << "\n";
    }
    std::ofstream fisierOUT("lacusta.out");
    fisierOUT << dp[m][n];
}