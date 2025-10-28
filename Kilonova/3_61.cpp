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

    int N, K;
    cin >> N >> K;
    for (int i = 0; i < N; ++i)
    {
        string cur_row(N, '0');
        for (int q = 0; q < K; ++q)
        {
            static int last_col{};
            cur_row[last_col++] = '1';
            if (last_col == N)
            {
                last_col = 0;
            }
        }
        cout << cur_row + "\n";
    }
}
