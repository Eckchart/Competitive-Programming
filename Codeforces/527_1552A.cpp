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


int main()
{
    cin.tie(0)->sync_with_stdio(0);
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
// #define LOCAL2
#ifdef LOCAL2
    const auto Start = chrono::high_resolution_clock::now();
#endif


    int t;
    cin >> t;
    while (t--)
    {
        int n;
        string s;
        cin >> n >> s;

        if (is_sorted(begin(s), end(s)))
        {
            cout << "0\n";
        }
        else
        {
            const string old_s = s;
            sort(begin(s), end(s));
            int ans{};
            for (int i = 0; i < n; ++i)
            {
                ans += old_s[i] != s[i];
            }
            cout << max(2, ans) << "\n";
        }
    }


#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
