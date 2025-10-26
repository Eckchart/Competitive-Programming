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
    ifstream cin("pitici.in");
    ofstream cout("pitici.out");

    int N;
    cin >> N;

    vector<int> A(N);
    for (int &nr : A)
    {
        cin >> nr;
    }
    vector<ll> B(N);
    for (ll &nr : B)
    {
        cin >> nr;
    }

    vector<ll> pref_A(N, A.front());
    for (int i = 1; i < N; ++i)
    {
        pref_A[i] = pref_A[i - 1] + A[i];
    }

    vector<int> mars(N);
    for (int dwarf_pos = 0; dwarf_pos < N; ++dwarf_pos)
    {
        // No, 'B[dwarf_pos] + (dwarf_pos ? pref_A[dwarf_pos - 1] : 0)' doesn't overflow, since the expression can be at most
        // 10^18 + (MAX_N - 1) * 10^9 = 10^18 + (2 * 10^5 - 1) * 10^9 = 1000000000000000000 + 199999000000000 = 1.000.199.999.000.000.000 < 2^63.
        const int stop_pos = lower_bound(begin(pref_A), end(pref_A), B[dwarf_pos] + (dwarf_pos ? pref_A[dwarf_pos - 1] : 0)) - begin(pref_A);
        ++mars[dwarf_pos];
        if (stop_pos + 1 < N)
        {
            --mars[stop_pos + 1];
        }
    }
    partial_sum(begin(mars), end(mars), begin(mars));

    const int max_nr = *max_element(begin(mars), end(mars));
    cout << max_nr << " " << count(begin(mars), end(mars), max_nr);
}
