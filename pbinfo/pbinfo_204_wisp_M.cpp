#include <fstream>
/* 10p: n <= 10, k = 1;
 * another 10p: n <= 15, k <= 1.000;
 * another 30p: n <= 1.000, k <= 10^8;
 * the rest of 50p: n <= 1.000.000, k <= 10^14;
 * for all tests:
 * n >= 4, k >= 1;
 * S <= 10^19.
 * Note: xp = 'x' points.
 */
unsigned long long n, k, last_elem, S = 1, first_elem = 0, nr_elems = 2;


int main()
{
    std::ifstream fisierIN("wisp.in");
    fisierIN >> n >> k;
    fisierIN.close();
    for (unsigned long long i = 1, q = 0; i < n / 2; ++i, q += 2)
    {
        first_elem += 4 * (n - q - 1);
        last_elem = (first_elem + 1) + (2 * (n - q - 3));
        nr_elems += 2;
        S += (first_elem) + (last_elem + 1);
    }
    std::ofstream fisierOUT("wisp.out");
    if (n % 2 == 0)
    {
        fisierOUT << (S) + (2 * n - 1) + (nr_elems * (k - 1));
    }
    else
    {
        fisierOUT << (S) + (2 * n - 1) + (n * n) + (++nr_elems * (k - 1));
    }
    fisierOUT.close();
    return 0;
}


// ID: #2519.