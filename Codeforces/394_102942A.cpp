#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int mod(const int a, const int m = 4)
{
    return (a % m + m) % m;
}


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

        int cur_dir{};
        for (const char chr : s)
        {
            if (chr == '0')
            {
                cur_dir = mod(1 + cur_dir);
            }
            else
            {
                cur_dir = mod(cur_dir - 1);
            }
        }

        static const string dirs = "ESWN";
        cout << dirs[cur_dir] << "\n";
    }
}
