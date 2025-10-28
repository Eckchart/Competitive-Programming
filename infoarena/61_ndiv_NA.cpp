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


int main()
{
    ifstream cin("ndiv.in");
    ofstream cout("ndiv.out");

    ll A, B;
    cin >> A >> B;

    auto solve = [&](const int nr) -> ll
    {
        auto get_cnt_range = [](const int left, const int right) -> int
        {
            return right - left + 1;
        };

        auto get_next_divisor = [&nr](const int quotient) -> int
        {
            return nr / quotient + 1;
        };

        // Works fine even when nr = 0, i.e. when we'll have 'get_cnt_range(1, 0)', surprisingly enough.
        ll res{get_cnt_range(nr / 2 + 1, nr)};
        for (int cur_divisor = 1, cur_quotient = nr / cur_divisor; cur_divisor <= nr / 2; cur_quotient = nr / (cur_divisor = get_next_divisor(cur_quotient)))
        {
            res += (ll)cur_quotient * get_cnt_range(nr / (cur_quotient + 1) + 1, nr / cur_quotient);
        }
        return res;
    };

    cout << solve(B) - solve(A - 1);
}
