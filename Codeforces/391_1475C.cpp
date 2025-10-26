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
const int MAX_NR = 2e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll k;
        cin >> k >> k >> k;  // We don't actually need 'a' or 'b'.

        vector<pi> pairs(k);
        for (auto &pair : pairs)
        {
            cin >> pair.first;
        }
        for (auto &pair : pairs)
        {
            cin >> pair.second;
        }

        // Much faster than 'static vector<vector<int>> occ(2, vector<int>(MAX_NR + 1))',
        // 'static int occ[MAX_NR + 1][2]{}', *'static pi occ[MAX_NR + 1]{}'* (!!) or anything
        // else... Can obviously also declare it as a global array, but why do that, when
        // the 'static' option is much nicer, imo; also, I can't declare it without 'static'
        // or something, because it'd take 1.6 MB of stack memory, which is too much on
        // Windows (though I can probably manually increase it, even on Windows, but meh)..
        static int occ[2][MAX_NR + 1]{};
        ll res = (k * (k - 1)) / 2;
        for (int i = k - 1; ~i; --i)
        {
            const pi &cur_pair = pairs[i];

            res -= occ[0][cur_pair.first]++ + occ[1][cur_pair.second]++;
        }

        for (int i : {0, 1})
        {
            // Obviously much faster than doing it manually with a 'for', but also
            // much faster than 'fill(begin(occ[i]), end(occ[i]), 0);'; in fact,
            // these 2 options have about the same runtime when used and submitted
            // as solutions (~1950 ms., barely enough ;d).
            memset(occ[i], 0, sizeof occ[i]);
        }

        cout << res << "\n";
    }
}
