#include <fstream>
// 'C' is an output variable.
short n, C = 0;  // 1 <= n <= 1.000
/* 1 <= nr <= 999.999.999;
 * nr doesn't have 0 as a digit.
 */
long nr;
const bool neighbours[10][10] =
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
 0, 0, 1, 0, 1, 1, 0, 0, 0, 0,
 0, 1, 0, 1, 1, 1, 1, 0, 0, 0,
 0, 0, 1, 0, 0, 1, 1, 0, 0, 0,
 0, 1, 1, 0, 0, 1, 0, 1, 1, 0,
 0, 1, 1, 1, 1, 0, 1, 1, 1, 1,
 0, 0, 1, 1, 0, 1, 0, 0, 1, 1,
 0, 0, 0, 0, 1, 1, 0, 0, 1, 0,
 0, 0, 0, 0, 1, 1, 1, 1, 0, 1,
 0, 0, 0, 0, 0, 1, 1, 0, 1, 0};


// Checks if a number 'q' is a valid model.
// We only execute this function if 'q' > 9.
bool is_model(long q)
{
    // digit1, digit2
    long d1, d2;
    while (q > 9)
    {
        d1 = q % 10;
        d2 = (q / 10) % 10;
        if (!neighbours[d1][d2])
        {
            return false;
        }
        q /= 10;
    }
    return true;
}


int main()
{
    std::ifstream fisierIN("smartphone1.in");
    fisierIN >> n;
    for (short i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (is_model(nr))
        {
            ++C;
        }
    }
    fisierIN.close();
    std::ofstream fisierOUT("smartphone1.out");
    fisierOUT << C;
    fisierOUT.close();
    return 0;
}


// ID: #2903.