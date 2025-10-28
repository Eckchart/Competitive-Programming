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

    int Q;
    cin >> Q;
    priority_queue<ll, vector<ll>, greater<ll>> nrs;
    ll type2_sum_so_far{};
    for (int time = 0; time < Q; ++time)
    {
        int P;
        cin >> P;

        if (P == 1)
        {
            int X;
            cin >> X;
            nrs.emplace(X -  type2_sum_so_far);
        }
        else if (P == 2)
        {
            int X;
            cin >> X;
            type2_sum_so_far += X;
        }
        else
        {
            cout << nrs.top() + type2_sum_so_far << "\n";
            nrs.pop();
        }
    }
}
