#include <iostream>
#include <math.h>
#include <iomanip>
/* 1 <= n <= 1.000;
 * 1 <= nr < 1.000.000;
 */
unsigned n;
// 'res' -> result.
double nr, res = 0;

int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        res += nr * nr;
    }
    res /= n;
    std::cout << std::setprecision(2) << std::fixed << sqrt(res);
    return 0;
}


// ID: #2948.