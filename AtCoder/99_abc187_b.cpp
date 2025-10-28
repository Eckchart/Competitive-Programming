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

    int N;
    cin >> N;

    vector<pi> pnts(N);
    for (pi &pnt : pnts)
    {
        cin >> pnt.first >> pnt.second;
    }

    int res{};
    for (int i = 0; i < N; ++i)
    {
        for (int j = i + 1; j < N; ++j)
        {
            const int num = pnts[i].second - pnts[j].second, denom = pnts[i].first - pnts[j].first;

            // duh..
            res += abs(denom) >= abs(num);
        }
    }

    cout << res;
}
