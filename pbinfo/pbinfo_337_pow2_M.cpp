#include <iostream>
#include <algorithm>
using US = unsigned short;
using UL = unsigned long;
UL n;
UL res_nr;
UL a[100001], pows2[31];


inline void precalc_pows2()
{
    pows2[0] = 1;
    for (US i = 1; i <= 30; ++i)
    {
        pows2[i] = pows2[i - 1] * 2;
    }
}


// O(n * log(n) * log(n)); I don't really
// get the solution which uses hashes, since
// it would appear we don't have enough
// space for that...
void get_nr_pairs()
{
    // Iterate through the initial, now sorted, array 
    for (UL i = 1, j = 1; i <= n - 1; ++i, j = 1)
    {
        // get lowest power of 2, *strictly* higher than
        // current element of intial, sorted, array.
        while (pows2[j] <= a[i])
        {
            ++j;
        }

        // iterate through all the powers of 2, up until
        // the one which is <= with 10**9 + 10**9 (since
        // that is the maximum value of a given element
        // of the array).
        for (; j <= 30; ++j)
        {
            UL left = i + 1, right = n, mid;
            while (left <= right)
            {
                mid = (left + right) / 2;
                if (a[i] + a[mid] == pows2[j])
                {
                    // go left (i.e. get all duplicates
                    // leftwards of the current position).
                    while (pows2[j] - a[i] == a[mid] &&
                           // > left doesn't work
                           mid >= left)
                    {
                        ++res_nr;
                        --mid;
                    }

                    // reset;
                    // + 1 because we already took into account
                    // current index above (when going left).
                    mid = ((left + right) / 2) + 1;

                    // go right (i.e. get all duplicates
                    // rightwards of the current position)
                    while (pows2[j] - a[i] == a[mid] &&
                           // < right doesn't work
                           mid <= right)
                    {
                        ++res_nr;
                        ++mid;
                    }
                    break;
                }
                // equivalently, pows2[j] - a[i] > a[mid].
                else if (a[i] + a[mid] < pows2[j])
                {
                    left = mid + 1;
                }
                else
                {
                    right = mid - 1;
                }
            }
        }
    }
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    precalc_pows2();

    std::cin >> n;
    for (UL i = 1; i <= n; ++i)
    {
        std::cin >> a[i];
    }
    std::sort(a + 1, a + n + 1);

    get_nr_pairs();
    
    std::cout << res_nr;
}


// ID: #2239.