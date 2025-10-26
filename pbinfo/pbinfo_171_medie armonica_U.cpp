#include <iostream>
#include <iomanip>
/* 1 <= n <= 1.000;
 * 1 <= nr < 1.000.000.
 */
unsigned n;
long nr;
// res -> result.
double res = 0;

int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        // Note: you could have also done it as '1.0 / nr', which would
        // have been of type 'double' as well.
        res += (double) 1 / nr;
    }
    res = n / res;
    std::cout << std::setprecision(2) << std::fixed << res;
    return 0;
}


// ID: #2949.