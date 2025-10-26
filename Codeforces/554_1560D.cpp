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
string n;
int n_digs;


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);    

    vector<string> pows2;
    // '53' is the first upper bound for which it works, for some reason ;dDp
    // Although editorial says the first upper bound should be '56', so prolly
    // the tests are weak or smthn ;d
    for (int i = 0; i <= 56; ++i)
    {
        pows2.emplace_back(to_string(1ll << i));
    }

    auto get_cur_ans = [](const string &cur_pow2) -> int
    {
        const int pow2_digs = cur_pow2.size();
        int to_del{}, j{};
        for (int i = 0; i < n_digs; ++i)
        {
            if (j < pow2_digs && n[i] == cur_pow2[j])
            {
                ++j;
            }
            else
            {
                ++to_del;
            }
        }
        return to_del + pow2_digs - j;
    };

    int t;
    cin >> t;
    while (t--)
    {
        cin >> n;
        n_digs = n.size();

        int ans(1e9);
        for (const string &pow2 : pows2)
        {
            ans = min(ans, get_cur_ans(pow2));
        }
        cout << ans << "\n";
    }
}
