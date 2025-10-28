#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


ll solve(const ll HP)
{
    if (HP == 1)
    {
        return 1;
    }

    return 1 + (solve(HP >> 1) << 1);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll H;
    cin >> H;

    cout << solve(H);
}


// The answer is also equal to the smallest power of 2, *strictly* greater
// than 'H', *minus 1*, and that can be understood by drawing the perfect
// binary tree of the process and seeing that there will be 1 number at depth
// 0, 2 numbers at depth 1, 4 numbers at depth 2, ..., 2^k numbers at depth k,
// and so the answer will then just be 'sum {i = 0, floor(log2(H))} (2^i)', which is
// not hard to show that it's equal to (in this case) 2^(log2(H) + 1) - 1.
// That is:

/*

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
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll H;
    cin >> H;

    ll res{1};
    for (; res <= H; res *= 2)
        ;

    cout << --res;
}

*/
