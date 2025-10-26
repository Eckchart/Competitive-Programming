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
const int MAX_N = 2e5, MAX_NR = 1e6;


inline bool has_sizeleq1(deque<int> &nrs)
{
    if (nrs.empty())
    {
        return true;
    }
    const int aux = nrs.back();
    nrs.pop_back();
    const bool res = nrs.empty();
    nrs.emplace_back(aux);
    return res;
}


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

        deque<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }
        sort(begin(nrs), end(nrs));

        int res{};
        while (!nrs.empty() && nrs.back() >= k)
        {
            ++res;
            nrs.pop_back();
        }
        while (!has_sizeleq1(nrs))
        {
            for (; !has_sizeleq1(nrs) && nrs.front() + nrs.back() < k; nrs.pop_front())
                ;
            if (has_sizeleq1(nrs))
            {
                break;
            }

            ++res;
            nrs.pop_front();
            nrs.pop_back();
        }

        cout << res << "\n";
    }
}
