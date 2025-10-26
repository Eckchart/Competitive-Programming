// Bruteforce sol (O(len^3)):
/*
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

    string n;
    cin >> n;
    const int len = n.size();
    for (int third_last = 0; third_last + 2 < len; ++third_last)
    {
        for (int sec_last = third_last + 1; sec_last + 1 < len; ++sec_last)
        {
            for (int last = sec_last + 1; last < len; ++last)
            {
                const int nr = (n[third_last] - '0') * 100 + (n[sec_last] - '0') * 10 + (n[last] - '0');
                if ((nr & 7) == 0)
                {
                    cout << "YES\n" << nr;
                    return 0;
                }
            }
        }
    }
    for (int sec_last = 0; sec_last + 1 < len; ++sec_last)
    {
        for (int last = sec_last + 1; last < len; ++last)
        {
            const int nr = (n[sec_last] - '0') * 10 + (n[last] - '0');
            if ((nr & 7) == 0)
            {
                cout << "YES\n" << nr;
                return 0;
            }
        }
    }
    for (int last = 0; last < len; ++last)
    {
        const int nr = (n[last] - '0');
        if ((nr & 7) == 0)
        {
            cout << "YES\n" << nr;
            return 0;
        }
    }
    cout << "NO";
}
*/

// DP sol (O(8 * len) = O(len)):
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

    string n;
    cin >> n;
    const int len = n.size();
    vector<vector<bool>> dp(len, vector<bool>(8));
    vector<vector<int>> prev(len, vector<int>(8, -1));
    // Initialise dp.
    for (int i = 0; i < len; ++i)
    {
        dp[i][(n[i] - '0') & 7] = true;
    }
    // Calculate the actual dp (push-dp).
    for (int i = 0; i + 1 < len; ++i)
    {
        for (int rem = 0; rem < 8; ++rem)
        {
            if (dp[i][rem])
            {
                // Cross out cur. digit (don't use cur. digit).
                dp[i + 1][rem] = true;
                prev[i + 1][rem] = rem;
                // Use cur. digit.
                dp[i + 1][(rem * 10 + n[i + 1] - '0') & 7] = true;
                prev[i + 1][(rem * 10 + n[i + 1] - '0') & 7] = rem;
            }
        }
    }
    // Check if there exists a sol. at all.
    for (int i = 0; i< len; ++i)
    {
        if (dp[i][0])
        {
            // Found sol..
            cout << "YES\n";
            // Now we restore the answer (the nr.).
            string ans;
            int cur_i = i, cur_rem = 0;
            do
            {
                if (cur_rem ^ prev[cur_i][cur_rem])
                {
                    ans.push_back(n[cur_i]);
                    cur_rem = prev[cur_i][cur_rem];
                }
                --cur_i;
            } while (~cur_rem);
            reverse(begin(ans), end(ans));
            cout << ans;
            return 0;
        }
    }
    cout << "NO";
}
