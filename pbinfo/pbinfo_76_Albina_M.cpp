#include <iostream>
unsigned long long n;  // 1 <= n <= 1.000.000

int main()
{
    std::cin >> n;
    // Not hard to see why (you just have to work out a formula).
    std::cout << 1 + (3 * n) * (n - 1);
    return 0;
}


// ID: #2938.