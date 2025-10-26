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


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--)    
    {
        int n;
        cin >> n;
        deque<int> nrs;
        while (n--)
        {
            int nr;
            cin >> nr;
            if (nrs.empty())
            {
                nrs.emplace_back(nr);
            }
            else
            {
                if (nr <= nrs.front())
                {
                    nrs.emplace_front(nr);
                }
                else
                {
                    nrs.emplace_back(nr);
                }
            }
        }
        for (const int nr : nrs)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
