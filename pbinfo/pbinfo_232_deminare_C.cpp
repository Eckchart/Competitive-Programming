#include <fstream>
#include <algorithm>
/* 1 <= L, C <= 500;
 * 1 <= M <= L * C.
 */
unsigned V, L, C, nr_mines, x, y;
unsigned A[505][505], v[505];
unsigned S[505][505];


void construct_partial_sum_matrix()
{
    for (unsigned i = 1; i <= L; ++i)
    {
        for (unsigned j = 1; j <= C; ++j)
        {
            S[i][j] = A[i][j] + S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1];
        }
    }
}


inline void cur_area_val(unsigned is, unsigned js, unsigned ij, unsigned jj,
                         int &q)
{
    q = S[ij][jj] + S[is - 1][js - 1] - S[is - 1][jj] - S[ij][js - 1];
}


int main()
{
    std::ifstream fisierIN("deminare.in");
    fisierIN >> V;
    fisierIN >> L >> C >> nr_mines;
    if (V == 1)
    {
        unsigned max = 0;
        for (unsigned i = 0; i < nr_mines; ++i)
        {
            fisierIN >> x >> y;
            ++v[x];
            if (v[x] > max)
            {
                max = v[x];
            }
        }

        std::ofstream fisierOUT("deminare.out");
        for (unsigned i = 1; i <= L; ++i)
        {
            if (v[i] == max)
            {
                fisierOUT << i << " ";
            }
        }
        fisierIN.close();
        fisierOUT.close();
        return 0;
    }
    else
    {
        int cur_nr_of_ones_in_a_rectangle, max_nr_of_ones_in_a_rectangle = -1;
        for (unsigned i = 1; i <= nr_mines; ++i)
        {
            fisierIN >> x >> y;
            A[x][y] = 1;
        }
        construct_partial_sum_matrix();
        // We use std::max() basically because we also have to
        // take into account the fact that we have to, taking for
        // instance the example's input, take into account all
        // the matrices that are 2 x 4 and *also!!* all the matrices
        // that are 4 x 2, and it's not hard to see this all works
        // out very nicely for every/any input.
        for (unsigned i = 1; i <= std::max(L, C); ++i)
        {
            if (nr_mines % i == 0)
            {
                for (unsigned q = 1; q + i - 1 <= L; ++q)
                {
                    for (unsigned r = 1; r + nr_mines / i - 1 <= C; ++r)
                    {
                        unsigned length = q + i - 1, width = r + nr_mines / i - 1;
                        cur_area_val(q, r, length, width, cur_nr_of_ones_in_a_rectangle);
                        if (cur_nr_of_ones_in_a_rectangle > max_nr_of_ones_in_a_rectangle)
                        {
                            max_nr_of_ones_in_a_rectangle = cur_nr_of_ones_in_a_rectangle;
                        }
                    }
                }
            }
        }

        std::ofstream fisierOUT("deminare.out");
        if (max_nr_of_ones_in_a_rectangle == -1)
        {
            fisierOUT << -1;
        }
        else
        {
            fisierOUT << nr_mines - max_nr_of_ones_in_a_rectangle;
        }
        fisierOUT.close();
        return 0;
    }
}


// ID: #2961.