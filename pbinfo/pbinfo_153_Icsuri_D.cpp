#include <iostream>
/* 1 <= N <= 1.000;
 * 1 <= M <= 100.000;
 * 1 <= i, j <= N (see problem page for more info on this);
 * 0 <= p <= N / 2.
 */
typedef unsigned short US;
typedef unsigned long UL;
                //  NE  SE  SW  NW 
const short dx[] = {-1,  1,  1, -1},
            dy[] = { 1,  1, -1, -1};
// N is also UL because, at the end, we do N * N,
// operation for which we need N to be (at least) an UL type.
UL N, M;
US i, j, p;
// (the variable) doesn't count positions
// that were drawn more than once.
UL nr_drawn_pos = 0;
// for some reason you get a 'caught fatal signal x' on the
// site (pbinfo) if you make the size of this like 10000...
// perhaps find out why when you're very bored.
bool A[1001][1001];


inline bool is_in_matrix(short i, short j)
{
    if (i <= 0 || j <= 0 || i > N || j > N)
    {
        return false;
    }
    return true;
}


void get_drawn_pos(US& i, US& j, US& p)
{
    for (US k = 0; k < 4; ++k)
    {
        // If we would only border, we still would get errors,
        // because we may go beyond i = 0 / N + 1, j = 0 / N + 1,
        // i.e. to positions we did not border, which means that
        // the values of those positions would still be 0, which
        // is bad for us, therefore we just simply check if the
        // current positions are in the matrix.
        for (US m = 1; m <= p; ++m)
        {
            if (is_in_matrix(i + m * dx[k], j + m * dy[k]) &&
                A[i + m * dx[k]][j + m * dy[k]] == 0)
            {
                ++nr_drawn_pos;
                A[i + m * dx[k]][j + m * dy[k]] = 1;
            }
        }
    }
}


int main()
{
    std::cin >> N >> M;
    for (UL k = 0; k < M; ++k)
    {
        std::cin >> i >> j >> p;
        if (A[i][j] == 0)
        {
            ++nr_drawn_pos;
            A[i][j] = 1;
        }
        get_drawn_pos(i, j, p);
    }
    std::cout << N * N - nr_drawn_pos;
}


// ID: #1751.