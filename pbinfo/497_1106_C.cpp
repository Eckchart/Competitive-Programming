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
    ifstream cin("progresie.in");
    ofstream cout("progresie.out");

    int N;
    cin >> N;

    vector<int> v(N);
    v[1] = 1, v[2] = 2, v[3] = 1;
    for (int cur_pow2 = 4; cur_pow2 < N; cur_pow2 <<= 1)
    {
        static int pref = 4;

        pref = pref * 2 + (v[cur_pow2] = pref + 1);
        const int rem_elems = N - cur_pow2 - 1;
        copy(begin(v) + 1, begin(v) + min(cur_pow2, rem_elems + 1), begin(v) + cur_pow2 + 1);
    }

    vector<int> a(N + 1);
    a[1] = 1;
    for (int i = 2; i <= N; ++i)
    {
        a[i] = a[i - 1] + v[i - 1];
    }

    for (int i = 1; i <= N; ++i)
    {
        cout << a[i] << " ";
    }
}
