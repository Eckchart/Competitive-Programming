#include <fstream>
#include <math.h>
/* 0 < n < 10.000;
 * 1 < nr < 10.000;
 * length of a sequence >= 2.
 */
unsigned n, c, nr, beg, len, A[9999], max_len = 0, nr_seq = 0;


// Returns the *h*ighest *p*rime *f*actor of a number.
unsigned hpf(unsigned n)
{
    unsigned cur_highest_factor = 2;
    if (n % 2 == 0)
    {
        n /= 2;
        while (n % 2 == 0)
        {
            n /= 2;
        }
    }

    unsigned cur_factor = 3, cur_max_factor = floor(sqrt(n));
    while (n > 1 && cur_factor <= cur_max_factor)
    {
        if (n % cur_factor == 0)
        {
            cur_highest_factor = cur_factor;
            n /= cur_factor;
            while (n % cur_factor == 0)
            {
                n /= cur_factor;
            }
            cur_max_factor = floor(sqrt(n));
        }
        cur_factor += 2;
    }
    if (n == 1)
    {
        return cur_highest_factor;
    }
    else
    {
        return n;
    }
}


int main()
{
    std::ifstream fisierIN("numere.in");
    fisierIN >> n >> c;
    for (unsigned i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        A[i] = hpf(nr);
    }
    fisierIN.close();
    if (c == 1)
    {
        for (unsigned i = 0; i < n - 1; ++i)
        {
            beg = A[i];
            for (unsigned j = i + 1; j < n; ++j)
            {
                /*
                "if (j - i + 1 < max_len)
                {
                    break;
                }"
                ->>> WRONG. Example for which it's wrong:
                '6 1
                3 2 49 3 35 1024', outputs '4', instead of '5'.
                */
                if (A[j] == beg)
                {
                    len = j - i + 1;
                }
            }
            if (len > max_len)
            {
                max_len = len;
            }
            // This requires a bit of thinking to understand, but yeah,
            // it makes this a bit faster
            // (*corrected* and optimised version of
            // 'if (j - i + 1 < max_len)
            // {
            //     break;
            // }', btw).
            if (n - (i + 1) <= max_len)
            {
                break;
            }
        }
        std::ofstream fisierOUT("numere.out");
        fisierOUT << max_len;
        fisierOUT.close();
    }
    else
    {
        // I think this is something like O(((n - 1) * (n - 2)) / 2) ~ O(n * n).
        for (unsigned i = 0; i < n - 1; ++i)
        {
            beg = A[i];
            for (unsigned j = i + 1; j < n; ++j)
            {
                if (A[j] == beg)
                {
                    ++nr_seq;
                }
            }
        }
        std::ofstream fisierOUT("numere.out");
        fisierOUT << nr_seq;
        fisierOUT.close();
    }
    return 0;
}

// Way better than the last one...
// Something of a formula of Gauss (I'm pretty sure it's just
// the '(x * (x - 1)) / 2' thing (i.e. that '(x * (x - 1)) / 2' thing
// that gives us the number of non-uniform sequences whose beginning
// and end is a certain number; 'x' is how many times that number
// appears)...


// ID: #2897.