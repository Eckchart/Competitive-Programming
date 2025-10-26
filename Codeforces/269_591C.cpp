#include "bits/stdc++.h"
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_N = 5e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &nr : a)
    {
        cin >> nr;
    }

    bitset<MAX_N> is_stable;
    list<int> stable_poss;
    for (int i = 0; i < n; ++i)
    {
        is_stable[i] = i == 0 || i == n - 1 ? 1 : a[i] == a[i - 1] || a[i] == a[i + 1];
        if (is_stable[i])
        {
            stable_poss.emplace_back(i);
        }
    }

    vector<int> res = a;
    int nr_turns = 0;
    while (true)
    {
        static vector<int> to_update;
        for (auto pos = begin(stable_poss); pos != end(stable_poss); pos = stable_poss.erase(pos))
        {
            if (*pos > 0 && !is_stable[*pos - 1])
            {
                res[*pos - 1] = res[*pos];
                is_stable[*pos - 1] = 1;
                to_update.emplace_back(*pos - 1);
            }
            if (*pos < n - 1 && !is_stable[*pos + 1])
            {
                res[*pos + 1] = res[*pos];
                is_stable[*pos + 1] = 1;
                to_update.emplace_back(*pos + 1);
            }
        }
        if (to_update.empty())
        {
            break;
        }

        while (!to_update.empty())
        {
            stable_poss.emplace_back(to_update.back());
            to_update.pop_back();
        }

        ++nr_turns;
    }

    cout << nr_turns << "\n";
    for (const int &nr : res)
    {
        cout << nr << " ";
    }
}
