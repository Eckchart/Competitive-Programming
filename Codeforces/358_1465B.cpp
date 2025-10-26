#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


bool is_div_by_digs(ll a)
{
    ll aux_a = a;
    while (a)
    {
        if (a % 10 && aux_a % (a % 10))
        {
            return false;
        }
        a /= 10;
    }
    return true;
}


void print_div_range(ll left, ll right)
{
    for (ll nr = left; nr <= right; ++nr)
    {
        if (is_div_by_digs(nr))
        {
            cout << nr << " ";
        }
    }
    cout << endl;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        ll n;
        cin >> n;

        for (; !is_div_by_digs(n); ++n)
            ;
        cout << n << "\n";
    }
}
