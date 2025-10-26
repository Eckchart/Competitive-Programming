#include <iostream>
/* 1 <= n, m <= 1.000;
 * 1 <= k <= 10.000.
 */
unsigned n, m, k;
unsigned cur_area_sum, max = 0;
unsigned A[1001][1001];
unsigned S[1001][1001];


struct Position
{
    int lin, col;
} top_left_corner, bot_right_corner;


// IMPORTANT: THIS IS NOT EVEN NECESSARY, SINCE
// THE MATRIX IS ALREADY INITIALISED WITH THE VALUE OF 0,
// FOR FUCK'S SAKE.
/*void construct_partial_sum_matrix()
{
    for (unsigned i = 0; i <= n; ++i)
    {
        S[i][0] = 0;
    }
    for (unsigned j = 0; j <= m; ++j)
    {
        S[0][j] = 0;
    }

}*/


inline void cur_area_quant(unsigned is, unsigned js, unsigned ij, unsigned jj)
{
    cur_area_sum = S[ij][jj] + S[is - 1][js - 1] - S[is - 1][jj] - S[ij][js - 1];
}


int main()
{

    std::cin >> n >> m >> k;
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            std::cin >> A[i][j];
            S[i][j] = A[i][j] + S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1];
        }
    }

    for (unsigned i = 0; i < k; ++i)
    {
        std::cin >> top_left_corner.lin >> top_left_corner.col >>
                    bot_right_corner.lin >> bot_right_corner.col;
        cur_area_quant(top_left_corner.lin, top_left_corner.col,
                       bot_right_corner.lin, bot_right_corner.col);
        if (!max || cur_area_sum > max)
        {
            max = cur_area_sum;
        }
    }
    std::cout << max;
    return 0;
}


// Note: partial sums (in a matrix)...


// ID: #765.
