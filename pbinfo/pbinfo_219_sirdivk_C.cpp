#include <fstream>
/* 1 < n < 1.000;
 * 2 <= k < 32.000;
 * 1 <= a <= 9;
 * 0 <= b, c <= 9.
 */
unsigned a, b, c, n, k;
unsigned nr = 0, count = 0;

int main()
{
    std::ifstream fisierIN("sirdivk.in");
    fisierIN >> a >> b >> c >> n >> k;
    fisierIN.close();
    const unsigned digits[] = { a, b, c };

    for (unsigned i = 0; i < n; ++i)
    {
        nr = (nr * 10 + digits[i % 3]) % k;
        if (nr == 0)
        {
            ++count;
        }
    }

    std::ofstream fisierOUT("sirdivk.out");
    fisierOUT << count;
    fisierOUT.close();
    return 0;
}


// ID: #2213.