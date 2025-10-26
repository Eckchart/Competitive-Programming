#include <fstream>
#include <math.h>
using US = unsigned short;
using UL = unsigned long;
constexpr UL MAX_NR = 100000;
/* 1 <= N <= 100.000;
 * 0 <= K <= 30;
 * 1 <= nr <= 2.000.000.001;
 * 1 <= C <= 2.
 */
US C, K;
UL N, nr;
bool nrs[MAX_NR][32];


// flips the bits of a number 'q', via references.
void flip_bits(UL &q)
{
    US nr_bin_digits = log2(q) + 1;
    q ^= (1 << nr_bin_digits) - 1;
}


int main()
{
    std::ifstream fisierIN("mirror.in");
    fisierIN >> C >> N >> K;
    if (C == 1)
    {
        // res -> result
        UL res = 0;
        US cnt = 0;
        
        std::ofstream fisierOUT("mirror.out");
        for (UL i = 0; i < N; ++i)
        {
            fisierIN >> nr;
            US nr_bin_digits = log2(nr) + 1;
            for (short j = nr_bin_digits - 1; j >= 0; --j)
            {
                res |= ((nr >> j) & 1);
                ++cnt;
                if (cnt == K)
                {
                    fisierOUT << res << " ";
                    res = cnt = 0;  // Resetting.
                    // Note: Doing '--j' here would result in decrementing 'j' *twice*,
                    // once here, and once in the third part of the 'for' (i.e. after the
                    // second semicolon of the 'for'), which means that the third part of
                    // the 'for' applies even when we use 'continue'.
                    // --j;
                    continue;
                }
                res <<= 1;
            }
        }
    }
    else
    {
        UL max_nr = 0;
        for (UL i = 0; i < N; ++i)
        {
            fisierIN >> nr;
            for (US j = 0; nr != 0 && j < K; ++j)
            {
                flip_bits(nr);
            }
            if (nr > max_nr)
            {
                max_nr = nr;
            }
            for (US j = 0; nr != 0; ++j, nr >>= 1)
            {
                nrs[i][j] = (nr & 1);
            }
        }
        

        US nr_digits_bin = log2(max_nr) + 1, bin_digit = 0;
        UL res_beg = 0, res_end = 0, max_seq = 0;
        for (UL beg = 0, end;
            bin_digit < nr_digits_bin;
            // We also reset 'end' in order to be able to always
            // enter the nested 'for' (i.e. the large one inside this one).
            ++bin_digit, beg = end = 0)
        {
            for (; end < N - 1; beg = end + 1)
            {
                for (; nrs[beg][bin_digit] == 0 && beg < N; ++beg);
                if (beg == N)
                {
                    // Here, we (should) get to a case where all the given
                    // numbers, from the 'beg' position onwards,
                    // had 0 on the 'bin_digit' position of their
                    // binary representation (from right to left).
                    break;
                }
                // Note: If, after assigning beg + 1 to end, nrs[end][bin_digit] will
                // be 0, then, since nrs[beg][bin_digit] will surely be 1, we will
                // just get a (correct) sequence of length 1, that begins on position
                // 'beg' and ends on the same position 'end', since beg = end;
                // and in certain cases, we may only have this kind of sequence,
                // of length 1, that we'll need to output, instead of outputing
                // 0 for all 3 variables (i.e. their default value).
                end = beg + 1;
                for (; nrs[end][bin_digit] == 1; ++end);
                --end;
                // After the 'for' above, 'end' will be such that
                // nrs[end][bin_digit] is 0, and nrs[end - 1][bin_digit] is 1,
                // therefore we need to subtract 'end' by 1.
                if (end - beg + 1 > max_seq)
                {
                    res_beg = beg + 1;
                    res_end = end + 1;
                    max_seq = end - beg + 1;
                }
                // Here, we are making sure we're getting the left-most position.
                if (end - beg + 1 == max_seq && beg + 1 < res_beg)
                {
                    res_beg = beg + 1;
                    res_end = end + 1;
                }
            }
        }

        std::ofstream fisierOUT("mirror.out");
        fisierOUT << max_seq << "\n";
        fisierOUT << res_beg << " " << res_end;
    }
}


// ID: #2153.