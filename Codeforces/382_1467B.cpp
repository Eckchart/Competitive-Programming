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
const int MAX_N = 3e5;
int n;


inline bool is_smthn(const int idx, const vector<int> &nrs)
{
    assert(0 < idx && idx < n - 1);
    return (nrs[idx] > nrs[idx - 1] && nrs[idx] > nrs[idx + 1]) || (nrs[idx] < nrs[idx - 1] && nrs[idx] < nrs[idx + 1]);
}


int get_cur_ans(const int i, const vector<int> &nrs, const bitset<MAX_N> &was_smthn)
{
    int cur_ans{};
    for (int j = max(1, i - 1); j <= min(n - 2, i + 1); ++j)
    {
        cur_ans += !is_smthn(j, nrs) && was_smthn[j];
        cur_ans -= is_smthn(j, nrs) && !was_smthn[j];
    }
    return cur_ans;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        cin >> n;

        vector<int> nrs(n);
        for (int i = 0; i < n; ++i)
        {
            cin >> nrs[i];
        }

        int nr_smthns{};
        bitset<MAX_N> was_smthn;
        for (int i = 1; i < n - 1; ++i)
        {
            nr_smthns += was_smthn[i] = is_smthn(i, nrs);
        }

        int best_can_remove{};
        for (int i = 1; i < n - 1; ++i)
        {
            vector<int> vals{nrs[i - 1], nrs[i + 1]};
            for (const int val : vals)
            {
                const int aux{nrs[i]};
                nrs[i] = val;
                best_can_remove = max(best_can_remove, get_cur_ans(i, nrs, was_smthn));
                nrs[i] = aux;
            }
        }

        cout << nr_smthns - best_can_remove << "\n";
    }
}
