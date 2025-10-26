#include <fstream>
#include <math.h>
#include <algorithm>
#include <unordered_map>
typedef unsigned long UL;
constexpr UL MAX_NR = 1000000UL;
UL n;
UL nr, seq_max_nr = 0;
std::unordered_map<UL, UL> nr_multiples;


void prime_factors(UL &n)
{
    if (!(n & 1))
    {
        while (!(n & 1))
        {
            n >>= 1;
        }
        ++nr_multiples[2];
    }
    for (UL nr = 3; nr * nr <= n; nr += 2)
    {
        if (n % nr == 0)
        {
            while (n % nr == 0)
            {
                n /= nr;
            }
            ++nr_multiples[nr];
        }
    }
    if (n > 1)
    {
        ++nr_multiples[n];
    }
}


int main()
{
    std::ifstream fisierIN("divizor112.in");
    fisierIN >> n;
    for (UL i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (nr > seq_max_nr)
        {
            seq_max_nr = nr;
        }
        prime_factors(nr);
    }
    
    UL max_nr_of_multiples = nr_multiples[2], final_nr = 2;
    for (UL q = 3; q <= seq_max_nr; q += 2)
    {
        if (nr_multiples[q] > max_nr_of_multiples)
        {
            max_nr_of_multiples = nr_multiples[q];
            final_nr = q;
        }
    }
    
    std::ofstream fisierOUT("divizor112.out");
    fisierOUT << final_nr;
}


// Note: std::unordered_map<> is way faster (relatively)
// than std::map<>, for this problem.

// No words...

// ID: #2024...