#include <iostream>
typedef unsigned short US;
typedef unsigned long UL;
/* 0 <= a, b, n <= 10^9;
 * 1 <= T <= 10^3.
 */
UL a, b, n;  
US T;


int main()
{
    std::cin >> T;
    for (US i = 0; i < T; ++i)
    {
        std::cin >> a >> b >> n;
        if (n % 3 == 0)
        {
            std::cout << a << "\n";
        }
        else if (n % 3 == 1)
        {
            std::cout << b << "\n";
        }
        else
        {
            std::cout << (a ^ b) << "\n";
        }
    }
}
