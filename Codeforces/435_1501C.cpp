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
const int MAX_NR = 5e6;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    unordered_map<int, pi> sums;
    sums.reserve(4 * MAX_NR);
    sums.max_load_factor(0.25);
    const int bound = min(3164, n);
    for (int i = 0; i < bound; ++i)
    {
        for (int j = i + 1; j < bound; ++j)
        {
            if (sums.count(nrs[i] + nrs[j]))
            {
                const auto &pair1 = sums[nrs[i] + nrs[j]];
                bool are_pairwise_distinct{true};
                for (const int idx1 : {pair1.first, pair1.second})
                {
                    for (const int idx2 : {i, j})
                    {
                        are_pairwise_distinct &= idx1 != idx2;
                    }
                }
                if (!are_pairwise_distinct)
                {
                    continue;
                }

                cout << "YES\n";
                cout << pair1.first + 1 << " " << pair1.second + 1 << " " << i + 1 << " " << j + 1;
                return 0;
            }

            // Doesn't seem to be any difference in running time between
            // 'sums.insert({nrs[i] + nrs[j], {i, j}})' and the following:
            sums[nrs[i] + nrs[j]] = {i, j};
        }
    }

    cout << "NO";
}


// Key idea: Dirichlet's Principle.
// Way easier solution than the last (at least, to code, it's maybe a BIT harder to understand
// that this is also fine and correct and all ;d).
