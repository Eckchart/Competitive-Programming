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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("cod.in");
ofstream cout("cod.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    string word;
    cin >> word;
    const int len = word.size();
    bool is_decodable = true;
    for (int i = 0; i + 1 < len; ++i)
    {
        is_decodable &= word[i] < word[i + 1];
    }
    if (!is_decodable)
    {
        cout << 0;
        return 0;
    }
    int comb[27][27]{};
    comb[0][0] = 1;
    for (int n = 1; n <= 26; ++n)
    {
        comb[n][0] = 1;
        for (int k = 1; k <= n; ++k)
        {
            comb[n][k] = (n - 1 >= k ? comb[n - 1][k] : 0) + comb[n - 1][k - 1];
        }
    }
    int ans = accumulate(begin(comb[26]) + 1, begin(comb[26]) + len, 0);
    for (int pos = 0; pos < len; ++pos)
    {
        for (char chr = (pos ? word[pos - 1] + 1 : 'a'); chr < word[pos]; ++chr)
        {
                /* assert('z' - chr >= len - 1 - pos); */
            ans += comb['z' - chr][len - 1 - pos];
        }
    }
    cout << ++ans;
}
