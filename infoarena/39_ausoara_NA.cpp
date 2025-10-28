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
const int MAX_NR = 1e6, MAX_NR_ELEMS = 1e3;
array<int, MAX_NR + 1> min_occ, occ_subseqs, cur_occ;


int main()
{
    ifstream cin("ausoara.in");
    ofstream cout("ausoara.out");

    int N;
    cin >> N;

    fill(begin(min_occ), end(min_occ), MAX_NR_ELEMS);
    for (int i = 0; i < N; ++i)
    {
        int size;
        cin >> size;

        unordered_set<int> to_it_nrs;
        to_it_nrs.reserve(4 * size);
        to_it_nrs.max_load_factor(0.25);
        while (size--)
        {
            int nr;
            cin >> nr;

            to_it_nrs.emplace(nr);
            if (occ_subseqs[nr] == i)
            {
                ++occ_subseqs[nr];
            }
            ++cur_occ[nr];
        }

        for (const int nr : to_it_nrs)
        {
            min_occ[nr] = min(min_occ[nr], cur_occ[nr]);
            cur_occ[nr] = 0;
        }
    }
    
    vector<int> res;
    for (int nr = 1; nr <= MAX_NR; ++nr)
    {
        if (occ_subseqs[nr] == N)
        {
            for (int i = 0; i < min_occ[nr]; ++i)
            {
                res.emplace_back(nr);
            }
        }
    }

    cout << res.size() << " ";
    for (const int nr : res)
    {
        cout << nr << " ";
    }
}
