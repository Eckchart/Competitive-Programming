#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("fibonacci3.in");
ofstream cout("fibonacci3.out");
#endif
#define cin ::cin
#define cout ::cout
unordered_set<ll> fib_nrs{0, 1};
int n, res;
vector<ll> nrs;


void back(const int idx)
{
    static ll cur_sum{};
    static int nr_taken{};
    if (idx == n)
    {
        res += nr_taken && fib_nrs.count(cur_sum);
        return;
    }

    // take
    ++nr_taken;
    cur_sum += nrs[idx];
    back(idx + 1);
    cur_sum -= nrs[idx];
    --nr_taken;

    // don't take
    back(idx + 1);
}


int main()
{
    cin >> n;
    nrs.resize(n);
    ll tot_sum{};
    for (auto &nr : nrs)
    {
        cin >> nr;
        tot_sum += nr;
    }
    fib_nrs.reserve(4 * 89);
    fib_nrs.max_load_factor(0.25);
    for (ll first = 1, sec = 1; sec + first <= tot_sum; )
    {
        const ll aux = sec;
        sec += first;
        first = aux;
        fib_nrs.emplace(sec);
    }
    back(0);
    cout << res;
}


// ID: #3347.
