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


int main()
{
    ifstream cin("invinv.in");
    ofstream cout("invinv.out");

    int T;
    cin >> T;

    while (T--)
    {
        int N, K;
        cin >> N >> K;

        vector<int> res_perm;
        res_perm.reserve(N);
        ll cur_nr_inversions{};
        int i;
        for (i = N; cur_nr_inversions + i - 1 < K; res_perm.emplace_back(i), cur_nr_inversions += i-- - 1)
            ;
        int j;
        for (j = N - 1; cur_nr_inversions + N - 1 - j != K; --j)
            ;
        int k;
        for (k = 1; k <= j - (N - i - 1) - 1; ++k)
        {
            res_perm.emplace_back(k);
        }
        res_perm.emplace_back(i);
        for (int len = res_perm.size(); len != N; ++k, ++len)
        {
            res_perm.emplace_back(k);
        }

        for (const int nr : res_perm)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
