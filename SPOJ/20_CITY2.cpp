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
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    int n;
    while (cin >> n)
    {
        static int case_nr{1};
        cout << "Case " << case_nr++ << ": ";
        
        vector<int> a(n);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        a.erase(unique(begin(a), end(a)), end(a));
        int last_nr{}, ans{};
        stack<int> heights;
        for (const auto nr : a)
        {
            if (nr == 0)
            {
                last_nr = 0;
                while (!heights.empty())
                {
                    heights.pop();
                }
                continue;
            }
            if (last_nr > nr)
            {
                while (!heights.empty() && nr < heights.top())
                {
                    heights.pop();
                }
                ans += heights.empty() || nr != heights.top();
            }
            else
            {
                ++ans;
            }
            heights.emplace(nr);
            last_nr = nr;
        }
        cout << ans << '\n';
    }
}
