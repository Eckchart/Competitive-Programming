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
    ifstream cin("tg.in");
    ofstream cout("tg.out");

    int N;
    cin >> N;

    // Precalculate square roots from 1 to N.
    vector<int> my_sqrt(N + 1);
    int cur_res = 1;
    for (int nr = 1; nr <= N; ++cur_res)
    {
        for ( ; nr < min(N + 1, (cur_res + 1) * (cur_res + 1)); my_sqrt[nr++] = cur_res)
            ;
    }

    // x[i] * i = smallest perfect square which is also a multiple of 'i'.
    vector<int> x(N + 1);
    for (int i = 1; i <= N; ++i)
    {
        if (x[i])
        {
            continue;
        }
        
        for (int k = 1; i * k * k <= N; ++k)
        {
                /* assert(x[i * k * k] == 0); */
            x[i * k * k] = i;
        }
    }

    int res{};
    for (int a = 1; a <= N; ++a)
    {
        res += my_sqrt[N / x[a]] - my_sqrt[a / x[a]];
    }

    cout << res;
}

