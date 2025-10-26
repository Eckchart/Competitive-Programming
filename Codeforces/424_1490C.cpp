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
const int MAX_CBRT_SUMMAND = 1e4 - 1;


int main()
{
    unordered_set<ll> cubes;
    cubes.reserve(4 * MAX_CBRT_SUMMAND);
    cubes.max_load_factor(0.25);
    for (ll cube = 1; cube <= MAX_CBRT_SUMMAND; ++cube)
    {
        cubes.emplace(cube * cube * cube);
    }
    vector<ll> monotonic_cubes(begin(cubes), end(cubes));
    sort(begin(monotonic_cubes), end(monotonic_cubes));
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll x;
        cin >> x;

        bool found_sol{false};
        for (const ll cube : monotonic_cubes)
        {
            if (cube >= x)
            {
                break;
            }
            if (cubes.count(x - cube))
            {
                found_sol = true;
                break;
            }
        }

        cout << (found_sol ? "YES\n" : "nO\n");
    }
}
