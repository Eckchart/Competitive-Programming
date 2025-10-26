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
    cout.precision(2);
    cout.flags(ios::fixed);

    int n, GMax;
    cin >> n >> GMax;

    vector<pi> objs(n);
    for (auto &obj : objs)
    {
        cin >> obj.first >> obj.second;
    }
    sort(begin(objs), end(objs), [](const pi &obj1, const pi &obj2)
    {
        return obj1.second * obj2.first > obj2.second * obj1.first;
    });

    double res{};
    for (const auto &obj : objs)
    {
        if (GMax <= 0)
        {
            break;
        }

        if (GMax >= obj.first)
        {
            res += obj.second;
            GMax -= obj.first;
        }
        else
        {
            res += (double)GMax / obj.first * obj.second;
            GMax = 0;
        }
    }
    cout << res;
}
