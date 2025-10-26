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

    int n;
    cin >> n;

    deque<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    int res{};
    while (!nrs.empty())
    {
        if (nrs.front() == nrs.back())
        {
            nrs.pop_front();
            if (nrs.empty())
            {
                break;
            }
            nrs.pop_back();
        }
        else
        {
            if (nrs.front() < nrs.back())
            {
                int nr1 = nrs.front(), nr2;
                nrs.pop_front();
                nr2 = nrs.front();
                nrs.pop_front();
                nrs.emplace_front(nr1 + nr2);
            }
            else
            {
                int nr1 = nrs.back(), nr2;
                nrs.pop_back();
                nr2 = nrs.back();
                nrs.pop_back();
                nrs.emplace_back(nr1 + nr2);
            }
            ++res;
        }
    }

    cout << res;
}
