#include <math.h>


// 1 <= n <= 1.000.000.000
void Impare(int &n)
{
    int new_n = 0, i = 0;
    while (n != 0)
    {
        if (n % 2 != 0)
        {
            new_n = ((n % 10) - 1) * pow(10, i) + new_n;
        }
        else
        {
            new_n = (n % 10) * pow(10, i) + new_n;
        }
        ++i, n /= 10;
    }
    n = new_n;
}


// ID: #3119.