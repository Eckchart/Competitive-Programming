#include <iostream>
#include <math.h>
typedef unsigned short US;
typedef unsigned long UL;
typedef unsigned long long ULL;
US t;
UL s;
ULL spent;
US lowest_pow;


ULL my_pow(ULL a, US b)
{
    ULL res = 1;
    for (US i = 1; i <= b; ++i, res *= a);
    return res;
}


int main()
{
    std::cin >> t;
    for (US i = 0; i < t; ++i)
    {
        std::cin >> s;
        while (s >= 10)
        {
            lowest_pow = log10(s);
            spent += my_pow(10ULL, lowest_pow);
            s = (s - my_pow(10ULL, lowest_pow)) + my_pow(10ULL, lowest_pow - 1);
        }
        std::cout << spent + s << "\n";
        spent = 0;
    }
}


// ID: #1296B.
