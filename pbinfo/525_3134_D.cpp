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
ifstream cin("inf.in");
ofstream cout("inf.out");
#endif
#define cin ::cin
#define cout ::cout
char letters[] = {'I', 'N', 'F'};


int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    vector<string> subseqs;
    for (int cur_end = k - 1; cur_end < n; ++cur_end)
    {
        subseqs.emplace_back(s.substr(cur_end - k + 1, k));
    }

    auto get_min_ans_for_subseq = [&](const string &subseq)
    {
        int cand1{}, cand2{}, cand3{};
        for (int i = 0; i < k; ++i)
        {
            cand1 += letters[i % 3] != subseq[i];
            cand2 += letters[(i + 1) % 3] != subseq[i];
            cand3 += letters[(i + 2) % 3] != subseq[i];
        }
        return min({cand1, cand2, cand3});
    };
    
    int ans(2e9);
    for (const string &subseq : subseqs)
    {
        ans = min(ans, get_min_ans_for_subseq(subseq));
    }
    cout << ans;
}
