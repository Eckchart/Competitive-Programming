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


inline ll f(const ll N, const ll K)
{
    return min(K - 1, 2 * N - (K - 1));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll N, K;
    cin >> N >> K;

    ll res = 0;
    for (ll cur_sum = max(2ll, 2 + K); cur_sum <= min(2 * N, 2 * N + K); ++cur_sum)
    {
        res += f(N, cur_sum) * f(N, cur_sum - K);
    }

    cout << res;
}
