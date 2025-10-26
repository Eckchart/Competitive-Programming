#include <fstream>
#include <algorithm>
#include <climits>
#include <stack>
#include <utility>
typedef unsigned short US;
typedef unsigned long UL;
US n;
UL A[101][101], dp[101][101];
UL min_sum = ULONG_MAX, min_elem = ULONG_MAX, res_min_elem;
std::stack<UL> elem_route;
std::pair<US, US> cur_line_coords, last_line_coords;


inline bool are_neighbours(US j1, US j2)
{
    return j2 == j1 || j2 - 1 == j1;
}


int main()
{
    std::ifstream fisierIN("sumtri1.in");
    fisierIN >> n;
    for (US i = 1; i <= n; ++i)   
    {
        for (US j = 1; j <= i; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    std::ofstream fisierOUT("sumtri1.out");
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= i; ++j)
        {
            // ya gotta take care of all these fancy edge cases
            // when we're talking about minimum distance ;d

            if (i == 1)
            {
                dp[i][j] = A[i][j];
            }
            else if (j == 1)
            {
                dp[i][j] = A[i][j] + dp[i - 1][j];
            }
            // i.e. if we've got to the end of the current line (i.e.,
            // to the last column of the current line 'i').
            else if (j == i)
            {
                dp[i][j] = A[i][j] + dp[i - 1][j - 1];
            }
            else
            {
                dp[i][j] = A[i][j] + std::min(dp[i - 1][j], dp[i - 1][j - 1]);
            }
            if (i == n)
            {
                min_sum = std::min(min_sum, dp[i][j]);
            }
        }
    }

    for (US i = n; i >= 1; --i)
    {
        for (US j = 1; j <= i; ++j)
        {
            if (dp[i][j] < min_elem && (i == n || are_neighbours(j, last_line_coords.second)))
            {
                min_elem = dp[i][j];
                res_min_elem = A[i][j];
                cur_line_coords = {i, j};
            }
        }
        last_line_coords = cur_line_coords;
        elem_route.push(res_min_elem);
        min_elem = ULONG_MAX;  // Resetting.
    }

    fisierOUT << min_sum << "\n";
    while (!elem_route.empty())
    {
        fisierOUT << elem_route.top() << " ";
        elem_route.pop();
    }
}


// ID:  #386.