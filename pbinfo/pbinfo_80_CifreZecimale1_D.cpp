#include <iostream>
#include <math.h>
/* 1 <= n <= 100.000;
 * 1 <= k <= 2.700.
 */
unsigned long n;
unsigned short k;

int main()
{
    std::cin >> n;
    while (n > 0)
    {
        std::cin >> k;
        if (k % 3 == 0)
            { std::cout << (k / 3 - 1) % 10 << "\n"; }
        else if (k % 3 == 1)
            { std::cout << floor((k / 3) / 100) + 1 << "\n"; }
        else
            { std::cout << floor(((k / 3) / 10) % 10) << "\n"; }
        --n;
    }
    return 0;
}


// ID: #2757.