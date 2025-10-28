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
const int M = 998244353;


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


    int N, K;
    cin >> N >> K;

    vector<pair<char, int>> cards(N + 1);
    for (int card_nr = 1; card_nr <= K; ++card_nr)
    {
        char c;
        int card_idx;
        cin >> c >> card_idx;

        cards[card_idx] = {c, card_nr};
    }
    if (K > N)
    {
        return cout << "0", 0;
    }

    vector<int> sufL(N + 2);
    for (int i = N; i; --i)
    {
        if ((sufL[i] = sufL[i + 1] + (cards[i].first == 'L')) >= M)
        {
            sufL[i] -= M;
        }
    }

    auto fast_exp = [](ll a, int b) -> ll
    {
        ll res{1};
        while (b)
        {
            if (b & 1)
            {
                res = (res * a) % M;
            }
            a = (a * a) % M;
            b >>= 1;
        }
        return res;
    };
    
    ll res{1}, cur_prefR{};
    for (int i = 1; i <= N; )
    {
        for ( ; i <= N && cards[i].second; ++i)
        {
            if ((cur_prefR += (cards[i].first == 'R')) >= M)
            {
                cur_prefR -= M;
            }
        }
        const int start = i;
        for ( ; i <= N && cards[i].second == 0; ++i)
            ;
        res = (res * fast_exp(K - sufL[i] - cur_prefR, i - start)) % M;
    }
    cout << res;


#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif
}
