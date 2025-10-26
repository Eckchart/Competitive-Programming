#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_N = 1e2, M = 1e9 + 7;
int n, k, d;
vector<vector<int>> mem(MAX_N + 1, {-1, -1});


// solve(a, x) = Number of paths of total weight = 'a', and x = 1
// if we've encountered a weight >= d so far, otherwise x = 0.
int solve(const int cur_total_weight, const bool enc_beq_d)
{
    if (cur_total_weight == 0 && enc_beq_d)
    {
        return 1;
    }
    if (cur_total_weight <= 0)
    {
        return 0;
    }

    int &ret = mem[cur_total_weight][enc_beq_d];
    if (~ret)
    {
        return ret;
    }
    ret = 0;

    for (int cur_weight = 1; cur_weight <= k; ++cur_weight)
    {
        ret = (ret + solve(cur_total_weight - cur_weight, enc_beq_d | (cur_weight >= d))) % M;
    }

    return ret;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> k >> d;

    cout << solve(n, false);
}
