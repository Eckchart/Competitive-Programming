#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        string s;
        cin >> n >> k >> s;

        int left, right;
        for (left = 0, right = n - 1; s[left] != '*' || s[right] != '*'; left += s[left] != '*', right -= s[right] != '*')
            ;
        s[left] = s[right] = 'x';
        while (left < right)
        {
            int last_good{-1};
            for (int j = left + 1; j <= right && j - left <= k; ++j)
            {
                if (s[j] == '*' || s[j] == 'x')
                {
                    last_good = j;
                }
            }
            assert(~last_good);
            s[left = last_good] = 'x';
        }

        cout << count(begin(s), end(s), 'x') << '\n';
    }
}
