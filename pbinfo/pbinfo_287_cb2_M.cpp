#include <iostream>
typedef unsigned short US;
typedef unsigned long UL;
/* 1 <= n <= 100.000;
 * 1 <= Q <= 100.000;
 * 1 <= element of array <= 1.000;
 * 1 <= x, s <= 1.000.000.000.
 */
UL n, Q;
UL x, s;
US cur_max_elem = 0;
US v[100001], M[100001];
UL S[100001];


inline UL seq_sum(US& i, US& j)
{
    return S[j] - S[i - 1];
}


UL binary_search()
{
    if (x < v[1] || v[1] > s)
    {
        return 0;
    }
    
    UL beg = 1, end = n, middle;
    while (beg <= end)
    {
        middle = (end + beg) / 2;
        if (S[middle] <= s && M[middle] <= x &&
           (S[middle + 1] > s || M[middle + 1] > x))
        {
            return middle;             
        }
        if (S[middle] <= s && M[middle] <= x)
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


int main()
{
    std::cin >> n;
    for (UL i = 1; i <= n; ++i)
    {
        std::cin >> v[i];
        if (v[i] > cur_max_elem)
        {
            cur_max_elem = v[i];
        }
        // also constructing partial sums matrix.
        S[i] = S[i - 1] + v[i];
        M[i] = cur_max_elem;
    }
    std::cin >> Q;
    for (UL i = 0; i < Q; ++i)
    {
        std::cin >> x >> s;
        std::cout << binary_search() << "\n";
    }
} 


// ID: #2443.