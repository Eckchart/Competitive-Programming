#include <iostream>
#include <math.h>
/* 1 <= n <= 300.000;
 * 0 < cur_nr < 1.000.000.
 */
unsigned long n, cur_nr, cur_seq = 0, max_seq = 0;


// Checks if n is a power of 2 (i.e. of the form 2^x,
// x positive integer).
bool is_power_of_2(unsigned long n)
{
    return (n & (n - 1)) == 0;
}


int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> cur_nr;
        // Numbers that are only composed of `1`s in base 2 are ALWAYS
        // one less than some power of 2, which isn't hard to observe.
        if (is_power_of_2(cur_nr + 1))
        {
            ++cur_seq;
        }
        else if (i != 0 && cur_seq != 0)
        {
            max_seq = cur_seq;
            // Resetting, since there may be another sequence
            // with more terms than the one just achieved later
            // in it (the sequence).
            cur_seq = 0;
        }
    }
    std::cout << max_seq;
    return 0;
}


// ID: #981.