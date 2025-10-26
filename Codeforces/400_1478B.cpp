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


bool is_lucky(int a, const int d)
{
    while (a)
    {
        if (a % 10 == d)
        {
            return true;
        }
        a /= 10;
    }
    return false;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int q, d;
        cin >> q >> d;

        while (q--)
        {
            int nr;
            cin >> nr;
            
            const int rem = nr % d;
            bool found_sol{false};
            for (int k = 0, cand_nr = k * d + rem; cand_nr <= nr && !found_sol; cand_nr = ++k * d + rem)
            {
                found_sol |= is_lucky(cand_nr, d);
            }

            cout << (found_sol ? "Yes\n" : "nO\n");
        }
    }
}
