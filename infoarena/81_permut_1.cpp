#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("permut.in");
ofstream cout("permut.out");
#endif


int main()
{
    int N;
    ::cin >> N;
    vector<ll> A(N), B(N);
    for (auto &nr : A)
    {
        ::cin >> nr;
    }
    for (auto &nr : B)
    {
        ::cin >> nr;
    }

    sort(begin(A), end(A));
    sort(begin(B), end(B));
    ::cout << inner_product(begin(A), end(A), begin(B), 0ll);
}
