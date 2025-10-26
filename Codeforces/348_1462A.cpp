#include <bits/stdc++.h>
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
        int n;
        cin >> n;

        deque<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        bool alt{0};
        while (!nrs.empty())
        {
            if (alt)
            {
                cout << nrs.back() << " ";
                nrs.pop_back();
            }
            else
            {
                cout << nrs.front() << " ";
                nrs.pop_front();
            }
            alt ^= 1;
        }
        cout << "\n";
    }
}
