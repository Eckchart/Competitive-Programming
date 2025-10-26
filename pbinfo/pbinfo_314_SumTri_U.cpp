#include <fstream>
#include <algorithm>
typedef unsigned short US;
typedef unsigned long UL;
US n;
UL A[101][101], dp[101][101];
UL max_sum;


int main()
{
    std::ifstream fisierIN("sumtri.in");
    fisierIN >> n;
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= i; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= i; ++j)
        {
            dp[i][j] = A[i][j] + std::max(dp[i - 1][j], dp[i - 1][j - 1]);
            // we're using this because we can't know on which column of
            // the last line (of the 2d array 'dp') we'll get the maximum sum.
            max_sum = std::max(max_sum, dp[i][j]);
        }
    }

    std::ofstream fisierOUT("sumtri.out");
    fisierOUT << max_sum;
}


// Dynamic Programming. Nice. Pretty much first problem/experience
// with it, and literally done this just by myself.


// ID: #385.