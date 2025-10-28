#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


ll gcd(ll a, ll b)
{
    while (b)
    {
        ll aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


// Extended Euclidean Algorithm.
ll mod_inverse(const ll a, const ll m)
{
    ll old_r = a, r = m;
    ll old_s = 1, s = 0;
    ll old_t = 0, t = 1;
    ll q, new_r, new_s, new_t;
    while (r != 0)
    {
        q = old_r / r;
        new_s = old_s - s * q;
        new_t = old_t - t * q;
        new_r = old_r % r;
        old_r = r, r = new_r;
        old_s = s, s = new_s;
        old_t = t, t = new_t;
    }

    return old_s + m * (old_s < 0);
};


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;

    while (T--)
    {
        ll N, S, K;
        cin >> N >> S >> K;
        ll their_gcd = gcd(K, N);

        if ((N - S) % their_gcd)
        {
            cout << "-1\n";
        }
        else
        {
            const ll K1 = K / their_gcd, P1 = (N - S) / their_gcd, N1 = N / their_gcd;

            cout << (P1 * mod_inverse(K1, N1)) % N1 << "\n";
        }
    }
}


// See https://cp-algorithms.com/algebra/linear_congruence_equation.html, as well.
