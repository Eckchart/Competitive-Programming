#include <iostream>
using namespace std;
using LL = long long;


void binary_search(const LL &n, const LL &k)
{
    LL left = 2, right = k, a1;
    while (left <= right)
    {
        a1 = (left + right) / 2;
        // 'a1 * ((k - a1) * (k - a1 - 1) + 4)' is also equivalent to this...
        const LL &cur_sum = ((k - a1 + 1) * (a1 + k) / 2) - (k - a1);

        if (cur_sum > n)
        {
            left = a1 + 1;
        }
        else
        {
            right = a1 - 1;
        }
    }
    a1 = left;
    const LL &rem = n - (((k - a1 + 1) * (a1 + k)) / 2 - (k - a1));

    // Equivalent to: k - a1 + 1 == k - 2 + 1.
    // Second condition because we might get a case where
    // all the numbers between 2 and k exactly add up to n (given
    // the conditions in the problem)!
    if (a1 == 2 && rem != 0)
    {
        cout << -1;
    }
    else
    {
        // If 'rem' > 0, then after resolving (above) edge cases, there *has* to be
        // a number in [2, a1) (let's call it 'q'), such that rem = q - 1.
        cout << k - a1 + 1 + (rem > 0);
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    LL n, k;
    cin >> n >> k;

    if (n <= k)
    {
        cout << 1 - (n == 1);
    }
    else
    {
        binary_search(n, k);
    }
}