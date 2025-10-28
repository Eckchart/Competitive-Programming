#include <iostream>
#include <unordered_set>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline bool is_given(const int &nr, const unordered_set<int> &nrs)
{
    return nrs.find(nr) != end(nrs);
}


int main()
{
    cin.sync_with_stdio(0);

    int X, N;
    cin >> X >> N;

    unordered_set<int> nrs;
    nrs.reserve(4 * 100);
    nrs.max_load_factor(0.25);
    while (N--)
    {
        int nr;
        cin >> nr;

        nrs.emplace(nr);
    }

    for (int cand = X; ; --cand)
    {
        if (!is_given(cand, nrs))
        {
            cout << cand;
            return 0;
        }
        if (!is_given(2 * X - cand, nrs))
        {
            cout << 2 * X - cand;
            return 0;
        }
    }
}
