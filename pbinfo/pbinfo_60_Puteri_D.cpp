#include <iostream>
#include <algorithm>
unsigned long long n, a, b, q = 2;  // 1 <= n <= 10.000

int main()
{
    std::cin >> n;
    while (n > 0)
    {
        std::cin >> a >> b;
        while (q < std::max(a, b)) 
            { q *= 2; }
        /* 'q/2' because it multiplies by 2 one more additional
         * time, even if the condition becomes false.
         */
        if (q/2 < std::min(a, b)) std::cout << 0 << "\n";
        else std::cout << q/2 << "\n";
        q = 2;  // Resetting.
        n--;
    }
    return 0;
}


// ID: #254.
