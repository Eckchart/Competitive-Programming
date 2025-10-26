#include "bits/stdc++.h"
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
    ifstream cin("aproape.in");
    ofstream cout("aproape.out");

    int V;
    ll N;
    cin >> V >> N;

    if (V == 1)
    {
        int res{1};
        for ( ; N /= 10; ++res)
            ;
        cout << res;
        return 0;
    }

    auto get_nrs_close_to = [](ll nr) -> unordered_set<string>
    {
        if (nr == 0)
        {
            return {"1"};
        }
        
        unordered_set<string> res;
        string aux_nr = to_string(nr);
        const int nr_digs = aux_nr.size();
        for (int idx = nr_digs - 1; nr; nr /= 10, --idx)
        {
            if (nr % 10 != 0 && (idx || nr_digs == 1 || nr % 10 != 1))
            {
                --aux_nr[idx];
                res.emplace(aux_nr);
                ++aux_nr[idx];
            }
            if (nr % 10 != 9)
            {
                ++aux_nr[idx];
                res.emplace(aux_nr);
                --aux_nr[idx];
            }
        }
        return res;
    };

    if (V == 2)
    {
        cout << get_nrs_close_to(N).size();
    }
    else
    {
        const unordered_set<string> nrs_close_to_N = get_nrs_close_to(N);
        unordered_set<string> res;
        res.reserve(1 << 9);
        res.max_load_factor(0.25);
        for (const string &nr : nrs_close_to_N)
        {
            const auto res_vec = get_nrs_close_to(stoll(nr));
            res.insert(begin(res_vec), end(res_vec));
        }

        cout << res.size();
    }
}
