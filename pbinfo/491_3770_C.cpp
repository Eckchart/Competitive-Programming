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
    ifstream cin("bisectoare.in");
    ofstream cout("bisectoare.out");

    int cur_nr, res{};
    while (cin >> cur_nr)
    {
        res ^= cur_nr;
    }

    cout << res;
}
