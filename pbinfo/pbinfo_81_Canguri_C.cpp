#include <fstream>
#include <math.h>
unsigned short cur_contest_number, cur_bounce_length,
               good_contest_number, max_bounce_length, nr_jumps;

int main()
{
    std::ifstream fisierIN("canguri.in");
    for (unsigned short i = 0; i < 3; ++i)
    {
        fisierIN >> cur_contest_number;
        fisierIN >> cur_bounce_length;
        // The first time, 'max_bounce_length' and
        // 'good_contest_numer' are both set to be the FIRST
        // 'cur_bounce_length', 'cur_contest_number', respectively.
        // Not hard at all to see why.
        if (i == 0 || cur_bounce_length > max_bounce_length)
        {
            max_bounce_length = cur_bounce_length;
            good_contest_number = cur_contest_number;
        }
    }
    // 800.0 so that it's of float/double type, so that
    // the division doesn't get rounded (we "manually"
    // divide it by using 'ceil').
    nr_jumps = ceil(800.0 / max_bounce_length);
    fisierIN.close();
    std::ofstream fisierOUT("canguri.out");
    fisierOUT << good_contest_number << "\n" << nr_jumps;
    fisierOUT.close();
    return 0;
}


// ID: #2014.