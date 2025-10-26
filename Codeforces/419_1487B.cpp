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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;
        --k;

        if (n & 1)
        {
            const int init_pos = k % n + 1;
            const int nr_met = max(0, (k + 1 - (n + 1) / 2) / (n / 2) + (k + 1 >= (n + 1) / 2));

            cout << ((init_pos + nr_met) % n == 0 ? n : (init_pos + nr_met) % n) << "\n";
        }
        else
        {
            cout << k % n + 1 << "\n";
        }
    }
}
