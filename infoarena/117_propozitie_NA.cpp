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
ifstream cin("propozitie.in");
ofstream cout("propozitie.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, K;
    string text;
    cin >> N >> K >> text;
    text = "?" + text;

    auto is_vowel = [&](const char chr) -> bool
    {
        static const string vowels = "aeiou";
        return count(begin(vowels), end(vowels), chr);
    };

    const int M = 9001;
    vector<int> dp(N + 1), pref_dp(N + 1);
    dp[0] = pref_dp[0] = 1;
    for (int right = 1, left{}, cur_nr_vowels{}; right <= N; ++right)
    {
        if (is_vowel(text[right]) && ++cur_nr_vowels > K)
        {
            while (!is_vowel(text[left++]))
                ;
            cur_nr_vowels = K;
        }
        dp[right] = (pref_dp[right - 1] - (left - 2 >= 0 ? pref_dp[left - 2] : 0) + M) % M;
        pref_dp[right] = (dp[right] + pref_dp[right - 1]) % M;
    }
    cout << dp[N];
}
