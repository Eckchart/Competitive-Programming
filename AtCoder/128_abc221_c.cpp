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
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    string N;
    cin >> N;
    sort(begin(N), end(N));
    const int len = N.size();
    int res{};
    do
    {
        for (int i = 0; i + 1 < len; ++i)
        {
            if (N[i] - '0' && N[i + 1] - '0')
            {
                res = max(res, stoi(N.substr(0, i + 1)) * stoi(N.substr(i + 1)));
            }
        }
    } while (next_permutation(begin(N), end(N)));
    
    cout << res;
}
