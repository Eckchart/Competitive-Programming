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
    ifstream cin("tomi.in");
    ofstream cout("tomi.out");

    int N, K;
    cin >> N >> K;

    vector<bitset<60>> nrs(N);
    for (auto &bit_nr : nrs)
    {
        ll nr;
        cin >> nr;
        bit_nr = bitset<60>(nr);
    }

    auto update = [&](bitset<60> &res, const int pos) -> void
    {
        res[pos] = 0;
        int nr_good{};
        for (int i = 0; i < N && nr_good < K; ++i)
        {
            // Right-hand-side checks if 'res' is a mask for 'nrs[i]' ('res' must be >= 'nrs[i]' for this to even be possible, obvs).
            nr_good += (res & nrs[i]) == nrs[i];
        }

        res[pos] = nr_good != K;
    };
    
    bitset<60> res = move(bitset<60>().set());
    for (int i = 59; ~i; --i)
    {
        update(res, i);
    }

    cout << res.to_ullong();
}


// A bit hard to see this is correct, heh.
