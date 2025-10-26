#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
ll t, w, b;


ll get_gcd_lcm(ll a, ll b, const bool want_gcd)
{
    ll aux_a{a}, aux_b{b};
    while (b)
    {
        ll temp = b;
        b = a % b;
        a = temp;
    }
    if (want_gcd)
    {
        return a;
    }

    const ll &gcd = a;
    if (aux_a / gcd > t / aux_b)
    {
        return -1;
    }
    return (aux_a / gcd) * aux_b;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> t >> w >> b;

    const ll lcm = get_gcd_lcm(w, b, false);
    // If 'lcm' = -1, then that just means that lcm(w, b) > t, and so the number of cases
    // where Willman and Bolt tie is equal to 'min(t, min(w, b) - 1)'.
    if (lcm == -1)
    {
        ll num = min(t, min(w, b) - 1), denom = t;
        ll gcd_frac = get_gcd_lcm(num, denom, true);
        num /= gcd_frac, denom /= gcd_frac;

        cout << num << "/" << denom;
        return 0;
    }

    if (t % lcm >= min(w, b) - 1)
    {
        ll num = min(w, b) * (t / lcm + 1) - 1, denom = t;
        ll gcd_frac = get_gcd_lcm(num, denom, true);
        num /= gcd_frac, denom /= gcd_frac;

        cout << num << "/" << denom;
    }
    else
    {
        ll num = min(w, b) * (t / lcm) + t % lcm, denom = t;
        ll gcd_frac = get_gcd_lcm(num, denom, true);
        num /= gcd_frac, denom /= gcd_frac;

        cout << num << "/" << denom;
    }
}