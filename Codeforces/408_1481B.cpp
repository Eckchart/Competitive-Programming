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


int do_algo(const int n, vector<int> &heights)
{
    for (int i = 0; i < n - 1; ++i)
    {
        if (heights[i] < heights[i + 1])
        {
            ++heights[i];
            return i + 1;
        }
    }
    return -1;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;

        vector<int> heights(n);
        for (int &height : heights)
        {
            cin >> height;
        }

        int cnt{}, res_pos;
        while (~(res_pos = do_algo(n, heights)) && ++cnt != k)
            ;
        cout << (cnt == k ? res_pos : -1) << "\n";
    }
}
