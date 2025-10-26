#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        string s;
        cin >> s;
        const int len_str = s.size();
        
        int pos['z'];
        for (int i = 0; i < len_str; ++i)
        {
            pos[s[i] - 'a'] = i;
        }
        deque<char> built_str{'a'};
        bool is_good{true};
        for (char chr = 'b'; chr < len_str + 'a' && is_good; ++chr)
        {
            bool placed{false};
            if (pos[chr - 'a'] - 1 >= 0 && s[pos[chr - 'a'] - 1] == built_str.back())
            {
                built_str.emplace_back(chr);
                placed = true;
            }
            if (pos[chr - 'a'] + 1 < len_str && s[pos[chr - 'a'] + 1] == built_str.front())
            {
                built_str.emplace_front(chr);
                placed = true;
            }
            is_good &= placed;
        }

        string res_str;
        res_str.reserve(len_str);
        while (!built_str.empty())
        {
            res_str.push_back(built_str.front());
            built_str.pop_front();
        }
        cout << (res_str == s ? "yEs\n" : "nO\n");
    }
}
