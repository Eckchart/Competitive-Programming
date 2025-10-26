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

    int t;
    cin >> t;

    while (t--)
    {
        int n, a, b;
        cin >> n >> a >> b;
        string s;
        cin >> s;

        vector<pi> contig_lens;
        int nr_type0{}, nr_type1{};
        for (int i = 0; i < n; ++i)
        {
            int beg_idx{i};
            for ( ; i < n && s[i] == s[i + 1]; ++i)
                ;
            contig_lens.emplace_back(s[beg_idx] - '0', i - beg_idx + 1);
            nr_type0 += s[beg_idx] - '0' == 0;
            nr_type1 += s[beg_idx] - '0' == 1;
        }
        ll ans{};
        if (b < 0)
        {
            if (nr_type0 < nr_type1)
            {
                sort(begin(contig_lens), end(contig_lens));
            }
            else
            {
                sort(begin(contig_lens), end(contig_lens), greater<pi>());
            }
            int i{}, len = contig_lens.size();
            for ( ; i < len && contig_lens[i].first == (nr_type0 < nr_type1 ? 0 : 1); ++i)
            {
                ans += a * contig_lens[i].second + b;
            }
            int acc{};
            for ( ; i < len; acc += contig_lens[i++].second)
                ;
            ans += a * acc + b;
        }
        else
        {
            for (const auto &len : contig_lens)
            {
                ans += (a + b) * len.second;
            }
        }

        cout << ans << '\n';
    }
}
