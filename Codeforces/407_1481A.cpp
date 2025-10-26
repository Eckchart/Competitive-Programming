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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int px, py;
        string s;
        cin >> px >> py >> s;

        bool cond1{false}, cond2{false};
        if (px < 0)
        {
            cond1 = count(begin(s), end(s), 'L') >= -px;
        }
        else
        {
            cond1 = count(begin(s), end(s), 'R') >= px;
        }
        if (py < 0)
        {
            cond2 = count(begin(s), end(s), 'D') >= -py;
        }
        else
        {
            cond2 = count(begin(s), end(s), 'U') >= py;
        }
        cout << (cond1 && cond2 ? "Yes\n" : "NO\n");
    }
}
