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
    cin.tie(0)->sync_with_stdio(0);

    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    sort(a.rbegin(), a.rend());  // biggest nr. is at beg.
    for (auto &nr : b)
    {
        cin >> nr;
    }
    sort(b.rbegin(), b.rend());  // biggest nr. is at beg.

    int ans{};
    for (auto &nr : a)
    {
        if (b.empty() || b.back() != 0)
        {
            break;
        }
        if (nr & 1)
        {
            --nr;
            b.pop_back();
            ++ans;
        }
    }
    while (!a.empty() && !b.empty())
    {
        if (a.back() - (1 << b.back()) < 0)
        {
            a.pop_back();
            continue;
        }
        a.back() -= 1 << b.back();
        b.pop_back();
        ++ans;
    }

    cout << ans;
}


// To remember lol: the difference in execution time between gnu c++11 and gnu c++17 is quite
// astounding (and apparently gnu c++14 is faster than both? lol), so maybe try changing compilers
// (at least in contests) if something TLEs, who knows what can happen ;p (THOUGH, I guess you shouldn't
// rely on this so much, if the country's OI still uses gnu c++11, so after a while you should still find
// *actual* ways to optimise your program, *OTHER* than these hAcKy ones!!).
