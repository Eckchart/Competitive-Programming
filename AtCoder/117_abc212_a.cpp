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

    int A, B;
    cin >> A >> B;

    if (0 < A && B == 0)
    {
        cout << "Gold";
    }
    else if (A == 0 && 0 < B)
    {
        cout << "Silver";
    }
    else
    {
        cout << "Alloy";
    }
}
