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

    vector<pi> voters(N);
    ll tot_sum_Aoki{};
    for (auto &cur_city_voters : voters)
    {
        cin >> cur_city_voters.first >> cur_city_voters.second;

        tot_sum_Aoki += cur_city_voters.first;
    }
    sort(begin(voters), end(voters), [](const pi &voter_city1, const pi &voter_city2)
    {
        return 2ll * voter_city1.first + voter_city1.second > 2ll * voter_city2.first + voter_city2.second;
    });

    int i;
    for (i = 0; i < N; ++i)
    {
        static ll cur_sum_Takahashi{};

        if ((cur_sum_Takahashi += 2ll * voters[i].first + voters[i].second) > tot_sum_Aoki)
        {
            break;
        }
    }
    /* assert(i != N); */  // Quite important that that condition be true.
    
    cout << i + 1;
}
