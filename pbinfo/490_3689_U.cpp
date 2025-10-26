#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
int n, m;

ifstream fin("2gen.in");
ofstream fout("2gen.out");


void solve(const int idx)
{
    static vector<int> nrs, occ(n + 1);

    if (idx == m)
    {
        if (all_of(begin(occ) + 1, end(occ), [](const int occ_nr) { return occ_nr <= 2; }))
        {
            for (const int nr : nrs)
            {
                fout << nr << " ";
            }
            fout << "\n";
        }
        return;
    }

    for (int i = 1; i <= n; ++i)
    {
        ++occ[i];
        nrs.emplace_back(i);
        solve(idx + 1);
        nrs.pop_back();
        --occ[i];
    }
}


int main()
{
    fin >> n >> m;

    solve(0);
}
