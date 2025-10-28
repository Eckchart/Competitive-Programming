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
ifstream cin("flori2.in");
ofstream cout("flori2.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int N;
        cin >> N;
        vector<pi> flos(N);
        for (auto &flo : flos)
        {
            cin >> flo.first >> flo.second;
        }
        /*
        Example for which sorting is needed:
        1
        4
        0 0
        1 1
        5 3
        -1 -1
        */
        sort(begin(flos), end(flos));
        int ans{1};
        for (int i = 0; i + 1 < N; ++i)
        {
            vector<pi> slopes;
            for (int j = i + 1; j < N; ++j)
            {
                slopes.emplace_back(flos[i].first - flos[j].first, flos[i].second - flos[j].second);
            }
            sort(begin(slopes), end(slopes), [&](const pi &s1, const pi &s2)
            {
                return s1.first * s2.second < s2.first * s1.second;
            });
            int cur_len{1};
            for (int k{}, nr_slopes = N - (i + 1); k + 1 < nr_slopes; ++k)
            {
                if ((ll)slopes[k].first * slopes[k + 1].second == (ll)slopes[k + 1].first * slopes[k].second)
                {
                    ++cur_len;
                }
                else
                {
                    ans = max(ans, ++cur_len);
                    cur_len = 1;
                }
            }
            ans = max(ans, ++cur_len);
        }
        cout << ans << "\n";
    }
}
