#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll n;
        cin >> n;

        vector<pair<int, ll>> prime_fac;
        for (ll i = 2; i * i <= n; ++i)
        {
            int cur_pow = 0;
            while (n % i == 0)
            {
                n /= i;
                ++cur_pow;
            }

            if (cur_pow)
            {
                prime_fac.push_back({cur_pow, i});
            }
        }
        if (n > 1)
        {
            prime_fac.push_back({1, n});
        }

        sort(begin(prime_fac), end(prime_fac), greater<pair<int, ll>>());

        cout << prime_fac.front().first << "\n";
        while (--prime_fac.front().first)
        {
            cout << prime_fac.front().second << " ";
        }
        ll other_nr = prime_fac.front().second;
        for (int i = 1; i < prime_fac.size(); ++i)
        {
            while (prime_fac[i].first--)
            {
                other_nr *= prime_fac[i].second;
            }
        }

        cout << other_nr << "\n";
    }
}
