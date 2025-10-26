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
        string s1, s2;
        cin >> s1 >> s2;
        const int len1 = s1.size(), len2 = s2.size();

        int max_valid_len{};
        for (int cur_len = 1; cur_len <= min(len1, len2); ++cur_len)
        {
            for (int beg1 = 0; beg1 + cur_len - 1 < len1; ++beg1)
            {
                for (int beg2 = 0; beg2 + cur_len - 1 < len2; ++beg2)
                {
                    if (s1.substr(beg1, cur_len) == s2.substr(beg2, cur_len))
                    {
                        max_valid_len = cur_len;
                    }
                }
            }
        }

        cout << len1 + len2 - 2 * max_valid_len << "\n";
    }
}
