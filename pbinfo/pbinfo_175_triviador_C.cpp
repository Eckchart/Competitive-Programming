#include <fstream>
/* 2 <= n <= 10.000;
 * 0 <= cur_sum <= 100.000.
 */
unsigned long n, nr, cur_sum = 0;
// All elements of the vector (i.e. the two elements) are zero.
unsigned long highest_vals[2] = { 0 };

int main()
{
    std::ifstream fisierIN("triviador.in");
    fisierIN >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        for (unsigned q = 0; q < 3; ++q)
        {
            fisierIN >> nr;
            cur_sum += nr;
        }
        if (cur_sum >= highest_vals[0])
        {
            if (highest_vals[0] > highest_vals[1] && cur_sum != highest_vals[0])
            {
                highest_vals[1] = highest_vals[0];
            }
            highest_vals[0] = cur_sum;
        }
        else if (cur_sum > highest_vals[1])
        {
            highest_vals[1] = cur_sum;
        }
        cur_sum = 0;  // Resetting.
    }
    fisierIN.close();
    std::ofstream fisierOUT("triviador.out");
    if (highest_vals[1])
    {
        fisierOUT << highest_vals[0] << " " << highest_vals[1];
    }
    else
    {
        fisierOUT << "TOTI SUNT CASTIGATORI";
    }
    fisierOUT.close();
    return 0;
}


// ID: #2916.