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


int get_nr_digs(int nr, const int base)
{
    if (base == 1)
    {
        return 1e9;
    }
    int res{};
    for ( ; nr; nr /= base, ++res)
        ;
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int a, b;
        cin >> a >> b;

        int res{};
        for (; get_nr_digs(a, b) > get_nr_digs(a, b + 1); ++b, ++res)
            ;
        
        res += get_nr_digs(a, b);
        cout << res << "\n";
    }
}
