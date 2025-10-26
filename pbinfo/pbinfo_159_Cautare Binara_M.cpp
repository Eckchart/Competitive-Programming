#include <iostream>
/* 1 <= n <= 25.000;
 * 1 <= m <= 200.000;
 * 1 <= nr < 1.000.000.000.
 */
unsigned long n, m, nr;
unsigned long A[25001];


// V1
/*unsigned long binary_search(unsigned long x, unsigned long V[])
{
    unsigned long beg = 1, end = n, pos = 0, middle;
    while (beg <= end && !pos)
    {
        middle = (beg + end) / 2;
        if (V[middle] == x)
        {
            pos = middle;
        }
        else
        {
            if (V[middle] < x)
            {
                beg = middle + 1;
            }
            else
            {
                end = middle - 1;
            }
        }
    }
    return pos ? 1 : 0;
}*/


// V2
unsigned long binary_search(unsigned long x, unsigned long V[])
{
    unsigned long beg = 1, end = n, middle;
    while (beg < end)
    {
        middle = (beg + end) / 2;
        if (V[middle] < x)
        {
            beg = middle + 1;
        }
        else
        {
            end = middle;
        }
    }
    return V[beg] == x ? 1 : 0;
}


int main()
{
    std::cin >> n;
    for (unsigned i = 1; i <= n; ++i)
    {
        std::cin >> A[i];
    }
    std::cin >> m;
    for (unsigned i = 1; i <= m; ++i)
    {
        std::cin >> nr;
        std::cout << binary_search(nr, A) << " ";
    }
    return 0;
}


// ID: #508.