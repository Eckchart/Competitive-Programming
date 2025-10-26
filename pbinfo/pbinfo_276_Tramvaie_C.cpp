#include <fstream>
typedef unsigned long UL;
const UL MAX_NR = 1000005;
// 0 < x, y, t < 1.000.006 (check problem
// description for more/full info).
UL t, x;
UL phi[MAX_NR + 1];


// Calculate phi(i), for every 1 <= i <= MAX_NR.
void calc_phi()
{
    // Note: It's important you do something like
    // phi[i] = i, ++i (for the third part of the 'for'),
    // or, really, anything but something like
    // ++i, phi[i] = i, OR, also something like
    // phi[i] = i++, which somehow does not behave like
    // one would expect (phi[i] would just be initialised to
    // i - 1, for every i... (maybe ask somewhere about it?))
    for (UL i = 1; i <= MAX_NR; phi[i] = i, ++i);
    for (UL i = 2; i <= MAX_NR; ++i)
    {
        if (phi[i] == i)
        {
            for (UL j = i; j <= MAX_NR; j += i)
            {
                phi[j] -= (phi[j] / i);
            }
        }
    }
}


int main()
{
    calc_phi();

    std::ifstream fisierIN("tramvaie.in");
    std::ofstream fisierOUT("tramvaie.out");
    fisierIN >> t;
    for (UL i = 0; i < t; ++i)
    {
        fisierIN >> x;
        fisierOUT << phi[x] << " ";
    }
}


// ID: #3227.