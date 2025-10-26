#include <iostream>
#include <algorithm>  // std::sort()
typedef unsigned long UL;
/* 1 <= n, T <= 200.000;
 * 0 <= element of array <= 2.000.000.000;
 * 0 <= x <= y <= 2.000.000.000.
 */
UL n, T;
UL x, y;
UL v[200000];


UL binary_search(UL& beg_val)
{
    // edge cases
    if (beg_val <= v[0])
    {
        return 0;
    }
    if (beg_val > v[n - 1])
    {
        return n;
    }
    if (beg_val == v[n - 1])
    {
        return n - 1;
    }
    
    UL beg = 0, end = n - 1, middle = (end + beg) / 2;
    while (beg <= end)
    {
        middle = (end + beg) / 2;
        if (v[middle] >= beg_val && v[middle - 1] < beg_val)
        {
            return middle;
        }
        if (v[middle] >= beg_val)
        {
            end = middle - 1;
        }
        else
        {

            beg = middle + 1; 
        }
    }
    return middle;
}


UL binary_search2(UL& end_val)
{
    // edge cases
    if (end_val >= v[n - 1])
    {
        return n - 1;
    }
    if (end_val < v[0])
    {
        return -1;
    }
    if (end_val == v[0])
    {
        return 0;
    }
    
    UL beg = 0, end = n - 1, middle = (end + beg) / 2;
    while (beg <= end)
    {
        middle = (end + beg) / 2;
        if (v[middle] <= end_val && v[middle + 1] > end_val)
        {
            return middle;
        }
        if (v[middle] <= end_val)
        {
            beg = middle + 1;
        }
        else
        {
            end = middle - 1;
        }
    }
    return middle;
}


UL result(UL& a, UL& b)
{
    return binary_search2(b) - binary_search(a) + 1;
}


int main()
{
    std::cin >> n >> T;
    for (UL i = 0; i < n; ++i)
    {
        std::cin >> v[i];
    }
    std::sort(v, v + n);
    for (UL i = 0; i < T; ++i)
    {
        std::cin >> x >> y;
        std::cout << result(x, y) << "\n";
    }
}

// trash.


// ID: #2276.