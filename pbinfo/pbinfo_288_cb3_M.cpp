#include <fstream>
#include <algorithm>  // std::sort()
typedef unsigned short US;
typedef unsigned long UL;
/* 1 <= n <= 10.000;
 * 1 <= elements of array < 1.000.000;
 * 1 <= Q <= 100.000;
 * 1 <= S <= 2.000.000.000.
 */
US n;
UL Q, S;
UL v[10001], p_sums[10001];


void construct_partial_sums_vector()
{
    for (US i = 1; i <= n; ++i)
    {
        p_sums[i] = p_sums[i - 1] + v[i];
    }
}


US binary_search()
{
    // edge cases
    if (S < v[1])
    {
        return 0;
    }
    if (S >= v[n])
    {
        return n;
    }
        
    US beg = 1, end = n, middle;
    while (beg <= end)
    {
        middle = (beg + end) / 2;
        if (p_sums[middle] <= S && p_sums[middle + 1] > S)
        {
            return middle;
        }
        if (p_sums[middle] <= S)
        {
            beg = middle + 1;
        }
        else
        {
            end = middle - 1;
        }
    }
}


int main()
{
    std::ifstream fisierIN("cb3.in");
    fisierIN >> n >> Q;
    for (US i = 1; i <= n; ++i)
    {
        fisierIN >> v[i];
    }
    std::sort(v + 1, v + n + 1);
    construct_partial_sums_vector();

    std::ofstream fisierOUT("cb3.out");
    for (UL i = 0; i < Q; ++i)
    {
        fisierIN >> S;
        fisierOUT << binary_search() << "\n";
    }
}


// ID: #2789.