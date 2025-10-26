#include <fstream>
/* 1 <= n <= 1.000.000;
 * 1 <= nr <= 999.999.999;
 * C = 1 or C = 2.
 */
unsigned long n, nr, cur_nr_ones, next_nr_ones, good_beg = 1,
              beg = 1, max_nr = 0, len = 1, max_len = 1;
unsigned short C;
unsigned long A[1000001];


// Returns the number of ones a number 'q'
// has in its binary representation.
unsigned nr_ones(unsigned long q)
{
    unsigned nr_of_ones = 0;
    while (q != 0)
    {
        if (q % 2 != 0)
        {
            ++nr_of_ones;
        }
        q /= 2;
    }
    return nr_of_ones;
}


int main()
{
    std::ifstream fisierIN("binar.in");
    fisierIN >> C >> n;
    for (unsigned long i = 1; i <= n; ++i)
    {
        fisierIN >> nr;
        A[i] = nr;
    }
    fisierIN.close();
    std::ofstream fisierOUT("binar.out");
    if (C == 1)
    {
        for (unsigned long i = 1; i <= n; ++i)
        {
            cur_nr_ones = nr_ones(A[i]);
            if (cur_nr_ones >= nr_ones(max_nr))
            {
                if ((A[i] > max_nr && cur_nr_ones >= nr_ones(max_nr)) ||
                    (cur_nr_ones > nr_ones(max_nr)))
                {
                    max_nr = A[i];
                }
            }
        }
        fisierOUT << max_nr;
    }
    else
    {
        for (unsigned long i = 1; i <= n - 1; ++i)
        {
            cur_nr_ones = nr_ones(A[i]);
            next_nr_ones = nr_ones(A[i + 1]);
            if (cur_nr_ones == next_nr_ones)
            {
                if (len == 1)
                {
                    beg = i;
                }
                ++len;
                if (len > max_len)
                {
                    max_len = len;
                    good_beg = beg;
                }
            }
            else
            {
                len = 1;
            }
        }
        fisierOUT << max_len << " " << good_beg;
    }
    fisierOUT.close();
    return 0;
}

// Most unfun one so far (and most-seemingly-easy-but-actually-
// annoyingly-hard one too, at that).


// ID: #2896...