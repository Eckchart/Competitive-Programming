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
// #define LOCAL


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    string pin;
    cin >> pin;

    if (all_of(begin(pin), end(pin), [&](const char chr) { return chr == pin.front(); }))
    {
        cout << "Weak";
    }
    else
    {
        bool all_consec{true};
        for (int i = 1; i < 4 && all_consec; ++i)
        {
            all_consec &= (pin[i] - '0') == (pin[i - 1] - '0' + 1) % 10;
        }
        cout << (all_consec ? "Weak" : "Strong");
    }
}
