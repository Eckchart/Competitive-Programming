#include <fstream>
#include <math.h>
typedef unsigned big_nr[102];
// small_nr <= 1.000.000.000
unsigned long small_nr;
// floor(log10(x)) + 1 <= 100
big_nr x;


// 'q' -> big number;
// 'p' -> small number.
// the digits of the big number (in the vector)
// are written from right to left.
void add(big_nr q, unsigned long p)
{
    unsigned t = 0;
    if (q[0] < floor(log10(p)) + 1)
    {
        q[0] = floor(log10(p)) + 1;
    }
    for (unsigned i = 1; i <= q[0]; ++i, t /= 10, p /= 10)
    {
        t = q[i] + p % 10 + t;
        q[i] = t % 10;
    }
    if (t == 1)
    {
        // after this line, q[0] also increases (by 1).
        q[++q[0]] = t;
    }
}


int main()
{
    std::ifstream fisierIN("sumaxl.in");
    fisierIN >> x[0];
    for (unsigned i = x[0]; i >= 1; --i)
    {
        fisierIN >> x[i];
    }
    fisierIN >> small_nr;
    fisierIN.close();
    
    add(x, small_nr);

    std::ofstream fisierOUT("sumaxl.out");
    for (unsigned i = x[0]; i >= 1; --i)
    {
        fisierOUT << x[i];
    }
    fisierOUT.close();
    return 0;
}


// ID: #2392.