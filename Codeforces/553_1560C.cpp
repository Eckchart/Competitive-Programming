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
// #define LOCAL


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    auto get_nr_at = [](const int col) -> int
    {
        return (col - 1) * (col - 1) + 1;
    };

    auto ceil_sqrt = [](const int nr) -> int
    {
        int root = sqrt(nr);
        for ( ; root * root > nr; --root)
            ;
        for ( ; root * root < nr; ++root)
            ;
        return root;
    };

    int t;
    cin >> t;
    while (t--)
    {
        int k;
        cin >> k;

        const int cand_col = ceil_sqrt(k);
        if (k < get_nr_at(cand_col) + cand_col)
        {
            cout << k - get_nr_at(cand_col) + 1 << " " << cand_col << "\n";
        }
        else
        {
            cout << cand_col << " " << get_nr_at(cand_col + 1) - k << "\n";
        }
    }
}
