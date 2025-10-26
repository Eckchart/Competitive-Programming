#include <iostream>
#include <math.h>
unsigned long long n, m;  // 1 <= n <= m <= 1.000.000

int main()
{
    std::cin >> n >> m;
    // Change-of-base formula.
    // m -> parameter;
    // n -> base.
    std::cout << floor(log10(m) / log10(n));
    return 0;
}


// ID: #2747.