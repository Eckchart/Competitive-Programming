#include <bits/stdc++.h>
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
        int n;
        string s;
        cin >> n >> s;

        deque<char> end_str;
        for (int i = 1; i <= 4; ++i)
        {
            end_str.emplace_front(s[n - i]);
        }

        string beg_str;
        bool found{false};
        for (int i = 0; !found; ++i)
        {
            string cur_res_str = beg_str;
            for (const char chr : end_str)
            {
                cur_res_str += chr;
            }
            if (cur_res_str == "2020")
            {
                found = true;
            }

            if (i == 4)
            {
                break;
            }
            end_str.pop_front();
            beg_str += s[i];
        }
    
        cout << (found ? "yEs\n" : "nO\n");
    }
}
