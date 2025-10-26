#include <iostream>
#include <set>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    set<int> nrs;

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace(nr);
    }

    // It's obvious that if there are less than 3 distinct integers, it's always possible.
    if (nrs.size() <= 2)
    {
        cout << "YES";
    }
    // If there are more than 3 distinct integers, it's not possible.
    // Also see https://codeforces.com/blog/entry/47094?#comment-314891,
    // along with the problem's editorial.
    else if (nrs.size() >= 4)
    {
        cout << "NO";
    }
    else
    {
        auto it = begin(nrs);
        int rem_nrs[3];

        for (short i = 0; it != end(nrs); ++i, ++it)
        {
            rem_nrs[i] = *it;
        }

        // Again, only considering the 3-distinct-integers-case, it's not hard
        // to see the answer is "YES" iff the three integer are in an arithmetic
        // progression, i.e. the middle number is the arithmetic mean of the first
        // and last number, or, more "raw", if a, b, c are our integers, in this order,
        // then we output "YES" iff b - a = c - b.
        if (rem_nrs[1] - rem_nrs[0] != rem_nrs[2] - rem_nrs[1])
        {
            cout << "NO";
        }
        else
        {
            cout << "YES";
        }
    }
}
