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

    int N, C;
    cin >> N >> C;

    map<int, ll> endpoints_money;
    while (N--)
    {
        int a, b, c;
        cin >> a >> b >> c;

        endpoints_money[a] += c;
        endpoints_money[b + 1] -= c;
    }

    int prev_endpoint{};
    ll cost_so_far{}, ans{};
    for (const auto &cur_endpoint_money : endpoints_money)
    {
        if (prev_endpoint == 0)
        {
            prev_endpoint = cur_endpoint_money.first;
            cost_so_far += cur_endpoint_money.second;
        }
        else
        {
            ans += min((ll)C, cost_so_far) * (cur_endpoint_money.first - prev_endpoint);
            cost_so_far += cur_endpoint_money.second;
            prev_endpoint = cur_endpoint_money.first;
        }
    }

    cout << ans;
}
