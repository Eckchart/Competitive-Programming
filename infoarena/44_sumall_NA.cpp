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
using big_nr = int[100];


void Add(big_nr &x, big_nr &y)
{
    x[0] = max(x[0], y[0]);
    int t = 0;
    for (int i = 1; i <= x[0]; ++i, t /= 10)
    {
        x[i] = (t += x[i] + y[i]) % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


void multiply(big_nr &x, ull y)
{
    ull t = 0;
    for (int i = 1; i <= x[0]; ++i, t /= 10)
    {
        x[i] = (t += x[i] * y) % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


int main()
{
    ull fac[20]{1}, pow10[20]{1};
    for (int nr = 1; nr <= 19; ++nr)
    {
        fac[nr] = fac[nr - 1] * nr;
        pow10[nr] = pow10[nr - 1] * 10;
    }
    
    ifstream cin("sumall.in");
    ofstream cout("sumall.out");

    ull nr;
    cin >> nr;

    int dig_occ[10]{}, nr_digs{};
    for (; nr; ++dig_occ[nr % 10], ++nr_digs, nr /= 10)
        ;
        /* assert(nr_digs < 20); */

    big_nr res{1, 0};
    for (int dig = 1; dig <= 9; ++dig)
    {
        if (dig_occ[dig])
        {
            for (int exp10 = 0; exp10 < nr_digs; ++exp10)
            {
                ull nr_perms = fac[nr_digs - 1];
                for (int perm_dig = 1; perm_dig <= 9; ++perm_dig)
                {
                    nr_perms /= fac[dig_occ[perm_dig] - (perm_dig == dig)];
                }

                big_nr cur_res{1, dig};
                multiply(cur_res, pow10[exp10]);
                multiply(cur_res, nr_perms);
                Add(res, cur_res);
            }
        }
    }

    for (int dig_idx = res[0]; dig_idx >= 1; --dig_idx)
    {
        cout << res[dig_idx];
    }
}
