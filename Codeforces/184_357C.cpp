#include <iostream>
#include <vector>
#include <set>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    set<int> alive;
    for (int knight = 1; knight <= n; ++knight)
    {
        alive.emplace(knight);
    }

    vector<int> res(n + 1);
    for (int i = 0; i < m; ++i)
    {
        int l, r, x;
        cin >> l >> r >> x;

        auto beg = alive.lower_bound(l), end = alive.upper_bound(r);
        for (auto it = beg; it != end; ++it)
        {
            if (*it != x)
            {
                res[*it] = x;
            }
        }
        // Doing the deletion here, and not in the 'for' itself because you can't
        // erase an element in an std::set whilst iterating that set (I believe that
        // is the reason for the segfault(s), and other errors shown when trying to do
        // it...).
        alive.erase(beg, end);
        alive.emplace(x);
    }

    for (int i = 1; i <= n; ++i)
    {
        cout << res[i] << " ";
    }
}
